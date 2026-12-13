#include "app.h"
#include "ssd1306_spi.h"

void app_init(void)
{
    (void)ssd1306_init();

    ssd1306_fill(false);
    ssd1306_set_cursor(0U, 0U);
    ssd1306_write_string("SMART FAN");
    ssd1306_set_cursor(0U, 2U);
    ssd1306_write_string("SPI OLED");
    ssd1306_set_cursor(0U, 4U);
    ssd1306_write_string("RPM: 5230");
    ssd1306_set_cursor(0U, 5U);
    ssd1306_write_string("PWM: 60%");
    ssd1306_update();
}

void app_loop(void)
{
}
