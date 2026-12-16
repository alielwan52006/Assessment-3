#ifndef RTC_H
#define RTC_H

#include <stdint.h>

uint8_t rtc_init(void);
void rtc_set_time(uint8_t hours, uint8_t minutes, uint8_t seconds);
uint8_t rtc_get_time(uint8_t *hours, uint8_t *minutes, uint8_t *seconds);

#endif
