/*
 * testpin.c
 *
 *  Created on: 28.11.2026
 *      Author: bboeck
 */


#include "testpin.h"

#include "main.h"


void testpin_init(void)
{
    HAL_GPIO_WritePin(TESTPIN_TIMER_GPIO_Port, TESTPIN_TIMER_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(TESTPIN_CAPTURE_GPIO_Port, TESTPIN_CAPTURE_Pin, GPIO_PIN_RESET);
}


void testpin_timer_high(void)
{
    HAL_GPIO_WritePin(TESTPIN_TIMER_GPIO_Port, TESTPIN_TIMER_Pin, GPIO_PIN_SET);
}


void testpin_timer_low(void)
{
    HAL_GPIO_WritePin(TESTPIN_TIMER_GPIO_Port, TESTPIN_TIMER_Pin, GPIO_PIN_RESET);
}


void testpin_timer_toggle(void)
{
    HAL_GPIO_TogglePin(TESTPIN_TIMER_GPIO_Port, TESTPIN_TIMER_Pin);
}


void testpin_capture_high(void)
{
    HAL_GPIO_WritePin(TESTPIN_CAPTURE_GPIO_Port, TESTPIN_CAPTURE_Pin, GPIO_PIN_SET);
}


void testpin_capture_low(void)
{
    HAL_GPIO_WritePin(TESTPIN_CAPTURE_GPIO_Port, TESTPIN_CAPTURE_Pin, GPIO_PIN_RESET);
}


void testpin_capture_toggle(void)
{
    HAL_GPIO_TogglePin(TESTPIN_CAPTURE_GPIO_Port, TESTPIN_CAPTURE_Pin);
}
