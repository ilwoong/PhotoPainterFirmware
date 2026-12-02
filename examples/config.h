#ifndef _PHOTO_CONFIG_H_
#define _PHOTO_CONFIG_H_

#include "waveshare_PCF85063.h"

#define CONFIG_DEFAULT_INTERVAL_MIN (12 * 60)
#define CONFIG_DEFAULT_MODE         0
#define CONFIG_INTERVAL_MIN_MIN     1
#define CONFIG_INTERVAL_MAX_MIN     (30 * 1440)

typedef struct {
    int interval_min;
    int mode;
} photo_config_t;

void config_load(photo_config_t *cfg);
Time_data config_alarm_time(Time_data base, int interval_min);

#endif
