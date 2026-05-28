/*  
 *  Nanjing JIYU Technology Co.,Ltd All rights reserved.
 *  Copyright (C) 2022 
 *  ==============================================================
 * 
 *  main.c 
 *    主循环
 *
 *  --------------------------------------------------------------
 *  
 */

#include "main.h"

#include "status.h"

#include "device.h"
#include "peripheral.h"


#define MAXSPEED  400
  

int main(void)
{
  HAL_Init();                     /* HAL相关功能初始化 */
  system_clock_init();            /* 系统时钟设置与延时功能设置 */

  peripheral_init();              /* MCU外设初始化 */

  while (1)
  {
    
    if (GRAY_S1 == 0)
    {
		delay_ms(3000);
			

		motor_fire_pwm_set(-1000);
		delay_ms(180);
		motor_fire_pwm_set(-100);
		delay_ms(50);
		motor_fire_pwm_set(0);
		
		delay_ms(2000);
		motor_fire_pwm_set(1000);
		delay_ms(200);
		motor_fire_pwm_set(0);

    }
    
    delay_ms(50);
  }
}

