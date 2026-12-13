#ifndef SSD1306_SPI_H_
#define SSD1306_SPI_H_

#include <stdbool.h>
#include <stdint.h>

#define SSD1306_WIDTH   128U
#define SSD1306_HEIGHT   64U

bool ssd1306_init(void);
void ssd1306_fill(bool on);
void ssd1306_update(void);
void ssd1306_set_cursor(uint8_t x, uint8_t page);
void ssd1306_write_char(char c);
void ssd1306_write_string(const char *text);

#endif
