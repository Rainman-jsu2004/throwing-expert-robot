/*
 *  Nanjing JIYU Technology Co.,Ltd All rights reserved.
 *  Copyright (C) 2024
 *  ==============================================================
 *
 *  control.c
 *    控制逻辑
 *  @author ZW
 *  --------------------------------------------------------------
 *
 */
#include "control.h"

uint32_t time            = 0; // 中断计数变量
uint32_t delay_1ms_count = 0;
control_t control; // 控制结构体
uint8_t mode;      // 模式

int16_t gray[9];

extern int16_t gray[9];

extern float sum;

float l_err = 0;

float last_proportional;
long integral;
int16_t pid_output;


								   
#define GRAY_0_THRESHOLD 40
#define GRAY_1_THRESHOLD 63
#define GRAY_2_THRESHOLD 120
#define GRAY_3_THRESHOLD 80
#define GRAY_4_THRESHOLD 80
#define GRAY_5_THRESHOLD 70
#define GRAY_6_THRESHOLD 55			   
								   							   

/*底盘初始化*/
void chassis_init()
{
    HAL_TIM_Base_Start_IT(&htim7); // 使能定时器7和定时器7更新中断：TIM_IT_UPDATE
}
float line_follow_pid_calc(float error)
{
    float power_difference;
    float position = error; 

    // ???
    float proportional = MID_VALUE - ((int16_t)position);

    // ???
    float derivative;
    derivative = proportional - last_proportional;
    // ?????????????,??:
    static float smoothed_derivative = 0;
    float alpha = 0.5; // ????,?????????
    smoothed_derivative = alpha * derivative + (1 - alpha) * smoothed_derivative;

    // ???
    static float integral = 0;
    integral += proportional;
    // ??????????,??????
    const float integral_limit = 150.0; // ????,?????????
    if (integral > integral_limit) integral = integral_limit;
    if (integral < -integral_limit) integral = -integral_limit;

    last_proportional = proportional;

    power_difference = proportional * P + integral * I + smoothed_derivative * D;
    return power_difference;
}

int16_t gray_raw[8], gray_analog[7];
// 获取灰度值
static void get_gray(void)
{
	
	// 获取灰度数据
    PCF8591T_DATE_NUM(gray_raw);
	
	for (int i = 0; i < 6; i++) {
		gray_analog[i] = gray_raw[i];  // 处理gray[0]到gray[5]对应gray_raw[0]对应gray_raw[5]
	}
	gray_analog[6] = gray_raw[7];  // 单独处理跳过gray_raw[6]的情况
	
#ifdef PRINTF_GRAY_ANALOG
	printf("gray_analog:%d %d %d %d %d %d %d\r\n", gray_analog[0], gray_analog[1], gray_analog[2], gray_analog[3], gray_analog[4], gray_analog[5], gray_analog[6]);
#endif
	
	// 二值化
	if (gray_analog[0] < GRAY_0_THRESHOLD) gray[0] = 0; else gray[0] = 1;
	if (gray_analog[1] < GRAY_1_THRESHOLD) gray[1] = 0; else gray[1] = 1;
	if (gray_analog[2] < GRAY_2_THRESHOLD) gray[2] = 0; else gray[2] = 1;
	if (gray_analog[3] < GRAY_3_THRESHOLD) gray[3] = 0; else gray[3] = 1;
	if (gray_analog[4] < GRAY_4_THRESHOLD) gray[4] = 0; else gray[4] = 1;
	if (gray_analog[5] < GRAY_5_THRESHOLD) gray[5] = 0; else gray[5] = 1;
	if (gray_analog[6] < GRAY_6_THRESHOLD) gray[6] = 0; else gray[6] = 1;

#ifdef PRINTF_GRAY
	printf("gray:%d %d %d %d %d %d %d\r\n", gray[0], gray[1], gray[2], gray[3], gray[4], gray[5], gray[6]);
#endif
}

static float gray_err_caculate(void)
{
	float err;
	uint8_t su = gray[0] + gray[1] + gray[2] +gray[3] + gray[4] + gray[5] + gray[6];
	uint8_t sul = gray[0] + gray[1] + gray[2];
	uint8_t sur = gray[4] + gray[5] + gray[6];
	
	if (6== su)
	{
		if (0 == gray[3]) err = 0; 
		else if (0 == gray[4]) err = 4;
		else if (0 == gray[2]) err = -4;
		else if (0 == gray[5]) err = 7;
		else if (0 == gray[1]) err = -7;
		else if (0 == gray[6]) err = 9;
		else if (0 == gray[0]) err = -9;
	}
	else if (5 == su)
	{
		if (0 == gray[3] && 0 == gray[4]) err = 1;
		else if (0 == gray[3] && 0 == gray[2]) err = -1;
		
		else if (0 == gray[4] && 0 == gray[5]) err = 4;
		else if (0 == gray[1] && 0 == gray[2]) err = -4;
		else if (0 == gray[0] && 0 == gray[1]) err = -7;
		else if (0 == gray[5] && 0 == gray[6]) err = 7;
		
	}
	else if (4==su)
	{
		if(gray[2]==0&&gray[3]==0&&gray[4]==0) err=0;
		else if (gray[3]==0&&gray[4]==0&&gray[5]==0) err=2;
		else if ( gray[1]==0&&gray[2]==0&&gray[3]==0) err=-2;
	}
	else if (7==su)
	{
	}
	else 
	{
		err = 0;
	}
	return err;
}
#define PRINTF_GRAY_DATA
// 走线
static void line_follow(crossing_type cross_type)
{

#ifdef PRINTF_GRAY_DATA
    printf("%d, %d, %d, %d, %d, %d, %d\r\n", gray[0], gray[1], gray[2], gray[3], gray[4], gray[5], gray[6]);
#endif

	l_err = gray_err_caculate();

    if (cross_detect(gray, cross_type) == TRUE) {
        motor_move(0, 0);
        control.move_mode = STOP;
    } else {
        // 计算PID控制量
        pid_output = (int)line_follow_pid_calc(l_err);
		
		if (pid_output > 600) pid_output = 600;
		if (pid_output < -600) pid_output = -600;
		
        motor_move(control.l_f_speed, -pid_output); // 给电机输出信号
    }
}

// 转角度
static void turn_angle(int16_t angle)
{

    static uint16_t delay_time = 0;

    if ((gray[3]==0) && delay_time > 75) {
        delay_time        = 0;
        control.turn_flag = 0;
        control.move_mode = STOP;
        motor_move(0, 0);
    } else {
        if (angle < 0) {
            motor_move(0, 400);
        } else if (angle > 0) {
            motor_move(0, -400);
        }
    }
    delay_time++;
}
 
static void vel_control(int16_t x, int16_t r, int16_t y)
{
    motor_move(x, r);
}


static void stop(void)
{
    control.vel.x      = 0;
    control.vel.y      = 0;
    control.vel.r      = 0;
    control.l_f_speed  = 0;
    control.cross_type = cross_none;
    control.turn_angle = 0;
    control.delay_tim  = 0;
    motor_move(0, 0);
}

// 定时器中断回调函数   根据模式，运动控制
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    static uint8_t ret = 0;

    if (htim == (&htim7)) {
		
		/******************** 状态切换 ********************/
        get_gray();
		if (ret) {
			control.move_mode = STOP;

		} else {
			ret = game_task();
		}
		/*************************************************/

		
		/************************ 模式切换 *************************/
        mode = control.move_mode;
        switch (mode) {
            case STOP: // 停车
            {
                stop();
                break;
            }
            case TURN_ANGLE: // 转相对角度
            {
                turn_angle(control.turn_angle);
                break;
            }
            case LINE_FOLLOW: // 巡线
            {
                line_follow(control.cross_type);
                break;
            }
            case VEL_CONTROL: { // 速度控制
                vel_control(control.vel.x, control.vel.r, control.vel.y);
                break;
            }
        }
		/************************************************************/
 
		/************************** 指示系统正常运行 *************************/ 
        // 呼吸灯
        if (time % 100 == 0) {
            LED0_TOGGLE;
            LED1_TOGGLE;
            time = 0;
        }
		/*********************************************************************/
        time++;
        delay_1ms_count++;
    }
}
