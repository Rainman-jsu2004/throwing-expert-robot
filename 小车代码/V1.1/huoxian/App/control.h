/*
 *  Nanjing JIYU Technology Co.,Ltd All rights reserved.
 *  Copyright (C) 2024
 *  ==============================================================
 *
 *  control.h
 *    受控运行功能的外部接口
 *
 *  --------------------------------------------------------------
 *
 */

#ifndef _CONTROL_H
#define _CONTROL_H

#include "main.h"

enum ture_or_false {
    FALSE,
    TRUE,
};

typedef enum {
    STOP           = 0,
    TURN_ANGLE     = 1,
    VEL_CONTROL    = 2,
    LINE_FOLLOW    = 3,
    OPEN_LOOP_MOVE = 4,
    SERVO_CONTROL  = 5
} move_mode_t;

typedef struct
{
    int16_t x;
    int16_t y;
    int16_t r;
} vel_t;

typedef struct
{
    uint8_t grab_flag;
    uint8_t release_flag;
    uint8_t up_flag;
    uint8_t down_flag;
} servo_control_t;

typedef struct
{
    move_mode_t move_mode; // 运动模式
    int16_t l_f_speed;     // 巡线速度
    uint8_t stop_flag;     // 停止标志
    uint8_t turn_flag;
    int16_t turn_angle;
    uint8_t cross_type; // 路口类型
    uint32_t delay_tim;
    servo_control_t servo;
    vel_t vel; // 速度模式速度

} control_t;

void chassis_init(void);

extern control_t control;

// void get_gray(void);

#endif
