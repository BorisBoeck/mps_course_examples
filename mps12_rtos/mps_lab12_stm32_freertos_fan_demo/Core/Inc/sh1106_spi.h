#ifndef SH1106_SPI_H_
#define SH1106_SPI_H_

#include <stdbool.h>
#include <stdint.h>

#define SH1106_WIDTH  128U
#define SH1106_HEIGHT  64U

bool sh1106_init(void);
void sh1106_fill(bool on);
void sh1106_update(void);
void sh1106_set_cursor(uint8_t x, uint8_t page);
void sh1106_write_char(char c);
void sh1106_write_string(const char *text);

#endif
