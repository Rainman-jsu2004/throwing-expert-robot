/*
 *  Nanjing JIYU Technology Co.,Ltd All rights reserved.
 *  Copyright (C) 2024
 *  ==============================================================
 *
 *  motor.c
 *    电机控制
 *  @author ZW
 *  --------------------------------------------------------------
 *
 */
#include "motor.h"

void motor_init(void)
{
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2);
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_3);
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_4);
}

/*********************************控制电机转动到合适位置****************************/
static void motor_speed_set1(int speed) // 左前电机
{
    int motor_pwm = 0;
    motor_pwm     = speed;
    if (motor_pwm >= 0) // 控制电机顺时针旋转
    {
        HAL_GPIO_WritePin(GPIOF, GPIO_PIN_5, GPIO_PIN_SET);   // staby通过改变{PF0 PF2引脚电平来改变电机方向
        HAL_GPIO_WritePin(GPIOC, GPIO_PIN_0, GPIO_PIN_RESET); // BIN1
        HAL_GPIO_WritePin(GPIOC, GPIO_PIN_2, GPIO_PIN_SET);   // BIN2
    } else                                                    // 控制电机逆时针旋转
    {
        HAL_GPIO_WritePin(GPIOF, GPIO_PIN_5, GPIO_PIN_SET);
        HAL_GPIO_WritePin(GPIOC, GPIO_PIN_0, GPIO_PIN_SET);
        HAL_GPIO_WritePin(GPIOC, GPIO_PIN_2, GPIO_PIN_RESET);
    }
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_3, abs(motor_pwm)); // 注意电机4 是通道3控制
}

static void motor_speed_set2(int speed) // 左后电机
{
    int motor_pwm = 0;
    motor_pwm     = speed;
    if (motor_pwm >= 0) // 控制电机顺时针旋转
    {
        HAL_GPIO_WritePin(GPIOF, GPIO_PIN_4, GPIO_PIN_SET);   // staby通过改变{PF0 PF2引脚电平来改变电机方向
        HAL_GPIO_WritePin(GPIOF, GPIO_PIN_2, GPIO_PIN_SET);   // AIN1
        HAL_GPIO_WritePin(GPIOF, GPIO_PIN_0, GPIO_PIN_RESET); // AIN2
    } else                                                    // 控制电机逆时针旋转
    {
        HAL_GPIO_WritePin(GPIOF, GPIO_PIN_4, GPIO_PIN_SET);
        HAL_GPIO_WritePin(GPIOF, GPIO_PIN_2, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOF, GPIO_PIN_0, GPIO_PIN_SET);
    }
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, abs(motor_pwm));
}

static void motor_speed_set3(int speed) // 右后电机
{
    int motor_pwm = 0;
    motor_pwm     = speed;
    if (motor_pwm >= 0) // 控制电机顺时针旋转
    {
        HAL_GPIO_WritePin(GPIOF, GPIO_PIN_4, GPIO_PIN_SET);   // staby通过改变{PF1 PF3引脚电平来改变电机方向
        HAL_GPIO_WritePin(GPIOC, GPIO_PIN_3, GPIO_PIN_SET);   // BIN1
        HAL_GPIO_WritePin(GPIOC, GPIO_PIN_1, GPIO_PIN_RESET); // BIN2
    } else                                                    // 控制电机逆时针旋转
    {
        HAL_GPIO_WritePin(GPIOF, GPIO_PIN_4, GPIO_PIN_SET);
        HAL_GPIO_WritePin(GPIOC, GPIO_PIN_3, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOC, GPIO_PIN_1, GPIO_PIN_SET);
    }
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_4, abs(motor_pwm)); // 注意电机3是通道4控制
}

static void motor_speed_set4(int speed) // 右前电机
{
    int motor_pwm = 0;
    motor_pwm     = speed;
    if (motor_pwm >= 0) // 控制电机顺时针旋转
    {
        HAL_GPIO_WritePin(GPIOF, GPIO_PIN_5, GPIO_PIN_SET);   // staby通过改变{PF1 PF3引脚电平来改变电机方向
        HAL_GPIO_WritePin(GPIOF, GPIO_PIN_3, GPIO_PIN_SET);   // AIN1
        HAL_GPIO_WritePin(GPIOF, GPIO_PIN_1, GPIO_PIN_RESET); // AIN2
    } else                                                    // 控制电机逆时针旋转
    {
        HAL_GPIO_WritePin(GPIOF, GPIO_PIN_5, GPIO_PIN_SET);
        HAL_GPIO_WritePin(GPIOF, GPIO_PIN_3, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOF, GPIO_PIN_1, GPIO_PIN_SET);
    }
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, abs(motor_pwm));
}

// 限幅
static int motor_limit(int l)
{
    if (l > 1000)
        return 1000;
    else if (l < -1000)
        return -1000;
    else
        return l;
}

void motor_move(int16_t x, int16_t r)
{

#ifdef TWO_WHEEL
    motor_speed_set1(-motor_limit(x - r));
    motor_speed_set3(-motor_limit(x - r));

    motor_speed_set2(motor_limit(x + r));
    motor_speed_set4(motor_limit(x + r));
#endif
}
