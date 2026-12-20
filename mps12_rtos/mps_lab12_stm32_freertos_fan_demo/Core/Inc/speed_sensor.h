#ifndef SPEED_SENSOR_H_
#define SPEED_SENSOR_H_

#include <stdint.h>

void speed_sensor_init(void);
uint16_t speed_sensor_get_rpm(void);

#endif
