#include "bsp.h"

void BSP_Init(void)
{
    SystemCoreClockUpdate();
    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;
}

void BSP_DelayUs(uint32_t us)
{
    uint32_t count;

    while (us--)
    {
        count = SystemCoreClock / 8000000U;
        while (count--)
        {
            __NOP();
        }
    }
}

void BSP_DelayMs(uint32_t ms)
{
    while (ms--)
    {
        BSP_DelayUs(1000U);
    }
}

void BSP_SetGpioMode(GPIO_TypeDef *gpio, uint8_t pin, uint8_t mode)
{
    volatile uint32_t *config;
    uint32_t shift;

    if (pin < 8U)
    {
        config = &gpio->CRL;
        shift = (uint32_t)pin * 4U;
    }
    else
    {
        config = &gpio->CRH;
        shift = ((uint32_t)pin - 8U) * 4U;
    }

    *config &= ~(0xFU << shift);
    *config |= ((uint32_t)mode << shift);
}
