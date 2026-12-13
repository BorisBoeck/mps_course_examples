#ifndef DS18B20_H_
#define DS18B20_H_
#include <stdbool.h>
#include <stdint.h>
bool ds18b20_is_present(void);
bool ds18b20_start_conversion(void);
bool ds18b20_read_temperature_tenths(int16_t *temperature_tenths);
#endif
