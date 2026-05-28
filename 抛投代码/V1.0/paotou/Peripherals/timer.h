/*  
 *  Nanjing JIYU Technology Co.,Ltd All rights reserved.
 *  Copyright (C) 2022 
 *  ==============================================================
 * 
 *  timer.h
 *    初始化接口
 *
 *  --------------------------------------------------------------
 *  
 */

#ifndef _TIMER_H
#define _TIMER_H

#include "system.h"


void timer_init(void);

void timer6_start_count(void);
int timer6_stop_count(void);

#endif

