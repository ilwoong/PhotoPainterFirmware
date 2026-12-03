/*****************************************************************************
* | File      	:   GUI_BMPfile.h
* | Author      :   Waveshare team
* | Function    :   Hardware underlying interface
* | Info        :
*                   Used to shield the underlying layers of each master
*                   and enhance portability
*----------------
* |	This version:   V1.0
* | Date        :   2022-10-11
* | Info        :   
* -----------------------------------------------------------------------------
#
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documnetation files (the "Software"), to deal
# in the Software without restriction, including without limitation the rights
# to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
# copies of the Software, and to permit persons to  whom the Software is
# furished to do so, subject to the following conditions:
#
# The above copyright notice and this permission notice shall be included in
# all copies or substantial portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
# FITNESS OR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
# AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
# LIABILITY WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
# OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
# THE SOFTWARE.
#
******************************************************************************/
#include "GUI_BMPfile.h"
#include "GUI_Paint.h"
#include "DEV_Config.h"
#include "Debug.h"

#include <stdlib.h>	//exit()
#include <string.h> //memset()
#include <stdarg.h>
#include <stdint.h>
#include <math.h> //memset()

#include "f_util.h"
#include "ff.h"

/*
 * 7-colour palette of the 7.3" ACeP panel, index = EPD colour code, RGB order.
 * Orange is (255,128,0) as written by Waveshare's converter.
 */
#define BMP_NCOLORS 7
static const uint8_t bmpPalette[BMP_NCOLORS][3] = {
    {0, 0, 0}, {255, 255, 255}, {0, 255, 0}, {0, 0, 255},
    {255, 0, 0}, {255, 255, 0}, {255, 128, 0},
};

#define BMP_MAX_DIM      4096
#define BMP_DITHER_MAX_W 800
#define BMP_CHUNK        1536   /* multiple of 3 and 4 */

static uint8_t bmpChunk[BMP_CHUNK];
/* Floyd-Steinberg error rows, 1 px border each side. Static, not on stack. */
static int16_t ditherCur[BMP_DITHER_MAX_W + 2][3];
static int16_t ditherNxt[BMP_DITHER_MAX_W + 2][3];

static char bmpError[96];

const char *GUI_BmpLastError(void)
{
    return bmpError;
}

static int __attribute__((format(printf, 2, 3))) bmp_fail(FIL *fil, const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(bmpError, sizeof bmpError, fmt, ap);
    va_end(ap);
    printf("bmp: %s\r\n", bmpError);
    if (fil) f_close(fil);
    return -1;
}

static inline int clamp255(int v)
{
    return v < 0 ? 0 : (v > 255 ? 255 : v);
}

static UBYTE nearest_color(int r, int g, int b)
{
    UBYTE best = 0;
    int bestD = 0x7fffffff;
    for (int i = 0; i < BMP_NCOLORS; i++) {
        int dr = r - bmpPalette[i][0];
        int dg = g - bmpPalette[i][1];
        int db = b - bmpPalette[i][2];
        int d = dr * dr + dg * dg + db * db;
        if (d < bestD) {
            bestD = d;
            best = (UBYTE)i;
            if (d == 0) break;
        }
    }
    return best;
}

/*
 * Draw a 24- or 32-bit uncompressed BMP into the paint buffer.
 *
 * Pixels that are not one of the 7 panel colours are mapped to the nearest one
 * with Floyd-Steinberg dithering (no-op for pictures already converted with
 * Waveshare's tool, since their pixels have zero error). The previous reader
 * matched colours exactly and left every other pixel at colour 0 (black), so
 * unconverted or re-saved pictures came out black.
 *
 * Returns 0 on success, -1 on error (see GUI_BmpLastError()). Never panics and
 * never reads past the end of the file.
 */
int GUI_ReadBmp_RGB_7Color(const char *path, UWORD Xstart, UWORD Ystart)
{
    BMPFILEHEADER fh;
    BMPINFOHEADER ih;
    FRESULT fr;
    FIL fil;
    UINT br;

    bmpError[0] = '\0';
    printf("open %s", path);
    fr = f_open(&fil, path, FA_READ);
    if (fr != FR_OK)
        return bmp_fail(NULL, "cannot open file (FatFs error %d)", (int)fr);

    if (f_read(&fil, &fh, sizeof fh, &br) != FR_OK || br != sizeof fh)
        return bmp_fail(&fil, "file too short");
    if (fh.bType != 0x4D42)   /* "BM" */
        return bmp_fail(&fil, "not a BMP file (starts with 0x%04x)", (unsigned)fh.bType);
    if (f_read(&fil, &ih, sizeof ih, &br) != FR_OK || br != sizeof ih || ih.biInfoSize < 40)
        return bmp_fail(&fil, "unsupported BMP header");

    int32_t w = (int32_t)ih.biWidth;
    int32_t hRaw = (int32_t)ih.biHeight;
    int topDown = hRaw < 0;
    int32_t h = topDown ? -hRaw : hRaw;
    int bpp = ih.biBitCount;

    printf("pixel = %ld * %ld, %d bpp%s\r\n", (long)w, (long)h, bpp, topDown ? ", top-down" : "");

    if (bpp != 24 && bpp != 32)
        return bmp_fail(&fil, "%d-bit BMP, need 24- or 32-bit", bpp);
    if (!(ih.biCompression == 0 || (ih.biCompression == 3 && bpp == 32)))
        return bmp_fail(&fil, "compressed BMP (type %lu) not supported", (unsigned long)ih.biCompression);
    if (w <= 0 || h <= 0 || w > BMP_MAX_DIM || h > BMP_MAX_DIM)
        return bmp_fail(&fil, "bad size %ldx%ld", (long)w, (long)h);

    uint32_t bytesPP = (uint32_t)bpp / 8;
    uint32_t stride = ((uint32_t)w * bytesPP + 3u) & ~3u;
    uint64_t need = (uint64_t)fh.bOffset + (uint64_t)stride * (uint32_t)h;
    if (need > f_size(&fil))
        return bmp_fail(&fil, "file truncated (%lu of %lu bytes)", (unsigned long)f_size(&fil), (unsigned long)need);

    if (w != 800 && w != 480)
        printf("bmp: warning, width %ld (expected 800x480 or 480x800)\r\n", (long)w);

    if (w > h)
        Paint_SetRotate(0);
    else
        Paint_SetRotate(90);

    int dither = (w <= BMP_DITHER_MAX_W);
    if (dither) {
        memset(ditherCur, 0, sizeof ditherCur);
        memset(ditherNxt, 0, sizeof ditherNxt);
    }

    for (int32_t row = 0; row < h; row++) {
        /* y in bottom-up order, same mapping as the original reader */
        int32_t y = topDown ? (h - 1 - row) : row;
        fr = f_lseek(&fil, fh.bOffset + (FSIZE_t)stride * (uint32_t)row);
        if (fr != FR_OK)
            return bmp_fail(&fil, "seek error at row %ld", (long)row);

        int32_t x = 0;
        uint32_t left = (uint32_t)w * bytesPP;
        while (left) {
            UINT want = left > BMP_CHUNK ? BMP_CHUNK : left;
            if (f_read(&fil, bmpChunk, want, &br) != FR_OK || br != want)
                return bmp_fail(&fil, "read error at row %ld", (long)row);
            left -= want;

            for (UINT i = 0; i < want; i += bytesPP, x++) {
                int b = bmpChunk[i], g = bmpChunk[i + 1], r = bmpChunk[i + 2];
                UBYTE c;
                if (dither) {
                    int16_t *e = ditherCur[x + 1];
                    r = clamp255(r + e[0]);
                    g = clamp255(g + e[1]);
                    b = clamp255(b + e[2]);
                    c = nearest_color(r, g, b);
                    int err[3] = { r - bmpPalette[c][0], g - bmpPalette[c][1], b - bmpPalette[c][2] };
                    for (int k = 0; k < 3; k++) {
                        if (!err[k]) continue;
                        ditherCur[x + 2][k] += (int16_t)(err[k] * 7 / 16);
                        ditherNxt[x    ][k] += (int16_t)(err[k] * 3 / 16);
                        ditherNxt[x + 1][k] += (int16_t)(err[k] * 5 / 16);
                        ditherNxt[x + 2][k] += (int16_t)(err[k] * 1 / 16);
                    }
                } else {
                    c = nearest_color(r, g, b);
                }
                Paint_SetPixel(Xstart + w - 1 - x, Ystart + y, c);
            }
        }

        if (dither) {
            memcpy(ditherCur, ditherNxt, sizeof ditherCur);
            memset(ditherNxt, 0, sizeof ditherNxt);
        }
        watchdog_update();
    }

    f_close(&fil);
    return 0;
}


