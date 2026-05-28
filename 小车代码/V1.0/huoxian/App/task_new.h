#ifndef __TASK_NEW_H__
#define __TASK_NEW_H__

#include "main.h"

uint8_t game_task(void);

uint8_t grab(void);

uint8_t grab_pre_ready(void);

uint8_t first_go_to_grab_area(void);


uint8_t l_f_then_stop(int16_t vel, uint8_t cross_type);

uint8_t turn_angle_then_stop(int16_t direct);
uint8_t line_follow_then_stop(int16_t l_f_speed, uint8_t cross_type);

uint8_t l_f_then_turn(int16_t vel, uint8_t cross_type, int16_t direct);




uint8_t go_to_grab_A(void);

uint8_t jinji(void);


//uint8_t openloop_move(int16_t vel, uint32_t delay_time);

//uint16_t line_follow_then_turn_angle(int16_t l_f_speed, uint8_t cross_type, int16_t angle);

//uint8_t jinji_jiuyuan(void);

/************************************** 基础移动函数 ****************************************/
static uint8_t move_set_time(int16_t vel, int16_t d_time);

static uint8_t l_f_then_stop(int16_t vel, uint8_t cross_type);

static uint8_t turn_angle_then_stop(int16_t direct);

static uint8_t vel_control_then_stop(int16_t vel, uint16_t set_time);

static uint8_t l_f_then_turn(int16_t vel, uint8_t cross_type, int16_t direct);
/********************************************************************************************/


/****************************************openmv 寻找物块*************************************/
uint8_t openmv_search(void);
/********************************************************************************************/

/**************************************** 夹爪相关函数 **************************************/
uint8_t pre_grab(void);

uint8_t grab(void);

uint8_t release(void);
/********************************************************************************************/

/***********************************game 需要的子任务模块函数********************************/
uint8_t go_to_grab_A(void);

uint8_t go_to_grab_B(void);

uint8_t go_to_grab_C(void);

uint8_t deliver_to_PT(void);

uint8_t pick_back(void);

uint8_t go_to_put_B(void);

uint8_t go_to_put_G(void);

uint8_t go_to_put_R(void);

uint8_t return_to_home(void);

/********************************************************************************************/

#endif
