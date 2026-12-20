#include "rtos_demo.h"

#include <stdint.h>
#include "cmsis_os2.h"

#include "analog_input.h"
#include "display.h"
#include "fan_status.h"
#include "pwm.h"
#include "speed_sensor.h"

extern osMessageQueueId_t fanStatusQueueHandle;

void rtos_demo_hardware_init(void)
{
    analog_input_init();
    pwm_init();
    speed_sensor_init();
    display_init();

    pwm_set_duty(0U);
}

void rtos_control_task(void *argument)
{
    (void)argument;

    const uint32_t control_period_ms = 50U;
    const uint8_t status_divider = 10U;

    uint8_t status_counter = 0U;

    for (;;)
    {
        uint8_t input_percent = analog_input_get_percent();
        uint8_t pwm_percent = input_percent;

        pwm_set_duty(pwm_percent);

        status_counter++;

        if (status_counter >= status_divider)
        {
            status_counter = 0U;

            fan_status_t status;
            status.input_percent = input_percent;
            status.pwm_percent = pwm_percent;
            status.rpm = speed_sensor_get_rpm();

            (void)osMessageQueuePut(fanStatusQueueHandle,
                                    &status,
                                    0U,
                                    0U);
        }

        /*
         * osDelay() BLOCKS this task.
         * It does not busy-wait.
         */
        osDelay(control_period_ms);
    }
}

void rtos_display_task(void *argument)
{
    (void)argument;

    fan_status_t status;

    for (;;)
    {
        /*
         * While the queue is empty, this task is BLOCKED.
         */
        osStatus_t result = osMessageQueueGet(fanStatusQueueHandle,
                              	  	  	  	  &status,
											  NULL,
											  osWaitForever);

        if (result == osOK)
        {
            display_show_status(&status);
        }
    }
}
