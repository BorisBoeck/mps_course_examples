/*
 * app.h
 *
 *  Created on: 19.11.2026
 *      Author: bboeck
 */

#ifndef APP_H_
#define APP_H_

#include <stdint.h>

void app_init(void);
void app_loop(void);

extern volatile uint16_t capture_delta;

#endif /* APP_H_ */
