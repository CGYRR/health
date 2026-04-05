#if !defined(__CC_ARM) && !defined(__GNUC__)
#define __GNUC__
#endif

#define STM32F10X_MD
#include "../HARDWARE/BSP/bsp.h"
#include "../HARDWARE/DHT11/dht11.h"
#include "../HARDWARE/OLED/oled.h"
#include "../HARDWARE/RTC/rtc.h"

int main(void)
{
    rtc_time_t rtc;
    uint8_t temperature = 0U;
    uint8_t humidity = 0U;
    char date_text[11];
    char time_text[9];
    char value_text[4];

    BSP_Init();
    OLED_Init();
    DHT11_Init();
    RTC_InitNow(&rtc);

    OLED_ShowString(0U, 0U, "Date:      ");
    OLED_ShowString(2U, 0U, "Time:     ");
    OLED_ShowString(4U, 0U, "Temp:      C");
    OLED_ShowString(6U, 0U, "Humi:      %");

    while (1)
    {
        RTC_FormatDate(&rtc, date_text);
        RTC_FormatTime(&rtc, time_text);

        OLED_ShowString(0U, 36U, date_text);
        OLED_ShowString(2U, 36U, time_text);

        if (DHT11_Read(&temperature, &humidity) != 0U)
        {
            OLED_ShowString(4U, 36U, "   ");
            RTC_FormatUint8(temperature, value_text);
            OLED_ShowString(4U, 36U, value_text);

            OLED_ShowString(6U, 36U, "   ");
            RTC_FormatUint8(humidity, value_text);
            OLED_ShowString(6U, 36U, value_text);
        }

        BSP_DelayMs(1000U);
        RTC_Tick(&rtc);
    }
}
