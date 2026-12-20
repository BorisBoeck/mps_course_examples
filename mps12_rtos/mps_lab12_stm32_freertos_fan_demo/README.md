# MPS12 – STM32 FreeRTOS Fan Demo

Target:
- NUCLEO-F303K8
- STM32CubeMX / STM32CubeIDE
- FreeRTOS with CMSIS-RTOS2

Goal:
A deliberately small RTOS example that reuses hardware from the Smart Fan Controller.

New concepts:
- two RTOS tasks
- scheduling / blocking
- priorities
- one message queue

Architecture:

Potentiometer
     |
 ADC1 + DMA
     |
     v
+----------------+
|  ControlTask   |  every 50 ms
| ADC -> PWM     |---------------> TIM3 PWM -> Fan
| read RPM       |
+-------+--------+
        |
        | fan_status_t every 500 ms
        v
+----------------+
| status queue   |
+-------+--------+
        |
        v
+----------------+
|  DisplayTask   |  BLOCKED while queue is empty
+-------+--------+
        |
        v
   SH1106 OLED

Hardware concurrency:
Timer / ADC / DMA / Input Capture

Software concurrency:
FreeRTOS tasks

## CubeMX configuration

Clock:
- SYSCLK 64 MHz
- HCLK 64 MHz
- PCLK1 32 MHz
- PCLK2 64 MHz

ADC:
- A0 / PA0 / ADC1_IN1
- 12 bit
- external trigger: TIM6 TRGO rising edge
- continuous conversion: disabled
- DMA continuous requests: enabled
- DMA circular, half-word, memory increment enabled

TIM6:
- PSC 6399
- ARR 99
- update rate 100 Hz
- TRGO = Update Event
- no TIM6 interrupt required

PWM:
- D6 / PB1 / TIM3_CH4
- PSC 63
- ARR 999
- 1 kHz PWM

RPM capture:
- D9 / PA8 / TIM1_CH1
- PSC 63
- ARR 65535
- rising edge
- interrupt enabled

OLED:
- PB3 / D13 -> SCLK
- PB5 / D11 -> MOSI
- PA11 / D10 -> DISPLAY_CS
- PB7 / D4 -> DISPLAY_DC
- PB6 / D5 -> DISPLAY_RES
- SPI1 Master, Motorola, 8 bit, MSB first
- CPOL Low, CPHA 1st Edge
- software NSS
- about 4 MHz


HAL time base:
SYS
  Timebase Source: TIM7
- Use TIM7 for HAL time base
- SysTick is then available for FreeRTOS
- TIM6 remains available as ADC trigger

## FreeRTOS objects

Enable FreeRTOS:
Middleware and Software Packs
  FreeRTOS
- Interface: CMSIS_V2

Create task:
- name: controlTask
- entry: StartControlTask
- priority: osPriorityNormal
- stack: 256 words

Create task:
- name: displayTask
- entry: StartDisplayTask
- priority: osPriorityBelowNormal
- stack: 256 words

Create queue:
- name: fanStatusQueue
- length: 4
- item size: sizeof(fan_status_t) = 4 bytes

Expected generated handle:
    fanStatusQueueHandle

## main.c

Add:
    #include "rtos_demo.h"

After peripheral initialization and before osKernelStart():
    rtos_demo_hardware_init();

Example order:
    MX_GPIO_Init();
    MX_DMA_Init();
    MX_ADC1_Init();
    MX_TIM1_Init();
    MX_TIM3_Init();
    MX_TIM6_Init();
    MX_SPI1_Init();

    rtos_demo_hardware_init();

    osKernelInitialize();
    MX_FREERTOS_Init();
    osKernelStart();

## freertos.c

Add:
    #include "rtos_demo.h"

Task bodies:

void StartControlTask(void *argument)
{
    rtos_control_task(argument);
}

void StartDisplayTask(void *argument)
{
    rtos_display_task(argument);
}

## Expected behavior

- Potentiometer controls PWM directly.
- ControlTask runs every 50 ms.
- Every 500 ms it sends input %, PWM % and RPM through the queue.
- DisplayTask waits with osWaitForever.
- While the queue is empty, DisplayTask is BLOCKED and consumes no CPU time.

## Lecture experiment: "Evil Task"

Optional third high-priority task:

void StartBusyTask(void *argument)
{
    for (;;)
    {
        // never blocks
    }
}

Prediction:
A high-priority task that is always READY can starve lower-priority tasks.

Then change it to:

void StartBusyTask(void *argument)
{
    for (;;)
    {
        osDelay(10U);
    }
}

Now BusyTask becomes BLOCKED during the delay and other tasks can run.
