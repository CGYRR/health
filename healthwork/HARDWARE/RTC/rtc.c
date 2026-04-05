#include "rtc.h"

static uint8_t is_leap_year(uint16_t year)
{
    if ((year % 400U) == 0U)
    {
        return 1U;
    }
    if ((year % 100U) == 0U)
    {
        return 0U;
    }
    return (uint8_t)((year % 4U) == 0U);
}

static uint8_t days_in_month(uint16_t year, uint8_t month)
{
    static const uint8_t month_days[12] = {
        31U, 28U, 31U, 30U, 31U, 30U, 31U, 31U, 30U, 31U, 30U, 31U
    };

    if ((month == 2U) && (is_leap_year(year) != 0U))
    {
        return 29U;
    }
    return month_days[month - 1U];
}

static uint8_t month_from_text(const char *month)
{
    if ((month[0] == 'J') && (month[1] == 'a')) return 1U;
    if ((month[0] == 'F')) return 2U;
    if ((month[0] == 'M') && (month[2] == 'r')) return 3U;
    if ((month[0] == 'A') && (month[1] == 'p')) return 4U;
    if ((month[0] == 'M') && (month[2] == 'y')) return 5U;
    if ((month[0] == 'J') && (month[2] == 'n')) return 6U;
    if ((month[0] == 'J') && (month[2] == 'l')) return 7U;
    if ((month[0] == 'A') && (month[1] == 'u')) return 8U;
    if ((month[0] == 'S')) return 9U;
    if ((month[0] == 'O')) return 10U;
    if ((month[0] == 'N')) return 11U;
    return 12U;
}

static uint8_t parse_2digit(const char *text)
{
    return (uint8_t)(((text[0] - '0') * 10U) + (text[1] - '0'));
}

static void format_2digit(uint8_t value, char *text)
{
    text[0] = (char)('0' + (value / 10U));
    text[1] = (char)('0' + (value % 10U));
}

void RTC_InitNow(rtc_time_t *rtc)
{
    const char build_date[] = __DATE__;
    const char build_time[] = __TIME__;

    rtc->year = (uint16_t)(((build_date[7] - '0') * 1000U) +
                           ((build_date[8] - '0') * 100U) +
                           ((build_date[9] - '0') * 10U) +
                           (build_date[10] - '0'));
    rtc->month = month_from_text(build_date);
    if (build_date[4] == ' ')
    {
        rtc->day = (uint8_t)(build_date[5] - '0');
    }
    else
    {
        rtc->day = (uint8_t)(((build_date[4] - '0') * 10U) + (build_date[5] - '0'));
    }
    rtc->hour = parse_2digit(&build_time[0]);
    rtc->minute = parse_2digit(&build_time[3]);
    rtc->second = parse_2digit(&build_time[6]);
}

void RTC_Tick(rtc_time_t *rtc)
{
    rtc->second++;
    if (rtc->second < 60U)
    {
        return;
    }

    rtc->second = 0U;
    rtc->minute++;
    if (rtc->minute < 60U)
    {
        return;
    }

    rtc->minute = 0U;
    rtc->hour++;
    if (rtc->hour < 24U)
    {
        return;
    }

    rtc->hour = 0U;
    rtc->day++;
    if (rtc->day <= days_in_month(rtc->year, rtc->month))
    {
        return;
    }

    rtc->day = 1U;
    rtc->month++;
    if (rtc->month <= 12U)
    {
        return;
    }

    rtc->month = 1U;
    rtc->year++;
}

void RTC_FormatDate(const rtc_time_t *rtc, char *text)
{
    text[0] = (char)('0' + ((rtc->year / 1000U) % 10U));
    text[1] = (char)('0' + ((rtc->year / 100U) % 10U));
    text[2] = (char)('0' + ((rtc->year / 10U) % 10U));
    text[3] = (char)('0' + (rtc->year % 10U));
    text[4] = '-';
    format_2digit(rtc->month, &text[5]);
    text[7] = '-';
    format_2digit(rtc->day, &text[8]);
    text[10] = '\0';
}

void RTC_FormatTime(const rtc_time_t *rtc, char *text)
{
    format_2digit(rtc->hour, &text[0]);
    text[2] = ':';
    format_2digit(rtc->minute, &text[3]);
    text[5] = ':';
    format_2digit(rtc->second, &text[6]);
    text[8] = '\0';
}

void RTC_FormatUint8(uint8_t value, char *text)
{
    if (value >= 100U)
    {
        text[0] = (char)('0' + (value / 100U));
        text[1] = (char)('0' + ((value / 10U) % 10U));
        text[2] = (char)('0' + (value % 10U));
        text[3] = '\0';
    }
    else if (value >= 10U)
    {
        text[0] = (char)('0' + (value / 10U));
        text[1] = (char)('0' + (value % 10U));
        text[2] = '\0';
    }
    else
    {
        text[0] = (char)('0' + value);
        text[1] = '\0';
    }
}
