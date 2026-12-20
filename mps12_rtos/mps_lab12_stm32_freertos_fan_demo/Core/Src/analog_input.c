#include "analog_input.h"

#include "adc.h"
#include "tim.h"

#define ADC_BUFFER_SIZE 10U
#define ADC_MAX_VALUE   4095U

static volatile uint16_t adc_buffer[ADC_BUFFER_SIZE];

void analog_input_init(void)
{
    (void)HAL_ADCEx_Calibration_Start(&hadc1, ADC_SINGLE_ENDED);

    (void)HAL_ADC_Start_DMA(&hadc1,
                            (uint32_t *)adc_buffer,
                            ADC_BUFFER_SIZE);

    /*
     * TIM6 generates ADC triggers through TRGO.
     */
    (void)HAL_TIM_Base_Start(&htim6);
}

uint16_t analog_input_get_raw(void)
{
    uint32_t sum = 0U;

    for (uint32_t i = 0U; i < ADC_BUFFER_SIZE; i++)
    {
        sum += adc_buffer[i];
    }

    return (uint16_t)(sum / ADC_BUFFER_SIZE);
}

uint8_t analog_input_get_percent(void)
{
    uint32_t raw = analog_input_get_raw();
    return (uint8_t)((raw * 100U) / ADC_MAX_VALUE);
}
