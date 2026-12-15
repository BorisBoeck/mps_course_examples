#include "ssd1306_spi.h"

#include <string.h>
#include "font5x7.h"
#include "main.h"
#include "spi.h"

#define SSD1306_PAGES       (SSD1306_HEIGHT / 8U)
#define SSD1306_BUFFER_SIZE (SSD1306_WIDTH * SSD1306_PAGES)

#define DISPLAY_COLUMN_OFFSET   2U

static uint8_t framebuffer[SSD1306_BUFFER_SIZE];
static uint8_t cursor_x;
static uint8_t cursor_page;

static void cs_low(void)  { HAL_GPIO_WritePin(DISPLAY_CS_GPIO_Port, DISPLAY_CS_Pin, GPIO_PIN_RESET); }
static void cs_high(void) { HAL_GPIO_WritePin(DISPLAY_CS_GPIO_Port, DISPLAY_CS_Pin, GPIO_PIN_SET); }
static void dc_cmd(void)  { HAL_GPIO_WritePin(DISPLAY_DC_GPIO_Port, DISPLAY_DC_Pin, GPIO_PIN_RESET); }
static void dc_data(void) { HAL_GPIO_WritePin(DISPLAY_DC_GPIO_Port, DISPLAY_DC_Pin, GPIO_PIN_SET); }

static void write_command(uint8_t value)
{
    dc_cmd();
    cs_low();
    (void)HAL_SPI_Transmit(&hspi1, &value, 1U, 100U);
    cs_high();
}

static void write_data(const uint8_t *data, uint16_t length)
{
    dc_data();
    cs_low();

    HAL_SPI_Transmit(&hspi1, (uint8_t *)data, length, 100U);

    cs_high();
}

static void reset_display(void)
{
    HAL_GPIO_WritePin(DISPLAY_RES_GPIO_Port, DISPLAY_RES_Pin, GPIO_PIN_SET);
    HAL_Delay(10U);
    HAL_GPIO_WritePin(DISPLAY_RES_GPIO_Port, DISPLAY_RES_Pin, GPIO_PIN_RESET);
    HAL_Delay(10U);
    HAL_GPIO_WritePin(DISPLAY_RES_GPIO_Port, DISPLAY_RES_Pin, GPIO_PIN_SET);
    HAL_Delay(10U);
}

bool ssd1306_init(void)
{
	cs_high();
	dc_data();

	/* Enable SPI before selecting the display.
	 * This ensures that SCLK has already settled to its CPOL = LOW idle state before CS becomes active.*/
    __HAL_SPI_ENABLE(&hspi1);
    HAL_Delay(1U);

    reset_display();

    write_command(0xAE);
    write_command(0xD5); write_command(0x80);
    write_command(0xA8); write_command(0x3F);
    write_command(0xD3); write_command(0x00);
    write_command(0x40);
    write_command(0x8D); write_command(0x14);
    write_command(0x20); write_command(0x00);
    write_command(0xA1);
    write_command(0xC8);
    write_command(0xDA); write_command(0x12);
    write_command(0x81); write_command(0x7F);
    write_command(0xD9); write_command(0xF1);
    write_command(0xDB); write_command(0x40);
    write_command(0xA4);
    write_command(0xA6);
    write_command(0xAF);

    ssd1306_fill(false);
    ssd1306_update();
    return true;
}

void ssd1306_fill(bool on)
{
    memset(framebuffer, on ? 0xFF : 0x00, sizeof(framebuffer));
    cursor_x = 0U;
    cursor_page = 0U;
}




void ssd1306_update(void)
{
    for (uint8_t page = 0U; page < 8U; page++)
    {
        uint8_t column = DISPLAY_COLUMN_OFFSET;

        /* Select page 0...7  */
        write_command((uint8_t)(0xB0U + page));

        /* Set lower 4 bits of column address  */
        write_command((uint8_t)(0x00U | (column & 0x0FU)));

        /* Set upper 4 bits of column address */
        write_command((uint8_t)(0x10U | ((column >> 4U) & 0x0FU)));

        /* Send 128 bytes belonging to this page.   */
        write_data(&framebuffer[page * SSD1306_WIDTH], SSD1306_WIDTH);

    }
}





void ssd1306_set_cursor(uint8_t x, uint8_t page)
{
    cursor_x = (x < SSD1306_WIDTH) ? x : 0U;
    cursor_page = (page < SSD1306_PAGES) ? page : 0U;
}

void ssd1306_write_char(char c)
{
    uint8_t glyph[5];
    font5x7_get(c, glyph);

    if ((cursor_x + 6U) > SSD1306_WIDTH)
    {
        cursor_x = 0U;
        cursor_page = (uint8_t)((cursor_page + 1U) % SSD1306_PAGES);
    }

    uint16_t index = (uint16_t)cursor_page * SSD1306_WIDTH + cursor_x;

    for (uint8_t i = 0U; i < 5U; i++) framebuffer[index + i] = glyph[i];
    framebuffer[index + 5U] = 0x00U;
    cursor_x += 6U;
}

void ssd1306_write_string(const char *text)
{
    if (text == NULL) return;
    while (*text != '\0') ssd1306_write_char(*text++);
}
