#include "pwm.h"

#include "tim.h"

static uint8_t current_duty = 0U;

void pwm_init(void)
{
    (void)HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_4);
    pwm_set_duty(0U);
}

void pwm_set_duty(uint8_t percent)
{
    if (percent > 100U)
    {
        percent = 100U;
    }

    /*
     * ARR = 999 -> valid compare values 0...999.
     */
    uint32_t compare = ((uint32_t)percent * 999U) / 100U;

    __HAL_TIM_SET_COMPARE(&htim3,
                          TIM_CHANNEL_4,
                          compare);

    current_duty = percent;
}

uint8_t pwm_get_duty(void)
{
    return current_duty;
}
