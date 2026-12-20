#ifndef DISPLAY_H_
#define DISPLAY_H_

#include "fan_status.h"

void display_init(void);
void display_show_status(const fan_status_t *status);

#endif
