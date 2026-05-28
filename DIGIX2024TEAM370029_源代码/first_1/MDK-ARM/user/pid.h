#ifndef _PID_H
#define _PID_H

#include "main.h"

void PWM_Xianfu(int max,int *PWM1,int *PWM2);
float PID_out();
void process_received_data(float n1, float n3);
#endif
