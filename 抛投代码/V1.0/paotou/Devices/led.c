/*  
 *  Nanjing JIYU Technology Co.,Ltd All rights reserved.
 *  Copyright (C) 2022 
 *  ==============================================================
 * 
 *  led.c 
 *    车上灯光控制实现
 *
 *  --------------------------------------------------------------
 *  
 */
 
#include "led.h"

#include "peripheral.h"


void led_on(void)
{
  HAL_GPIO_WritePin(GPIOC,GPIO_PIN_13,GPIO_PIN_RESET);	  
}


void led_off(void)
{
  HAL_GPIO_WritePin(GPIOC,GPIO_PIN_13,GPIO_PIN_SET);		
}

