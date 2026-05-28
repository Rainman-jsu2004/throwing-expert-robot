/*  
 *  Nanjing JIYU Technology Co.,Ltd All rights reserved.
 *  Copyright (C) 2022 
 *  ==============================================================
 * 
 *  motor.c 
 *  每个轮子的速度/方向完全由传入的 p 决定，p 的绝对值直接映射成 PWM 占空比
 *
 *  --------------------------------------------------------------
 *  
 */

#include "motor.h"
#include "gpio.h"
extern TIM_HandleTypeDef htim2;

void MotorInit(void){
	HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1); 
	HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_3); 
	HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2);                            
	HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_4);          
}
/*-----------------------------  TB6612,????????(PWM???)?  -------------------------------------*/

void MotorLeftSet_2(int p)   //behind  （左轮后）
{
	
	if (p < 0)   //反转
	{
		HAL_GPIO_WritePin(MotorLeftDir1_GPIO_Port, MotorLeftDir1_Pin, GPIO_PIN_SET);
		HAL_GPIO_WritePin(MotorLeftDir2_GPIO_Port, MotorLeftDir2_Pin, GPIO_PIN_RESET);
	}
	else        //正转
	{
		HAL_GPIO_WritePin(MotorLeftDir1_GPIO_Port, MotorLeftDir1_Pin, GPIO_PIN_RESET);          //BIN1
		HAL_GPIO_WritePin(MotorLeftDir2_GPIO_Port, MotorLeftDir2_Pin, GPIO_PIN_SET);            //BIN2
	}
	__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_4, abs(MotorLimit(p)));
}


void MotorRightSet_2(int p)   //（右轮后）
{
	
	if (p < 0)    //反转
	{
		HAL_GPIO_WritePin(MotorRightDir1_GPIO_Port, MotorRightDir1_Pin, GPIO_PIN_RESET);         //AIN1
		HAL_GPIO_WritePin(MotorRightDir2_GPIO_Port, MotorRightDir2_Pin, GPIO_PIN_SET);           //AIN2
	}
	else          //正转
	{
		HAL_GPIO_WritePin(MotorRightDir1_GPIO_Port, MotorRightDir1_Pin, GPIO_PIN_SET);
		HAL_GPIO_WritePin(MotorRightDir2_GPIO_Port, MotorRightDir2_Pin, GPIO_PIN_RESET);
	}
	__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, abs(MotorLimit(p)));
}

void MotorLeftSet_1(int p)  //before   （左轮前）
{
	
	if (p > 0)    //正转
	{
		HAL_GPIO_WritePin(MotorLeftDir3_GPIO_Port, MotorLeftDir3_Pin, GPIO_PIN_SET);
		HAL_GPIO_WritePin(MotorLeftDir4_GPIO_Port, MotorLeftDir4_Pin, GPIO_PIN_RESET);
	}
	else         //反转
	{
		HAL_GPIO_WritePin(MotorLeftDir3_GPIO_Port, MotorLeftDir3_Pin, GPIO_PIN_RESET);          //BIN1
		HAL_GPIO_WritePin(MotorLeftDir4_GPIO_Port, MotorLeftDir4_Pin, GPIO_PIN_SET);            //BIN2
	}
	__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, abs(MotorLimit(p)));
}


void MotorRightSet_1(int p)                                     //before   （右轮前）
{
	
	if (p > 0)   //正转
	{
		HAL_GPIO_WritePin(GPIOC,GPIO_PIN_0,0);               //AIN1
		HAL_GPIO_WritePin(GPIOC,GPIO_PIN_2,1);             //AIN2
	}
	else         //反转
	{
		HAL_GPIO_WritePin(GPIOC,GPIO_PIN_0,1);               //AIN1
		HAL_GPIO_WritePin(GPIOC,GPIO_PIN_2,0);
	}
	__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_3, abs(MotorLimit(p)));
}

void Motor_r(int p)       //整体左轮运动
{
	   MotorLeftSet_1(p);   //左前轮
	   MotorLeftSet_2(p);   //左后轮
}
void Motor_l(int p)       //整体右轮运动
{
	   MotorRightSet_1(p);  //右前轮
	   MotorRightSet_2(p);  //右后轮
}

int MotorLimit(int l)   //限制 PWM 占空比
{
	if(l>1000) return 1000;
	else if(l<-1000) return -1000;
	else return l;
}


