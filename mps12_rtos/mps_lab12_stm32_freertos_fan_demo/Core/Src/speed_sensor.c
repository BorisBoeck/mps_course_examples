#include "speed_sensor.h"

#include <stdbool.h>
#include "tim.h"

#define RPM_NUMERATOR 5000000UL

static volatile uint16_t previous_capture = 0U;
static volatile uint16_t capture_delta = 0U;
static volatile bool first_capture_received = false;

void speed_sensor_init(void)
{
    previous_capture = 0U;
    capture_delta = 0U;
    first_capture_received = false;

    (void)HAL_TIM_IC_Start_IT(&htim1, TIM_CHANNEL_1);
}

uint16_t speed_sensor_get_rpm(void)
{
    uint16_t delta = capture_delta;

    if (delta == 0U)
    {
        return 0U;
    }

    uint32_t rpm = RPM_NUMERATOR / delta;

    if (rpm > 65535U)
    {
        rpm = 65535U;
    }

    return (uint16_t)rpm;
}

void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
    if ((htim->Instance == TIM1) &&
        (htim->Channel == HAL_TIM_ACTIVE_CHANNEL_1))
    {
        uint16_t current_capture =
            (uint16_t)HAL_TIM_ReadCapturedValue(
                htim,
                TIM_CHANNEL_1);

        if (first_capture_received)
        {
            capture_delta =
                (uint16_t)(current_capture - previous_capture);
        }
        else
        {
            first_capture_received = true;
        }

        previous_capture = current_capture;
    }
}
