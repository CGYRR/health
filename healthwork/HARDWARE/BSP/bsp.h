#ifndef __BSP_H
#define __BSP_H

#if !defined(__CC_ARM) && !defined(__GNUC__)
#define __GNUC__
#endif

#define STM32F10X_MD
#include "../../Start/stm32f10x.h"
#include <stdint.h>

void BSP_Init(void);
void BSP_DelayUs(uint32_t us);
void BSP_DelayMs(uint32_t ms);
void BSP_SetGpioMode(GPIO_TypeDef *gpio, uint8_t pin, uint8_t mode);

#endif
