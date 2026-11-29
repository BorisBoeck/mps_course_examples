/*
 * app.c
 *
 *  Created on: 19.11.2026
 *
 *      Author: bboeck
 *     Demonstrates Interrupt priority and preemption
 *
 *   CubeMX configuration:
 *   SYSCLK
 *      HSI => PLL => 64MHz
 *
 *   TIM1:
 *      Clock Source:       Internal Clock
 *      Channel 1:          Input Capture Direct Mode PA8 / D9
 *
 *		Parameter settings:
 *      	Rising Edge
 *      	PSC = 63
 *      	ARR = 65535
 *      	counter frequency = 1 MHz
 *
 *      NVIC:
 *         	capture compare interrupt enabled
 *      	NVIC priority = 1  (to be done in code)

 *   TIM6:
 *      Clock Source:       Internal Clock
 *
 *		Parameter settings:
 *      	PSC = 6399
 *      	ARR = 99
 *      	counter frequency = 10 kHz
 *      	interrupt period = 10 ms
 *      NVIC:
 *         	interrupt enabled
 *      	NVIC priority = 1  (to be done in code)
 *      	NVIC priority = 3
 *
 *   System_Core=>GPIO
 *     		PB0 / D3:
 *     		GPIO_Output
 *     		Label = TESTPIN_TIMER
 *
 *     		PA11 / D10:
 *     		GPIO_Output
 *     		Label = TESTPIN_CAPTURE
 *
 *
 */

#include "app.h"

#include <stdbool.h>

#include "tim.h"
#include "testpin.h"


/*
 * Adjust this value until the TIM6 ISR is approximately
 * 2...4 ms long on the oscilloscope.
 *
 * This delay is used for demonstration only.
 */
#define DEMO_DELAY_LOOPS    20000UL


volatile uint16_t capture_delta = 0;


static uint16_t previous_capture = 0;
static bool first_capture_received = false;



/*
 * Artificial delay used only to make the low-priority
 * ISR clearly visible on the oscilloscope.
 */
static void demo_busy_delay(void)
{
    volatile uint32_t i;

    for (i = 0; i < DEMO_DELAY_LOOPS; i++)
    {
        __NOP();
    }
}


void app_init(void)
{
    capture_delta = 0;

    previous_capture = 0;
    first_capture_received = false;

    testpin_init();


    /* Set interrupt priorities */
    HAL_NVIC_SetPriority(TIM1_CC_IRQn, 1, 0);
    // HAL_NVIC_SetPriority(USART2_IRQn, 2, 0);  // Not used in this example, but important for lab task
    HAL_NVIC_SetPriority(TIM6_DAC1_IRQn, 3, 0);


    /* High-priority Input Capture interrupt. */
    HAL_TIM_IC_Start_IT(&htim1,TIM_CHANNEL_1);


    /* Low-priority periodic interrupt.   */
    HAL_TIM_Base_Start_IT(&htim6);
}


void app_loop(void)
{
    /*
     * Nothing is required here.
     *
     * This example demonstrates interrupt timing
     * and interrupt preemption only.
     */
}


/*
 * High-priority TIM1 Input Capture callback.
 */
void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
    uint16_t current_capture;


    if ((htim->Instance == TIM1) && (htim->Channel == HAL_TIM_ACTIVE_CHANNEL_1))
    {
        testpin_capture_high();


        current_capture = (uint16_t)HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_1);


        if (first_capture_received)
        {
            /*
             * TIM1 counts from 0 to 65535.
             * uint16_t arithmetic automatically handles
             * one timer overflow.
             */
            capture_delta = (uint16_t)(current_capture - previous_capture);
        }
        else
        {
            first_capture_received = true;
        }


        previous_capture = current_capture;


        testpin_capture_low();
    }
}


/*
 * Low-priority TIM6 periodic callback.
 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM6)
    {
        testpin_timer_high();


        /*
         * Artificially extend this ISR.
         *
         * Do not write software like this in the real
         * application. It is used only to demonstrate
         * interrupt preemption.
         */
        demo_busy_delay();


        testpin_timer_low();
    }
}

