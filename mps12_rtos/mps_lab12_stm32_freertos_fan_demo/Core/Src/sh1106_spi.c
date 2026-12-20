#include "sh1106_spi.h"

#include <string.h>
#include "font5x7.h"
#include "main.h"
#include "spi.h"

#define SH1106_PAGES          (SH1106_HEIGHT / 8U)
#define SH1106_BUFFER_SIZE    (SH1106_WIDTH * SH1106_PAGES)
#define SH1106_COLUMN_OFFSET  2U

static uint8_t framebuffer[SH1106_BUFFER_SIZE];
static uint8_t cursor_x;
static uint8_t cursor_page;

static void cs_low(void)
{
    HAL_GPIO_WritePin(DISPLAY_CS_GPIO_Port,
                      DISPLAY_CS_Pin,
                      GPIO_PIN_RESET);
}

static void cs_high(void)
{
    HAL_GPIO_WritePin(DISPLAY_CS_GPIO_Port,
                      DISPLAY_CS_Pin,
                      GPIO_PIN_SET);
}

static void dc_command(void)
{
    HAL_GPIO_WritePin(DISPLAY_DC_GPIO_Port,
                      DISPLAY_DC_Pin,
                      GPIO_PIN_RESET);
}

static void dc_data(void)
{
    HAL_GPIO_WritePin(DISPLAY_DC_GPIO_Port,
                      DISPLAY_DC_Pin,
                      GPIO_PIN_SET);
}

static void write_command(uint8_t command)
{
    dc_command();
    cs_low();
    (void)HAL_SPI_Transmit(&hspi1, &command, 1U, 100U);
    cs_high();
}

static void write_data(const uint8_t *data, uint16_t length)
{
    dc_data();
    cs_low();
    (void)HAL_SPI_Transmit(&hspi1,
                           (uint8_t *)data,
                           length,
                           100U);
    cs_high();
}

static void hardware_reset(void)
{
    HAL_GPIO_WritePin(DISPLAY_RES_GPIO_Port,
                      DISPLAY_RES_Pin,
                      GPIO_PIN_RESET);
    HAL_Delay(10U);

    HAL_GPIO_WritePin(DISPLAY_RES_GPIO_Port,
                      DISPLAY_RES_Pin,
                      GPIO_PIN_SET);
    HAL_Delay(10U);
}

bool sh1106_init(void)
{
    /*
     * Ensures SCLK is already at CPOL=0 idle level
     * before the first CS LOW.
     */
    __HAL_SPI_ENABLE(&hspi1);

    hardware_reset();

    write_command(0xAE);
    write_command(0xD5); write_command(0x80);
    write_command(0xA8); write_command(0x3F);
    write_command(0xD3); write_command(0x00);
    write_command(0x40);
    write_command(0xAD); write_command(0x8B);
    write_command(0xA1);
    write_command(0xC8);
    write_command(0xDA); write_command(0x12);
    write_command(0x81); write_command(0x7F);
    write_command(0xD9); write_command(0x1F);
    write_command(0xDB); write_command(0x40);
    write_command(0x33);
    write_command(0xA4);
    write_command(0xA6);

    sh1106_fill(false);
    sh1106_update();

    write_command(0xAF);

    return true;
}

void sh1106_fill(bool on)
{
    memset(framebuffer,
           on ? 0xFF : 0x00,
           sizeof(framebuffer));

    cursor_x = 0U;
    cursor_page = 0U;
}

void sh1106_update(void)
{
    for (uint8_t page = 0U; page < SH1106_PAGES; page++)
    {
        uint8_t column = SH1106_COLUMN_OFFSET;

        write_command((uint8_t)(0xB0U + page));
        write_command((uint8_t)(0x00U | (column & 0x0FU)));
        write_command((uint8_t)(0x10U | ((column >> 4U) & 0x0FU)));

        write_data(&framebuffer[(uint16_t)page * SH1106_WIDTH],
                   SH1106_WIDTH);
    }
}

void sh1106_set_cursor(uint8_t x, uint8_t page)
{
    cursor_x = (x < SH1106_WIDTH) ? x : 0U;
    cursor_page = (page < SH1106_PAGES) ? page : 0U;
}

void sh1106_write_char(char c)
{
    uint8_t glyph[5];

    if ((cursor_x + 6U) > SH1106_WIDTH)
    {
        cursor_x = 0U;
        cursor_page++;

        if (cursor_page >= SH1106_PAGES)
        {
            cursor_page = 0U;
        }
    }

    font5x7_get(c, glyph);

    uint16_t index =
        (uint16_t)cursor_page * SH1106_WIDTH + cursor_x;

    for (uint8_t i = 0U; i < 5U; i++)
    {
        framebuffer[index + i] = glyph[i];
    }

    framebuffer[index + 5U] = 0x00U;
    cursor_x += 6U;
}

void sh1106_write_string(const char *text)
{
    if (text == NULL)
    {
        return;
    }

    while (*text != '\0')
    {
        sh1106_write_char(*text++);
    }
}
