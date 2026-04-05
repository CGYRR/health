#ifndef __RTC_H
#define __RTC_H

#include <stdint.h>

typedef struct
{
    uint16_t year;
    uint8_t month;
    uint8_t day;
    uint8_t hour;
    uint8_t minute;
    uint8_t second;
} rtc_time_t;

void RTC_InitNow(rtc_time_t *rtc);
void RTC_Tick(rtc_time_t *rtc);
void RTC_FormatDate(const rtc_time_t *rtc, char *text);
void RTC_FormatTime(const rtc_time_t *rtc, char *text);
void RTC_FormatUint8(uint8_t value, char *text);

#endif
