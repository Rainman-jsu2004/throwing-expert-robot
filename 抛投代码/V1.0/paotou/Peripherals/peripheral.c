/*  
 *  Nanjing JIYU Technology Co.,Ltd All rights reserved.
 *  Copyright (C) 2022 
 *  ==============================================================
 * 
 *  peripheral.c
 *    外设初始化管理
 *
 *  --------------------------------------------------------------
 *  
 */

#include "peripheral.h"


void peripheral_init(void)
{

  gpio_init();

  uart3_init();

  timer_init();
}


