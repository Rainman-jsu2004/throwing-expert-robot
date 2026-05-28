#include "servo.h"
extern TIM_HandleTypeDef htim4;
extern uint8_t choose;
extern uint8_t count;
extern uint8_t servo_down;
void ServoInit(void)                                     
{
    HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_1);    // 
    HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_2);    // 
    HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_3);    // 
    HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_4);    // 
    __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, 1500);    // 
    __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_2, 1000);    // 
    __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_3, 1500);    // 
    __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_4, 1500);    // 
}
void ServoSet_1(float j)
{
	__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_2, j / 180 * 2000 + 500);
}
void ServoSet_2(float j)
{
	__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, j / 180 * 2000 + 500);
}
void ServoGrab(void)                                     
{
   ServoSet_1(135);
}
void ServoRelease(void)                                     
{
    ServoSet_1(10);   // 
}
void ServoUp_1(void)
{
	ServoSet_2(0);
	if(count==0)
	{
		static uint16_t tim_1=0;
		tim_1++;
		if(tim_1>10)
		{
			ServoSet_2(90);
		}
	}
	else if(count==1)
	{
		static uint16_t tim_2=0;
		tim_2++;
		if(tim_2>10)
		{
			ServoSet_2(90);
		}
	}
	else if(count==2)
	{
		static uint16_t tim_3=0;
		tim_3++;
		if(tim_3>10)
		{
			ServoSet_2(90);
		}
	}
}
void ServoUp_2(void)
{
	ServoSet_2(0);
	if(count==0)
	{
		static uint16_t tim_17=0;
		tim_17++;
		if(tim_17>35)
		{
			ServoSet_2(90);
		}
	}
	else if(count==1)
	{
		static uint16_t tim_18=0;
		tim_18++;
		if(tim_18>35)
		{
			ServoSet_2(90);
		}
	}
	else if(count==2)
	{
		static uint16_t tim_19=0;
		tim_19++;
		if(tim_19>35)
		{
			ServoSet_2(90);
		}
	}
}

void ServoDown(void)                                     
{
   ServoSet_2(180);
	if(servo_down==0)
	{
		static uint16_t tim_1=0;
		tim_1++;
		if(tim_1>42)
		{
			ServoSet_2(90);
		}
	}
	else if(servo_down==1)
	{
		static uint16_t tim_2=0;
		tim_2++;
		if(tim_2>42)
		{
			ServoSet_2(90);
		}
	}
	else if(servo_down==2)
	{
		static uint16_t tim_3=0;
		tim_3++;
		if(tim_3>42)
		{
			ServoSet_2(90);
		}
	}
}
