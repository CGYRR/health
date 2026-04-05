#include "dht11.h"
#include "../BSP/bsp.h"

#define DHT11_PIN    8U

#define DHT11_HIGH() (GPIOB->BSRR = (1U << DHT11_PIN))
#define DHT11_LOW()  (GPIOB->BRR  = (1U << DHT11_PIN))
#define DHT11_READ() ((GPIOB->IDR & (1U << DHT11_PIN)) != 0U)

static void dht11_output(void)
{
    BSP_SetGpioMode(GPIOB, DHT11_PIN, 0x3U);
}

static void dht11_input(void)
{
    BSP_SetGpioMode(GPIOB, DHT11_PIN, 0x8U);
}

static uint8_t dht11_wait_level(uint8_t level, uint32_t timeout_us)
{
    while (timeout_us--)
    {
        if ((uint8_t)DHT11_READ() == level)
        {
            return 1U;
        }
        BSP_DelayUs(1U);
    }
    return 0U;
}

static uint8_t dht11_read_byte(uint8_t *data)
{
    uint8_t i;

    *data = 0U;
    for (i = 0U; i < 8U; i++)
    {
        if (!dht11_wait_level(1U, 70U))
        {
            return 0U;
        }

        BSP_DelayUs(40U);
        *data <<= 1;
        if (DHT11_READ())
        {
            *data |= 0x01U;
        }

        if (!dht11_wait_level(0U, 70U))
        {
            return 0U;
        }
    }

    return 1U;
}

void DHT11_Init(void)
{
    dht11_input();
    DHT11_HIGH();
}

uint8_t DHT11_Read(uint8_t *temperature, uint8_t *humidity)
{
    uint8_t data[5];
    uint8_t i;

    dht11_output();
    DHT11_LOW();
    BSP_DelayMs(20U);
    DHT11_HIGH();
    BSP_DelayUs(30U);
    dht11_input();

    if (!dht11_wait_level(0U, 100U)) return 0U;
    if (!dht11_wait_level(1U, 100U)) return 0U;
    if (!dht11_wait_level(0U, 100U)) return 0U;

    for (i = 0U; i < 5U; i++)
    {
        if (!dht11_read_byte(&data[i]))
        {
            return 0U;
        }
    }

    if ((uint8_t)(data[0] + data[1] + data[2] + data[3]) != data[4])
    {
        return 0U;
    }

    *humidity = data[0];
    *temperature = data[2];
    return 1U;
}
