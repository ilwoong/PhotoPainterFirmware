#include "status.h"
#include "run_File.h"
#include "ff.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#define STATUS_BUF_SIZE 1536

static char statusBuf[STATUS_BUF_SIZE];
static size_t statusLen;
static int statusTruncated;

void status_log(const char *fmt, ...)
{
    char line[160];
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(line, sizeof line, fmt, ap);
    va_end(ap);
    if (n < 0) return;
    if ((size_t)n >= sizeof line) n = sizeof line - 1;

    printf("%s\r\n", line);

    if (statusLen + (size_t)n + 2 >= STATUS_BUF_SIZE) {
        statusTruncated = 1;
        return;
    }
    memcpy(statusBuf + statusLen, line, (size_t)n);
    statusLen += (size_t)n;
    statusBuf[statusLen++] = '\r';
    statusBuf[statusLen++] = '\n';
}

void status_flush(void)
{
    FIL fil;
    UINT bw;

    run_mount();
    if (f_open(&fil, "status.txt", FA_CREATE_ALWAYS | FA_WRITE) == FR_OK) {
        f_write(&fil, statusBuf, (UINT)statusLen, &bw);
        if (statusTruncated)
            f_puts("(more messages omitted)\r\n", &fil);
        f_close(&fil);
    }
    run_unmount();
}
