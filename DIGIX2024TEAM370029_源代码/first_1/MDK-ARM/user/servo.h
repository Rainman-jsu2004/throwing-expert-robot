/*  
 *  Nanjing JIYU Technology Co.,Ltd All rights reserved.
 *  Copyright (C) 2023 
 *  ==============================================================
 * 
 * servo.c 
 *    ?????????
 *
 *  --------------------------------------------------------------
 *  
 */

#ifndef _SERVO_H
#define _SERVO_H

#include "main.h"
void ServoSet_1(float j);
void ServoSet_2(float j);
void ServoInit(void);
void ServoDown(void);
void ServoGrab(void);
void ServoRelease(void);
void ServoUp_1(void);
void ServoUp_2(void);
#endif
