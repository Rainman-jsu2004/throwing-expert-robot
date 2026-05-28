/*  
 *  Nanjing JIYU Technology Co.,Ltd All rights reserved.
 *  Copyright (C) 2023 
 *  ==============================================================
 * 
 *  motor.h
 *    ???????????
 *
 *  --------------------------------------------------------------
 *  
 */

#ifndef _MOTOR_H
#define _MOTOR_H

#include "main.h"

void MotorInit(void);

void MotorRightSet_2(int p);

void MotorLeftSet_2(int p);

void MotorRightSet_1(int p);

void MotorLeftSet_1(int p);

int MotorLimit(int l);

void Motor_l(int p);

void Motor_r(int p);
#endif
