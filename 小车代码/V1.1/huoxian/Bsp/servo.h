#ifndef __SERVO_H__
#define __SERVO_H__

#include "main.h"

void servo_init(void);

void servo_grab(void);
void servo_release(void);
unsigned char servo_up_to_top(void);
void servo_up(void);
void servo_stop(void);
void servo_down(void);

#endif
