#ifndef PWM_H_
#define PWM_H_

#include <stdint.h>

void pwm_init(void);
void pwm_set_duty(uint8_t percent);
uint8_t pwm_get_duty(void);

#endif
