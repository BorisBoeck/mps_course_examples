/*
 * testpin.h
 *
 *  Created on: 28.11.2026
 *      Author: bboeck
 */

#ifndef TESTPIN_H_
#define TESTPIN_H_

void testpin_init(void);

void testpin_timer_high(void);
void testpin_timer_low(void);
void testpin_timer_toggle(void);

void testpin_capture_high(void);
void testpin_capture_low(void);
void testpin_capture_toggle(void);

#endif /* TESTPIN_H_ */
