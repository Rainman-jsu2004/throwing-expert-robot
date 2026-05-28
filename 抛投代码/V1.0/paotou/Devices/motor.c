/*  
 *  Nanjing JIYU Technology Co.,Ltd All rights reserved.
 *  Copyright (C) 2022 
 *  ==============================================================
 * 
 *  motor.c 
 *    电机控制功能的实现
 *
 *  --------------------------------------------------------------
 *  
 */

#include "motor.h"

extern TIM_HandleTypeDef htim3;


/*-----------------------------  TB6612,电机方向和端电压(PWM占空比)值  -------------------------------------*/

void motor_pwm_set1(int p)                                     //左前电机
{
  if (p >= 0)                                                         //控制电机顺时针旋转
  {
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_15, GPIO_PIN_SET);
  }
  else                                                                //控制电机逆时针旋转
  {
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14, GPIO_PIN_SET);              //BIN1
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_15, GPIO_PIN_RESET);            //BIN2
  }
  __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, abs(p));
}


void motor_pwm_set2(int p)                                     //左后电机
{
  if (p >= 0)                                                         //控制电机顺时针旋转
  {
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);               //AIN1
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);             //AIN2
  }
  else                                                                //控制电机逆时针旋转
  {

    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);
  }
  __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, abs(p));
}


void motor_pwm_set3(int p)                                      //右后电机
{
  if (p >= 0)                                                          //控制电机顺时针旋转
  {
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_4, GPIO_PIN_SET);                //BIN1
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_5, GPIO_PIN_RESET);              //BIN2
  }
  else                                                                 //控制电机逆时针旋转
  {
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_4, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_5, GPIO_PIN_SET);
  }
  __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, abs(p));                 //注意电机3是通道4控制
}


void motor_pwm_set4(int p)                                       //右前电机
{
  if (p >= 0)                                                           //控制电机顺时针旋转
  {
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_6, GPIO_PIN_SET);                 //AIN1
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_7, GPIO_PIN_RESET);               //AIN2
  }
  else                                                                  //控制电机逆时针旋转
  {
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_6, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_7, GPIO_PIN_SET);
  }
  __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, abs(p));
}


void motor_transporter_pwm_set(int s)
{
  motor_pwm_set1(-s);
}


void motor_fire_pwm_set(int s)
{
  motor_pwm_set4(s);
}






