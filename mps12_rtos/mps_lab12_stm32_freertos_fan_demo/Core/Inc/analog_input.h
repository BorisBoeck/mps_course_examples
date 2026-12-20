#ifndef ANALOG_INPUT_H_
#define ANALOG_INPUT_H_

#include <stdint.h>

void analog_input_init(void);
uint16_t analog_input_get_raw(void);
uint8_t analog_input_get_percent(void);

#endif
