#ifndef ONEWIRE_H_
#define ONEWIRE_H_
#include <stdbool.h>
#include <stdint.h>
void onewire_init(void);
bool onewire_reset(void);
void onewire_write_bit(bool value);
bool onewire_read_bit(void);
void onewire_write_byte(uint8_t value);
uint8_t onewire_read_byte(void);
#endif
