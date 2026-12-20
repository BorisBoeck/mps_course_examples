#include "display.h"

#include <stdio.h>
#include "sh1106_spi.h"

void display_init(void)
{
    (void)sh1106_init();

    sh1106_fill(false);
    sh1106_set_cursor(0U, 0U);
    sh1106_write_string("RTOS FAN DEMO");
    sh1106_set_cursor(0U, 2U);
    sh1106_write_string("WAITING...");
    sh1106_update();
}

void display_show_status(const fan_status_t *status)
{
    if (status == NULL)
    {
        return;
    }

    char line[22];

    sh1106_fill(false);

    sh1106_set_cursor(0U, 0U);
    sh1106_write_string("RTOS FAN DEMO");

    (void)snprintf(line, sizeof(line),
                   "INPUT: %3u%%",
                   status->input_percent);
    sh1106_set_cursor(0U, 2U);
    sh1106_write_string(line);

    (void)snprintf(line, sizeof(line),
                   "PWM:   %3u%%",
                   status->pwm_percent);
    sh1106_set_cursor(0U, 3U);
    sh1106_write_string(line);

    (void)snprintf(line, sizeof(line),
                   "RPM: %5u",
                   status->rpm);
    sh1106_set_cursor(0U, 4U);
    sh1106_write_string(line);

    sh1106_update();
}
