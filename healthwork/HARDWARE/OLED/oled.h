#ifndef __OLED_H
#define __OLED_H

#include <stdint.h>

void OLED_Init(void);
void OLED_Clear(void);
void OLED_ShowChar(uint8_t page, uint8_t column, char ch);
void OLED_ShowString(uint8_t page, uint8_t column, const char *text);

#endif
