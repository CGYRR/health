#include "oled.h"
#include "oledfont.h"
#include "../BSP/bsp.h"

#define OLED_ADDRESS    0x78U
#define OLED_SCL_PIN    6U
#define OLED_SDA_PIN    7U

#define OLED_SCL_HIGH() (GPIOB->BSRR = (1U << OLED_SCL_PIN))
#define OLED_SCL_LOW()  (GPIOB->BRR  = (1U << OLED_SCL_PIN))
#define OLED_SDA_HIGH() (GPIOB->BSRR = (1U << OLED_SDA_PIN))
#define OLED_SDA_LOW()  (GPIOB->BRR  = (1U << OLED_SDA_PIN))
#define OLED_READ_SDA() ((GPIOB->IDR & (1U << OLED_SDA_PIN)) != 0U)

static void soft_i2c_sda_output(void)
{
    BSP_SetGpioMode(GPIOB, OLED_SDA_PIN, 0x7U);
}

static void soft_i2c_sda_input(void)
{
    BSP_SetGpioMode(GPIOB, OLED_SDA_PIN, 0x4U);
}

static void soft_i2c_start(void)
{
    soft_i2c_sda_output();
    OLED_SDA_HIGH();
    OLED_SCL_HIGH();
    BSP_DelayUs(4U);
    OLED_SDA_LOW();
    BSP_DelayUs(4U);
    OLED_SCL_LOW();
}

static void soft_i2c_stop(void)
{
    soft_i2c_sda_output();
    OLED_SCL_LOW();
    OLED_SDA_LOW();
    BSP_DelayUs(4U);
    OLED_SCL_HIGH();
    BSP_DelayUs(4U);
    OLED_SDA_HIGH();
    BSP_DelayUs(4U);
}

static uint8_t soft_i2c_write_byte(uint8_t data)
{
    uint8_t bit;

    soft_i2c_sda_output();
    for (bit = 0U; bit < 8U; bit++)
    {
        OLED_SCL_LOW();
        if ((data & 0x80U) != 0U)
        {
            OLED_SDA_HIGH();
        }
        else
        {
            OLED_SDA_LOW();
        }
        BSP_DelayUs(3U);
        OLED_SCL_HIGH();
        BSP_DelayUs(3U);
        data <<= 1;
    }

    OLED_SCL_LOW();
    soft_i2c_sda_input();
    OLED_SDA_HIGH();
    BSP_DelayUs(2U);
    OLED_SCL_HIGH();
    BSP_DelayUs(3U);

    bit = (uint8_t)OLED_READ_SDA();

    OLED_SCL_LOW();
    soft_i2c_sda_output();
    return (uint8_t)(bit == 0U);
}

static void oled_write_command(uint8_t command)
{
    soft_i2c_start();
    soft_i2c_write_byte(OLED_ADDRESS);
    soft_i2c_write_byte(0x00U);
    soft_i2c_write_byte(command);
    soft_i2c_stop();
}

static void oled_write_data(uint8_t data)
{
    soft_i2c_start();
    soft_i2c_write_byte(OLED_ADDRESS);
    soft_i2c_write_byte(0x40U);
    soft_i2c_write_byte(data);
    soft_i2c_stop();
}

static void oled_set_pos(uint8_t page, uint8_t column)
{
    oled_write_command((uint8_t)(0xB0U + page));
    oled_write_command((uint8_t)(0x10U | ((column >> 4) & 0x0FU)));
    oled_write_command((uint8_t)(column & 0x0FU));
}

void OLED_Clear(void)
{
    uint8_t page;
    uint8_t column;

    for (page = 0U; page < 8U; page++)
    {
        oled_set_pos(page, 0U);
        for (column = 0U; column < 128U; column++)
        {
            oled_write_data(0x00U);
        }
    }
}

void OLED_ShowChar(uint8_t page, uint8_t column, char ch)
{
    uint8_t i;
    const uint8_t *glyph = OLED_Font6x8[(uint8_t)ch];

    oled_set_pos(page, column);
    for (i = 0U; i < 6U; i++)
    {
        oled_write_data(glyph[i]);
    }
}

void OLED_ShowString(uint8_t page, uint8_t column, const char *text)
{
    while ((*text != '\0') && (column <= 122U))
    {
        OLED_ShowChar(page, column, *text);
        column += 6U;
        text++;
    }
}

void OLED_Init(void)
{
    BSP_SetGpioMode(GPIOB, OLED_SCL_PIN, 0x7U);
    BSP_SetGpioMode(GPIOB, OLED_SDA_PIN, 0x7U);
    OLED_SCL_HIGH();
    OLED_SDA_HIGH();

    BSP_DelayMs(100U);
    oled_write_command(0xAEU);
    oled_write_command(0xD5U);
    oled_write_command(0x80U);
    oled_write_command(0xA8U);
    oled_write_command(0x3FU);
    oled_write_command(0xD3U);
    oled_write_command(0x00U);
    oled_write_command(0x40U);
    oled_write_command(0xA1U);
    oled_write_command(0xC8U);
    oled_write_command(0xDAU);
    oled_write_command(0x12U);
    oled_write_command(0x81U);
    oled_write_command(0xCFU);
    oled_write_command(0xD9U);
    oled_write_command(0xF1U);
    oled_write_command(0xDBU);
    oled_write_command(0x30U);
    oled_write_command(0xA4U);
    oled_write_command(0xA6U);
    oled_write_command(0x8DU);
    oled_write_command(0x14U);
    oled_write_command(0x20U);
    oled_write_command(0x02U);
    oled_write_command(0xAFU);
    OLED_Clear();
}
