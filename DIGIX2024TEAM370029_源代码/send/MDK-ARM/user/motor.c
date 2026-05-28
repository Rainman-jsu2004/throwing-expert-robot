#include "motor.h"

//static uint8_t task=0;
//static uint8_t tim_1=0;
//static uint8_t tim_2=0;
//static uint8_t tim_3=0;
//static uint8_t tim_4=0;

extern TIM_HandleTypeDef htim3;
extern TIM_HandleTypeDef htim6;
extern uint8_t model;
extern uint8_t time;
/*-----------------------------  TB6612,????????(PWM???)?  -------------------------------------*/
void MotorInit(void)
{
	 HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1); 
	 HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2); 
	 HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3); 
	 HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_4); 
}

void MotorPwmSet1(int p)                                     //????
{
  if (p >= 0)                                                         //?????????
  {
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_15, GPIO_PIN_SET);
  }
  else                                                                //?????????
  {
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14, GPIO_PIN_SET);              //BIN1
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_15, GPIO_PIN_RESET);            //BIN2
  }
  __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, abs(p));
}


void MotorPwmSet2(int p)                                     //????
{
  if (p >= 0)                                                         //?????????
  {
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);               //AIN1
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);             //AIN2
  }
  else                                                                //?????????
  {
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);
  }
  __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, abs(p));
}


void MotorPwmSet3(int p)                                      //????
{
  if (p >= 0)                                                          //?????????
  {
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_4, GPIO_PIN_SET);                //BIN1
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_5, GPIO_PIN_RESET);              //BIN2
  }
  else                                                                 //?????????
  {
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_4, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_5, GPIO_PIN_SET);
  }
  __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, abs(p));                 //????3???4??
}

void MotorPwmSet4(int p)                                       //????
{
  if (p >= 0)                                                           //?????????
  {
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_6, GPIO_PIN_SET);                 //AIN1
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_7, GPIO_PIN_RESET);               //AIN2
  }
  else                                                                  //?????????
  {
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_6, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_7, GPIO_PIN_SET);
  }
  __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, abs(p));
}
void MotorSet(int p)
{
	MotorPwmSet1(p);
	MotorPwmSet2(p);
	MotorPwmSet3(p);
	MotorPwmSet4(p);
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	 
     if(htim==(&htim6))
     {
		if(model==1)
		{
			time=1;
			static uint8_t task=0;
			static uint8_t tim_1=0;
			tim_1++;
			if(tim_1>150)//150(170)
			{
				static uint8_t tim_2=0;
				tim_2++;
				if(tim_2<19)//20
				{
					MotorSet(1000);
				}
				else 
				{
					if(task==0)MotorSet(0);
					static uint8_t tim_3=0;
					tim_3++;
					if(tim_3>100) 
					{
						task=1;
						MotorSet(-400);
						static uint8_t tim_4=0;
						tim_4++;
						if(tim_4>30)
						{
							tim_1=0;
							tim_2=0;
							tim_3=0;
							tim_4=0;
							task=0;
							model=0;
							time=0;
						}
					}
					
				}
			}
		}
		else
		{
			MotorSet(1);
		}
	 }
}
