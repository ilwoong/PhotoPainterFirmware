# PhotoPainter Firmware

[한국어](README.md)

Firmware for the Waveshare PhotoPainter (RP2040, 7.3-inch 7-colour e-Paper photo frame). It is a modified version of [waveshareteam/PhotoPainter](https://github.com/waveshareteam/PhotoPainter). The device itself is described in the [Waveshare wiki](https://www.waveshare.com/wiki/PhotoPainter).

## Changes from the Original Firmware

- **Settings file:** The auto-change interval and the mode are set in `config.txt` on the SD card. You do not need to rebuild the firmware.
- **Colour handling:** BMP files that were not converted to 7 colours are mapped to the nearest colour. With the original firmware such pictures could appear black.
- **Formats:** Uncompressed 24-bit and 32-bit BMP files and top-down BMP files are read.
- **File filter:** When the `pic` folder is scanned, only `.bmp` files are used. Mac `._` files, hidden files and folders are skipped.
- **Error reporting:** If a picture cannot be read, the reason is shown on the screen and written to `status.txt` on the SD card.

> Note: These changes were verified by running the firmware code on a PC. They have not yet been tested on a real device. Verification results and root-cause analysis are in [docs/firmware-notes.md](docs/firmware-notes.md) (Korean).

## Installing the Firmware

1. Download `photopainter_config.uf2` from [Releases](https://github.com/ilwoong/PhotoPainterFirmware/releases).
2. Connect the device to a PC over USB.
3. Hold RUN, press BOOT, release RUN first and then BOOT. A USB drive appears on the PC.
4. Copy the `.uf2` file to that drive.

## SD Card Preparation

1. Format the SD card as FAT32.
2. Create a `pic` folder in the root of the card and copy the BMP files into it.
3. Optionally create `config.txt` in the root of the card. If it is missing, a default one is written on the first boot.

Pictures must meet these conditions.

- **Size:** Resize to 800×480 or 480×800. The firmware does not resize pictures.
- **Format:** Only uncompressed 24-bit or 32-bit BMP files are read.
- **File name:** 92 bytes or shorter. Longer names are skipped.

Converting to 7 colours beforehand is optional. For a Python batch converter that handles resizing and 7-colour dithering from JPEG/PNG files, see [ilwoong/PhotoPainter](https://github.com/ilwoong/PhotoPainter). Other conversion tools and how to use them are in [docs/image-preparation.en.md](docs/image-preparation.en.md).

## Settings File (config.txt)

```
# PhotoPainter settings
interval = 12h
mode = 0
```

| Key | Value | Default |
|---|---|---|
| `interval` | Auto-change interval when AUTO-NEXT is ON. Write it like `15m`, `30m`, `2h`, `1h30m` or `1d`; a bare number means minutes. The range is 1 minute to 30 days. | `12h` |
| `mode` | `0`: scan the `pic` folder and sort by name<br>`1`: scan the `pic` folder without sorting<br>`2`: use a `fileList.txt` you wrote yourself | `0` |

- Text after `#` is a comment.
- A missing value falls back to the default. An invalid value also falls back to the default and is recorded in `status.txt`.
- Save the file as UTF-8 or ASCII. UTF-16 (Notepad's "Unicode") cannot be read.
- With `mode = 2`, write one picture path per line, like `pic/photo.bmp`, in `fileList.txt` in the root of the card. The file filter does not apply in this mode.

## Troubleshooting

- **A picture is not shown:** Check the error text on the screen and `status.txt` in the root of the SD card. On the error screen, press the NEXT button to move to the next picture.
- **`status.txt`:** It lists the applied settings, skipped files, the picture shown and the reason for any failure. It is rewritten on every screen refresh, and the end is omitted if the content is long.
- **Auto-change does not run:** While USB is connected, auto-change does not run and pictures change only with the NEXT button. The original firmware behaves the same way.

## Building from Source

You need the Pico SDK (checked with 1.5.1), `arm-none-eabi-gcc` and CMake.

```sh
mkdir build && cd build
PICO_SDK_PATH=/path/to/pico-sdk cmake .. && make
```

The output is `build/epd.uf2`. Flash it the same way as in [Installing the Firmware](#installing-the-firmware).
