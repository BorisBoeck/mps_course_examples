#include "app.h"
#include <stdbool.h>
#include <stdint.h>
#include "ds18b20.h"
#include "main.h"
#include "onewire.h"

volatile int16_t example_temperature_tenths = 0;
volatile bool example_temperature_valid = false;

typedef enum
{
    TEMP_START_CONVERSION = 0,
    TEMP_WAIT_FOR_CONVERSION
} temp_state_t;

static temp_state_t state = TEMP_START_CONVERSION;
static uint32_t conversion_start_ms = 0U;

void app_init(void)
{
    onewire_init();
    example_temperature_valid = ds18b20_is_present();
}

void app_loop(void)
{
    switch (state)
    {
        case TEMP_START_CONVERSION:
            if (ds18b20_start_conversion())
            {
                conversion_start_ms = HAL_GetTick();
                state = TEMP_WAIT_FOR_CONVERSION;
            }
            else
            {
                example_temperature_valid = false;
            }
            break;

        case TEMP_WAIT_FOR_CONVERSION:
            if ((HAL_GetTick() - conversion_start_ms) >= 750U)
            {
                example_temperature_valid =
                    ds18b20_read_temperature_tenths(
                        (int16_t *)&example_temperature_tenths);
                state = TEMP_START_CONVERSION;
            }
            break;

        default:
            state = TEMP_START_CONVERSION;
            break;
    }
}
