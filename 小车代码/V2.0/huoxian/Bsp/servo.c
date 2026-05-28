/*
 *  Nanjing JIYU Technology Co.,Ltd All rights reserved.
 *  Copyright (C) 2024
 *  ==============================================================
 *
 *  servo.c
 *    舵机控制
 *  @author ZW
 *  --------------------------------------------------------------
 *
 */
#include "servo.h"

// 微动开关对应引脚
#define SpacingUp_GPIO_Port GPIOA
#define SpacingUp_Pin       GPIO_PIN_5

// 舵机初始化
void servo_init(void)
{
    HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_1);
    HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_2);
    HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_3);
    HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_4);

    __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1,1500);
    __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_2, 1050);   //1
    __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_3,1500);
    __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_4, 1500);
}

void servo_grab(void) // 1280
{
    TIM4->CCR2 = 2500; // 设置舵机2的PWM占空比为1700
}

void servo_release(void)
{
    TIM4->CCR2 = 1200; // 设置舵机2的PWM占空比为1000
}

uint8_t space = 0;

unsigned char servo_up_to_top(void)
{
    space = HAL_GPIO_ReadPin(SpacingUp_GPIO_Port, SpacingUp_Pin);
    if (space) {           // 如果上方没障碍物
        TIM4->CCR1 = 2000; // 设置舵机1的PWM占空比为1900，表示上升
        return 0;
    } else {
        TIM4->CCR1 = 1500; // 设置舵机1的PWM占空比为1500，表示停止上升
        return 1;
    }
}

void servo_up(void)
{
    TIM4->CCR1 = 1900; // 设置舵机1的PWM占空比为1900，表示上升
}

void servo_stop(void)
{
    TIM4->CCR1 = 1500;
}

void servo_down(void)
{
    TIM4->CCR1 = 900
	
	; // 设置舵机1的PWM占空比为1200，表示下降
}
