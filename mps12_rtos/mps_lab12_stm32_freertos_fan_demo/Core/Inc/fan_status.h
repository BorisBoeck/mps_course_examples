#ifndef FAN_STATUS_H_
#define FAN_STATUS_H_

#include <stdint.h>

typedef struct
{
    uint8_t input_percent;
    uint8_t pwm_percent;
    uint16_t rpm;
} fan_status_t;

#endif
