/*
 * SD-card configuration for PhotoPainter.
 *
 * Reads "config.txt" from the root of the TF card. Example:
 *
 *   # PhotoPainter settings
 *   interval = 12h     # 30m, 2h, 1d, or a bare number = minutes
 *   mode     = 0       # 0: scan+sort, 1: scan unsorted, 2: use fileList.txt
 *
 * If the file is missing, a default one is written so the user can edit it.
 */
#include "config.h"
#include "run_File.h"
#include "ff.h"

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

static const char *configFile = "config.txt";

static char *trim(char *s)
{
    while (*s && isspace((unsigned char)*s)) s++;
    char *e = s + strlen(s);
    while (e > s && isspace((unsigned char)e[-1])) *--e = '\0';
    return s;
}

static void lower(char *s)
{
    for (; *s; s++) *s = (char)tolower((unsigned char)*s);
}

/* "90", "90m", "2h", "1d", "1h30m" -> minutes. Returns -1 on parse error. */
static long parse_interval(const char *v)
{
    long total = 0;
    int any = 0;
    while (*v) {
        while (*v && isspace((unsigned char)*v)) v++;
        if (!*v) break;
        if (!isdigit((unsigned char)*v)) return -1;
        char *end;
        long n = strtol(v, &end, 10);
        v = end;
        while (*v && isspace((unsigned char)*v)) v++;
        char u = (char)tolower((unsigned char)*v);
        long mul = 1;
        if (u == 'm') { mul = 1; v++; }
        else if (u == 'h') { mul = 60; v++; }
        else if (u == 'd') { mul = 1440; v++; }
        else if (u != '\0') return -1;
        /* allow trailing letters like "min", "hours", "days" */
        while (*v && isalpha((unsigned char)*v)) v++;
        total += n * mul;
        any = 1;
        if (total > CONFIG_INTERVAL_MAX_MIN * 2L) return -1;
    }
    return any ? total : -1;
}

static void write_default(void)
{
    FIL fil;
    if (f_open(&fil, configFile, FA_CREATE_NEW | FA_WRITE) != FR_OK) return;
    f_printf(&fil,
        "# PhotoPainter settings (edit and reinsert the card)\r\n"
        "# interval: auto-change period when AUTO-NEXT is ON\r\n"
        "#   examples: 15m, 30m, 2h, 1h30m, 1d   (bare number = minutes)\r\n"
        "#   range: 1m .. 30d\r\n"
        "interval = 12h\r\n"
        "# mode: 0 = scan pic/ and sort, 1 = scan pic/ unsorted,\r\n"
        "#       2 = use fileList.txt you wrote yourself\r\n"
        "mode = %d\r\n",
        CONFIG_DEFAULT_MODE);
    f_close(&fil);
    printf("config: wrote default %s\r\n", configFile);
}

void config_load(photo_config_t *cfg)
{
    cfg->interval_min = CONFIG_DEFAULT_INTERVAL_MIN;
    cfg->mode = CONFIG_DEFAULT_MODE;

    run_mount();

    FIL fil;
    if (f_open(&fil, configFile, FA_READ) != FR_OK) {
        printf("config: %s not found, using defaults\r\n", configFile);
        write_default();
        run_unmount();
        return;
    }

    char line[128];
    while (f_gets(line, sizeof line, &fil)) {
        char *hash = strchr(line, '#');
        if (hash) *hash = '\0';
        char *eq = strchr(line, '=');
        if (!eq) continue;
        *eq = '\0';
        char *key = trim(line);
        char *val = trim(eq + 1);
        lower(key);

        if (!strcmp(key, "interval")) {
            long m = parse_interval(val);
            if (m >= CONFIG_INTERVAL_MIN_MIN && m <= CONFIG_INTERVAL_MAX_MIN)
                cfg->interval_min = (int)m;
            else
                printf("config: bad interval '%s', keeping %d min\r\n", val, cfg->interval_min);
        } else if (!strcmp(key, "mode")) {
            if (val[0] >= '0' && val[0] <= '2' && val[1] == '\0')
                cfg->mode = val[0] - '0';
            else
                printf("config: bad mode '%s', keeping %d\r\n", val, cfg->mode);
        }
    }
    f_close(&fil);
    run_unmount();

    printf("config: interval=%d min, mode=%d\r\n", cfg->interval_min, cfg->mode);
}

/*
 * The firmware always resets the RTC to 2024-03-31 00:00:00 before arming the
 * alarm, and the PCF85063 alarm matches day/hour/minute/second. Build an alarm
 * time that is interval_min after that base. Day 31 + d wraps to day d (April),
 * so up to 30 days is representable.
 */
Time_data config_alarm_time(Time_data base, int interval_min)
{
    Time_data a = base;   /* base is 00:00:00 on day 31 */
    int d = interval_min / 1440;
    int rem = interval_min % 1440;
    a.days    = base.days + d;
    a.hours   = rem / 60;
    a.minutes = rem % 60;
    a.seconds = 0;
    return a;
}
