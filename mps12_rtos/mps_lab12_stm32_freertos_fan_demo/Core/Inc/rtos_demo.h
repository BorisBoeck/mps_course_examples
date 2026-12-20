#ifndef RTOS_DEMO_H_
#define RTOS_DEMO_H_

void rtos_demo_hardware_init(void);
void rtos_control_task(void *argument);
void rtos_display_task(void *argument);

#endif
