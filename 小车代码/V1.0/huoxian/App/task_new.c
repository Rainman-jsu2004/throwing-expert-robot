/*
 *  Nanjing JIYU Technology Co.,Ltd All rights reserved.
 *  Copyright (C) 2024
 *  ==============================================================
 *
 *  task.c
 *    任务逻辑
 *  @author ZW
 *  --------------------------------------------------------------
 *
 */
#include "task_new.h"

uint16_t tim = 0;

extern int16_t gray[9];

uint8_t choose_path = 0;
/****************************************************************************************/
static uint8_t move_set_time(int16_t vel, int16_t d_time)
{
	static uint8_t state = 0;
	switch(state)
	{
		case 0: {
            control.move_mode = VEL_CONTROL;
            control.vel.x     = vel;
            state++;
            control.delay_tim = d_time;
            break;
        }
        case 1: {
            control.delay_tim--;
            if (control.delay_tim < 10) {
                control.move_mode = STOP;
                state++;
                control.delay_tim = 0;
            }
            break;
		}   
		case 2: {
            state = 0;
            return 1;
            break;
        }
    }
    return 0;
}


// 巡线，然后停止
static uint8_t l_f_then_stop(int16_t vel, uint8_t cross_type)
{
    static uint8_t state = 0;

    switch (state) {
        case 0: {
            control.move_mode  = LINE_FOLLOW;
            control.l_f_speed  = vel;
            control.cross_type = cross_type;
            state++;
            break;
        }
		case 1: {
			
		}
        case 2: {
            if (control.move_mode == STOP) {
                state++;
            }
            break;
        }
        case 3: {
            state = 0;
            return 1;
            break;
        }
    }
    return 0;
}

// 原地转，然后停止
static uint8_t turn_angle_then_stop(int16_t direct)
{
    static uint8_t state = 0;
    switch (state) {
        case 0: {
            control.move_mode  = TURN_ANGLE;
            control.turn_angle = direct;
            state++;
            break;
        }
        case 1: {
            if (control.move_mode == STOP) {
                state++;
            }
            break;
        }
        case 2: {
            state = 0;
            return 1;
            break;
        }
    }
    return 0;
}


// 速度控制，到线停车
static uint8_t vel_control_then_stop(int16_t vel, uint16_t set_time)
{
    uint8_t ret = 0;
    static uint16_t delay_time                = 0;
    static uint8_t vel_control_then_stop_flag = 0;

    switch (vel_control_then_stop_flag) {
        case 0: {
            control.move_mode = VEL_CONTROL;
            control.vel.x     = vel;
            vel_control_then_stop_flag++;
            break;
        }
        case 1: {
            delay_time++;
            if (((gray[0] == 0 )||(gray[1] == 0) )&& delay_time > set_time) {
                delay_time = 0;
                vel_control_then_stop_flag++;
            }
			break;
        }
        case 2: {
            delay_time++;
            if (delay_time > 20) {
                control.move_mode = STOP;
                vel_control_then_stop_flag++;
                delay_time = 0;
            }
            break;
        }
        default:
            vel_control_then_stop_flag = 0;
            return 1;
    }
    return 0;
}

static uint8_t l_f_then_turn(int16_t vel, uint8_t cross_type, int16_t direct)
{
    static uint8_t l_f_then_stop_ret   = 0;
    static uint8_t l_f_then_turn_state = 0;
    switch (l_f_then_turn_state) {
        case 0: {
            l_f_then_stop_ret = l_f_then_stop(vel, cross_type);
            if (l_f_then_stop_ret) {
                l_f_then_turn_state++;
                l_f_then_stop_ret = 0;
            }
            break;
        }
        case 1: {
            control.move_mode = VEL_CONTROL;
            control.vel.x     = 520;
            l_f_then_turn_state++;
            control.delay_tim =42;
            break;
        }
        case 2: {
            control.delay_tim--;
            if (control.delay_tim < 10
							) {
                control.move_mode = STOP;
                l_f_then_turn_state++;
                control.delay_tim = 0;
            }
            break;
        }
        case 3: {
            l_f_then_stop_ret = turn_angle_then_stop(direct);
            if (l_f_then_stop_ret) {
                l_f_then_turn_state++;
                l_f_then_stop_ret = 0;
            }
            break;
        }
        case 4: {
            l_f_then_turn_state = 0;
            return 1;
            break;
        }
    }
    return 0;
}

/****************************************************************************************/

/****************************************************************************************/

int16_t angle      = 0;
int16_t set_angle  = 0;
uint8_t ball_color = 0;
int16_t yaw_angle  = 0;

uint8_t openmv_search(void)
{
    uint8_t ret                       = 0;
    static uint16_t delay_time        = 0;
    static uint8_t openmv_search_flag = 0;

    switch (openmv_search_flag) {
        case 0: {
            servo_up_to_top();
            openmv_search_flag++;
            break;
        }
        case 1: {
            set_angle = openmv.x;

            if ((openmv.h>500)&&(openmv.y >-1)&&((openmv.x <20 && openmv.x > -10)) ){
                ball_color        = openmv.m;
                control.move_mode = STOP;
                openmv_search_flag++;
                delay_time = 0;
            } else {
                control.move_mode = VEL_CONTROL;
                control.vel.x     =450;
                control.vel.r     = (set_angle) * 1.4;
							
            }
            delay_time++;
            break;
        }
        case 2: {

            delay_time = 0;
            openmv_search_flag++;
            break;
        }
        case 3: {
            delay_time++;
            servo_release();
            if (delay_time > 300) {
                servo_down();
                openmv_search_flag++;
                delay_time = 0;
            }
            break;
        }
        case 4: {
            delay_time++;
            if (delay_time > 280) {
                servo_stop();
                openmv_search_flag++;
                delay_time = 0;
            }
            break;
        }
        case 5: {
            control.move_mode = VEL_CONTROL;
            control.vel.x     = 550;
            openmv_search_flag++;
            control.delay_tim = 390;
            break;
        }
        case 6: {
            control.delay_tim--;
            if (control.delay_tim < 10) {
                control.move_mode = STOP;
                openmv_search_flag++;
                control.delay_tim = 0;
            }
            break;
        }
        case 7: {
            servo_grab();
            delay_time++;
            if (delay_time > 10) {
                openmv_search_flag++;
                delay_time = 0;
            }
            break;
        }
        case 8: {
            ret = servo_up_to_top();
            if (ret) openmv_search_flag++;
            break;
					
        }
		case 9:
		{
			control.move_mode = TURN_ANGLE;
			control.turn_angle =90 ;
			
			delay_time = 0;
			openmv_search_flag++;
			break;
		}
		case 10:
		{
			delay_time++;
			if (delay_time > 2)
			{
				delay_time = 0;
				control.move_mode = STOP;
				openmv_search_flag++;
			}
			break;
		}

		case 11:
		{
			control.move_mode = VEL_CONTROL;
			control.vel.x = 630;
			openmv_search_flag++;
			delay_time = 0;
			break;
		}
		case 12:
		{
			delay_time++;
			if (delay_time > 400)
			{
				control.move_mode = STOP;
				delay_time = 0;
				openmv_search_flag++;
			}
			break;
		}
		case 13 :
			{
            ret = vel_control_then_stop(600,5);
            if (ret) openmv_search_flag++;
            break;
        }
        case 14: {
            ret = vel_control_then_stop(600,5);
            if (ret) openmv_search_flag++;
            break;
        }
        default:
            openmv_search_flag = 0;
            return 1;
    }
    return 0;
}

/****************************************************************************************/

/****************************************************************************************/
uint8_t grab(void)
{
    uint8_t ret                = 0;
    static uint16_t delay_time = 0;
    static uint8_t grab_flag   = 0;
    switch (grab_flag) {
        case 0: {
            servo_grab();
            delay_time++;
            if (delay_time > 50) //
            {
                delay_time = 0;
                grab_flag++;
            }
            break;
        }
        default: {
            grab_flag  = 0;
            delay_time = 0;
            return 1;
        }
    }
    return 0;
}

uint8_t release(void)
{
    uint8_t ret                = 0;
    static uint16_t delay_time = 0;
    static uint8_t grab_flag   = 0;
    switch (grab_flag) {
        case 0: {
            servo_release();
            delay_time++;
            if (delay_time > 50) //
            {
                delay_time = 0;
                grab_flag++;
            }
            break;
        }
        default: {
            grab_flag  = 0;
            delay_time = 0;
            return 1;
        }
    }
    return 0;
}

uint8_t pre_grab(void)
{
    uint8_t ret                = 0;
    static uint16_t delay_time = 0;
    static uint8_t grab_flag   = 0;
    switch (grab_flag) {
        case 0: {
            ret = servo_up_to_top();
            if (ret) grab_flag++;
            break;
        }
        case 1: {
            servo_down();
            delay_time = 0;
            grab_flag++;
            break;
        }
        case 2: {
            delay_time++;
            servo_release();
            if (delay_time > 90) //
            {
                servo_stop();
                grab_flag++;
                delay_time = 0;
            }
            break;
        }
        default: {
            grab_flag  = 0;
            delay_time = 0;
            return 1;
        }
    }
    return 0;
}

/****************************************************************************************/

//************************************************* 子任务函数 ********************************************* */
// 去A抓取点
uint8_t go_to_grab_A(void)
{
    static uint8_t go_to_grab_A_ret   = 0;
    static uint8_t go_to_grab_A_state = 0;
    switch (go_to_grab_A_state) {
        case 0: {
            go_to_grab_A_ret = pre_grab();
            if (go_to_grab_A_ret) {
                go_to_grab_A_state++;
                go_to_grab_A_ret = 0;
            }
            break;
        }
        case 1: {
            control.move_mode = VEL_CONTROL;
            control.vel.x     = 700;
            go_to_grab_A_state++;
            control.delay_tim = 130;
            break;
        }
        case 2: {
            control.delay_tim--;
            if (control.delay_tim < 10) {
                control.move_mode = STOP;
                go_to_grab_A_state++;
                control.delay_tim = 0;
            }
            break;
        }
        case 3: {
            go_to_grab_A_ret = l_f_then_turn(1000, cross_right, -90);
            if (go_to_grab_A_ret) {
                go_to_grab_A_state++;
                go_to_grab_A_ret = 0;
            }
            break;
        }
        case 4: {
            go_to_grab_A_ret = l_f_then_stop(800, cross_left);
					
            if (go_to_grab_A_ret) {
                go_to_grab_A_state++;
                go_to_grab_A_ret = 0;
            }
            break;
        }
        default: {
            go_to_grab_A_state = 0;
            return 1;
            break;
        }
    }
    return 0;
}

// 去B抓取点
uint8_t go_to_grab_B(void)
{
    static uint8_t go_to_grab_B_ret   = 0;
    static uint8_t go_to_grab_B_state = 0;
    switch (go_to_grab_B_state) {
        case 0: {
            go_to_grab_B_ret = pre_grab();
            if (go_to_grab_B_ret) {
                go_to_grab_B_state++;
                go_to_grab_B_ret = 0;
            }
            break;
        }
        case 1: {
            control.move_mode = VEL_CONTROL;
            control.vel.x     = -500;
            go_to_grab_B_state++;
            control.delay_tim =65;
            break;
        }
        case 2: {
            control.delay_tim--;
            if (control.delay_tim < 10) {
                control.move_mode = STOP;
                go_to_grab_B_state++;
                control.delay_tim = 0;
            }
            break;
        }
        case 3: {
            go_to_grab_B_ret = turn_angle_then_stop(-90);
            if (go_to_grab_B_ret) {
                go_to_grab_B_state++;
                go_to_grab_B_ret = 0;
            }
            break;
        }
        case 4: {
            go_to_grab_B_ret = l_f_then_stop(1000, cross_right);
            if (go_to_grab_B_ret) {
                go_to_grab_B_state++;
                go_to_grab_B_ret = 0;
            }
            break;
        }
        case 5: {
            go_to_grab_B_ret = l_f_then_stop(1000, cross_left);
            if (go_to_grab_B_ret) {
                go_to_grab_B_state++;
                go_to_grab_B_ret = 0;
            }
            break;
        }
        case 6: {
            control.move_mode = VEL_CONTROL;
            control.vel.x     = 700; // 200
            go_to_grab_B_state++;
            control.delay_tim = 20; // 300
            break;
        }
        case 7: {
            control.delay_tim--;
            if (control.delay_tim < 10) {
                control.move_mode = STOP;
                go_to_grab_B_state++;
                control.delay_tim = 0;
            }
            break;
        }
        case 8: {
            go_to_grab_B_ret = l_f_then_turn(1000, cross_left, 90);
            if (go_to_grab_B_ret) {
                go_to_grab_B_state++;
                go_to_grab_B_ret = 0;
            }
            break;
        }
        case 9: {
            go_to_grab_B_ret = l_f_then_stop(700, cross_right);
            if (go_to_grab_B_ret) {
                go_to_grab_B_state++;
                go_to_grab_B_ret = 0;
            }
            break;
        }
        default: {
            go_to_grab_B_state = 0;
            return 1;
            break;
        }
    }
    return 0;
}

// 去C抓取点
uint8_t go_to_grab_C(void)
{
    static uint8_t go_to_grab_B_ret   = 0;
    static uint8_t go_to_grab_B_state = 0;
    switch (go_to_grab_B_state) {
        case 0: {
            go_to_grab_B_ret = pre_grab();
            if (go_to_grab_B_ret) {
                go_to_grab_B_state++;
                go_to_grab_B_ret = 0;
            }
            break;
        }
        case 1: {
            control.move_mode = VEL_CONTROL;
            control.vel.x     = -500;
            go_to_grab_B_state++;
            control.delay_tim = 65;
            break;
        }
        case 2: {
            control.delay_tim--;
            if (control.delay_tim < 10) {
                control.move_mode = STOP;
                go_to_grab_B_state++;
                control.delay_tim = 0;
            }
            break;
        }
        case 3: {
            go_to_grab_B_ret = turn_angle_then_stop(-90);
            if (go_to_grab_B_ret) {
                go_to_grab_B_state++;
                go_to_grab_B_ret = 0;
            }
            break;
        }
        case 4: {
            go_to_grab_B_ret = l_f_then_stop(1000, cross_right);
            if (go_to_grab_B_ret) {
                go_to_grab_B_state++;
                go_to_grab_B_ret = 0;
            }
            break;
        }
        case 5: {
            go_to_grab_B_ret = l_f_then_turn(1000, cross_left, 90);
            if (go_to_grab_B_ret) {
                go_to_grab_B_state++;
                go_to_grab_B_ret = 0;
            }
            break;
        }
        case 6: {
            go_to_grab_B_ret = l_f_then_stop(1000, cross_right);
            if (go_to_grab_B_ret) {
                go_to_grab_B_state++;
                go_to_grab_B_ret = 0;
            }
            break;
        }
        default: {
            go_to_grab_B_state = 0;
            return 1;
            break;
        }
    }
    return 0;
}

// 去情报中心
uint8_t go_to_QBZX(void)
{
	
	uint32_t time = 0;
    static uint8_t go_to_QBZX_ret   = 0;
    static uint8_t go_to_QBZX_state = 0;
	

    switch (go_to_QBZX_state) { 
		case 0: {//开倒车
            control.move_mode = VEL_CONTROL;
            control.vel.x     = -500;
            go_to_QBZX_state++;
            control.delay_tim = 80;
            break;
        }
        case 1: {//倒车到主路线
            control.delay_tim--;
            if (control.delay_tim < 10) {
                control.move_mode = STOP;
                go_to_QBZX_state++;
                control.delay_tim = 0;
            }
            break;
        }
    
        case 2: {//左旋90度
            go_to_QBZX_ret = turn_angle_then_stop(90);
			servo_up_to_top();
            if (go_to_QBZX_ret) {
                go_to_QBZX_state++;
                go_to_QBZX_ret = 0;
            }
            break;
        }
        case 3: {//巡线直到遇见右侧有路口，然后右旋90度
            go_to_QBZX_ret = l_f_then_turn(1000, cross_left, -90);//右旋90度
            if (go_to_QBZX_ret) {
				if (choose_path != 1 && choose_path != 2)
				{
					go_to_QBZX_state++;
					go_to_QBZX_ret = 0;
				}
				else
				{
					go_to_QBZX_state += 4;
				}
            }
            break;
        }
		case 4: {//巡线直到遇到情报中心的边框
            go_to_QBZX_ret = l_f_then_stop(400, cross_left);
            if (go_to_QBZX_ret) {
                go_to_QBZX_state++;
                go_to_QBZX_ret = 0;
            }
            break;
        }
		case 5:
		{
			uint8_t cmd[] = "2\r\n";
			HAL_UART_Transmit(&huart3, cmd, sizeof(cmd), HAL_MAX_DELAY);
			time = HAL_GetTick();
			go_to_QBZX_state++;
			break;
		}
		case 6:
		{
			if (openmv.x == 1)
			{
				choose_path = 1;
				go_to_QBZX_ret = 1;
			}				
			else if (openmv.x == 2)
			{
				choose_path = 2;
				go_to_QBZX_ret = 1;
			}				
			else if (HAL_GetTick() - time > 5000)      // 超时就默认走1号路线
			{
				choose_path = 1;
				go_to_QBZX_ret = 1;
			}
			
			if (go_to_QBZX_ret) {
                go_to_QBZX_state++;
                go_to_QBZX_ret = 0;
				uint8_t cmd[] = "1\r\n";
				HAL_UART_Transmit(&huart3, cmd, sizeof(cmd), HAL_MAX_DELAY);
            }
			break;
		}
        default: {
            go_to_QBZX_state = 0;
            return 1;
            break;
        }
    }
    return 0;
}

uint8_t deliver_to_PT_1(void)
{
    static uint8_t deliver_to_PT_ret   = 0;
    static uint8_t deliver_to_PT_state = 0;
	static uint16_t delay_time  = 0;
	
    switch (deliver_to_PT_state) { 
			 case 0: {//开倒车
            control.move_mode = VEL_CONTROL;
            control.vel.x     = -500;
            deliver_to_PT_state++;
            control.delay_tim = 80;
            break;
        }
        case 1: {//在主路线停下
            control.delay_tim--;
            if (control.delay_tim < 10) {
                control.move_mode = STOP;
                deliver_to_PT_state++;
                control.delay_tim = 0;
            }
            break;
        }
    
        case 2: {//
			
            deliver_to_PT_ret = turn_angle_then_stop(90);
			servo_up_to_top();
            if (deliver_to_PT_ret) {
                deliver_to_PT_state++;
                deliver_to_PT_ret = 0;
            }
            break;
        }
		case 3: {
            deliver_to_PT_ret = turn_angle_then_stop(90);
			servo_up_to_top();
            if (deliver_to_PT_ret) {
                deliver_to_PT_state++;
                deliver_to_PT_ret = 0;
            }
            break;
        }
        case 5: {
            deliver_to_PT_ret = l_f_then_turn(1000, cross_right, 90);
            if (deliver_to_PT_ret) {
                deliver_to_PT_state++;
                deliver_to_PT_ret = 0;
            }
            break;
        }
        case 6: {
            deliver_to_PT_ret = l_f_then_turn(800, cross_left, -90);
            if (deliver_to_PT_ret) {
                deliver_to_PT_state++;
                deliver_to_PT_ret = 0;
            }
            break;
        }
        case 7: {
            deliver_to_PT_ret = l_f_then_turn(1000, cross_left, -90);
            if (deliver_to_PT_ret) {
                deliver_to_PT_state++;
                deliver_to_PT_ret = 0;
            }
            break;
        }
        case 8: {
            deliver_to_PT_ret = l_f_then_turn(1000, cross_right, 90);
            if (deliver_to_PT_ret) {
                deliver_to_PT_state++;
                deliver_to_PT_ret = 0;
            }
            break;
        }
        case 9: {
            deliver_to_PT_ret = l_f_then_turn(1000, cross_right, -90);
            if (deliver_to_PT_ret) {
                deliver_to_PT_state++;
                deliver_to_PT_ret = 0;
            }
            break;
        }
        case 10: {
            deliver_to_PT_ret = l_f_then_turn(1000, cross_left, 90);
            if (deliver_to_PT_ret) {
                deliver_to_PT_state++;
                deliver_to_PT_ret = 0;
            }
            break;
        }
		case 11: {
            deliver_to_PT_ret = l_f_then_turn(1000, cross_left, 90);
            if (deliver_to_PT_ret) {
                deliver_to_PT_state++;
                deliver_to_PT_ret = 0;
            }
            break;
        }
        case 12: {
            deliver_to_PT_ret = l_f_then_stop(1000, cross_left);
            if (deliver_to_PT_ret) {
                deliver_to_PT_state++;
                deliver_to_PT_ret = 0;
            }
            break;
        }
        case 13: {
            release();
			delay_time= 0;
            deliver_to_PT_state++;
            deliver_to_PT_ret = 0;
			break;
        }
		case 14:
		{
			delay_time ++;
			if (delay_time>250)
			{
				delay_time= 0;
				deliver_to_PT_state++;
				deliver_to_PT_ret = 0;
			}
			break;
		}
        case 15: {
            deliver_to_PT_state = 0;
            return 1;
            break;
        }
    }
    return 0;
}
// 去PT投递点
uint8_t deliver_to_PT_2(void)
{
    static uint8_t deliver_to_PT_ret   = 0;
    static uint8_t deliver_to_PT_state = 0;
	static uint16_t delay_time  = 0;
	
    switch (deliver_to_PT_state) { 
			 case 0: {
            control.move_mode = VEL_CONTROL;
            control.vel.x     = -500;
            deliver_to_PT_state++;
            control.delay_tim = 80;
            break;
        }
        case 1: {
            control.delay_tim--;
            if (control.delay_tim < 10) {
                control.move_mode = STOP;
                deliver_to_PT_state++;
                control.delay_tim = 0;
            }
            break;
        }
    
        case 2: {
			
            deliver_to_PT_ret = turn_angle_then_stop(90);
			servo_up_to_top();
            if (deliver_to_PT_ret) {
                deliver_to_PT_state++;
                deliver_to_PT_ret = 0;
            }
            break;
        }
		case 3: {
            deliver_to_PT_ret = turn_angle_then_stop(90);
			servo_up_to_top();
            if (deliver_to_PT_ret) {
                deliver_to_PT_state++;
                deliver_to_PT_ret = 0;
            }
            break;
        }
        case 5: {
            deliver_to_PT_ret = l_f_then_turn(1000, cross_right, -90);
            if (deliver_to_PT_ret) {
                deliver_to_PT_state++;
                deliver_to_PT_ret = 0;
            }
            break;
        }
        case 6: {
            deliver_to_PT_ret = l_f_then_turn(800, cross_left, 90);
            if (deliver_to_PT_ret) {
                deliver_to_PT_state++;
                deliver_to_PT_ret = 0;
            }
            break;
        }
        case 7: {
            deliver_to_PT_ret = l_f_then_turn(1000, cross_left, 90);
            if (deliver_to_PT_ret) {
                deliver_to_PT_state++;
                deliver_to_PT_ret = 0;
            }
            break;
        }
        case 8: {
            deliver_to_PT_ret = l_f_then_turn(1000, cross_right, -90);
            if (deliver_to_PT_ret) {
                deliver_to_PT_state++;
                deliver_to_PT_ret = 0;
            }
            break;
        }
        case 9: {
            deliver_to_PT_ret = l_f_then_turn(1000, cross_right, -90);
            if (deliver_to_PT_ret) {
                deliver_to_PT_state++;
                deliver_to_PT_ret = 0;
            }
            break;
        }
        case 10: {
            deliver_to_PT_ret = l_f_then_turn(1000, cross_left, 90);
            if (deliver_to_PT_ret) {
                deliver_to_PT_state++;
                deliver_to_PT_ret = 0;
            }
            break;
        }
		case 11: {
            deliver_to_PT_ret = l_f_then_turn(1000, cross_left, 90);
            if (deliver_to_PT_ret) {
                deliver_to_PT_state++;
                deliver_to_PT_ret = 0;
            }
            break;
        }
        case 12: {
            deliver_to_PT_ret = l_f_then_stop(1000, cross_left);
            if (deliver_to_PT_ret) {
                deliver_to_PT_state++;
                deliver_to_PT_ret = 0;
            }
            break;
        }
        case 13: {
            release();
			delay_time= 0;
            deliver_to_PT_state++;
            deliver_to_PT_ret = 0;
			break;
        }
		case 14:
		{
			delay_time ++;
			if (delay_time>250)
			{
				delay_time= 0;
				deliver_to_PT_state++;
				deliver_to_PT_ret = 0;
			}
			break;
		}
        case 15: {
            deliver_to_PT_state = 0;
            return 1;
            break;
        }
    }
    return 0;
}
// 去PT投递点
uint8_t deliver_to_PT(void)
{
    static uint8_t deliver_to_PT_ret   = 0;
    static uint8_t deliver_to_PT_state = 0;
	static uint16_t delay_time  = 0;
	
    switch (deliver_to_PT_state) { //开倒车
		case 0: {
            control.move_mode = VEL_CONTROL;
            control.vel.x     = -500;
            deliver_to_PT_state++;
            control.delay_tim = 80;
            break;
        }
        case 1: {
            control.delay_tim--;
            if (control.delay_tim < 10) {
                control.move_mode = STOP;
                deliver_to_PT_state++;
                control.delay_tim = 0;
            }
            break;
        }
        case 2: {
            deliver_to_PT_ret = turn_angle_then_stop(90);
			servo_up_to_top();
            if (deliver_to_PT_ret) {
                deliver_to_PT_state++;
                deliver_to_PT_ret = 0;
            }
            break;
        }
        case 3: {
            deliver_to_PT_ret = l_f_then_turn(700, cross_left, 90);
            if (deliver_to_PT_ret) {
                deliver_to_PT_state++;
                deliver_to_PT_ret = 0;
            }
            break;
        }
        case 4: {
            deliver_to_PT_ret = l_f_then_turn(700, cross_right, -90);
            if (deliver_to_PT_ret) {
                deliver_to_PT_state++;
                deliver_to_PT_ret = 0;
            }
            break;
        }
        case 5: {
            deliver_to_PT_ret = l_f_then_turn(700, cross_left, 90);
            if (deliver_to_PT_ret) {
                deliver_to_PT_state++;
                deliver_to_PT_ret = 0;
            }
            break;
        }
        case 6: {
            deliver_to_PT_ret = l_f_then_turn(700, cross_left, 90);
            if (deliver_to_PT_ret) {
                deliver_to_PT_state++;
                deliver_to_PT_ret = 0;
            }
            break;
        }
        case 7: {
            deliver_to_PT_ret = l_f_then_turn(700, cross_right, -90);
            if (deliver_to_PT_ret) {
                deliver_to_PT_state++;
                deliver_to_PT_ret = 0;
            }
            break;
        }
        case 8: {
            deliver_to_PT_ret = l_f_then_turn(750, cross_right, -90);
            if (deliver_to_PT_ret) {
                deliver_to_PT_state++;
                deliver_to_PT_ret = 0;
            }
            break;
        }
        case 9: {
            deliver_to_PT_ret = l_f_then_turn(750, cross_left, 90);
            if (deliver_to_PT_ret) {
                deliver_to_PT_state++;
                deliver_to_PT_ret = 0;
            }
            break;
        }
		case 10: {
            deliver_to_PT_ret = l_f_then_turn(700, cross_left, 90);
            if (deliver_to_PT_ret) {
                deliver_to_PT_state++;
                deliver_to_PT_ret = 0;
            }
            break;
        }
        case 11: {
            deliver_to_PT_ret = l_f_then_stop(700, cross_left);
            if (deliver_to_PT_ret) {
                deliver_to_PT_state++;
                deliver_to_PT_ret = 0;
            }
            break;
        }
        case 12: {
            release();
			delay_time = 0;
            deliver_to_PT_state++;
            deliver_to_PT_ret = 0;
			break;
        }
		case 13:
		{
			delay_time ++;
			if (delay_time>250)
			{
				delay_time= 0;
				deliver_to_PT_state++;
				deliver_to_PT_ret = 0;
			}
			break;
		}
        case 14: {
            deliver_to_PT_state = 0;
            return 1;
            break;
        }
    }
    return 0;
}

// 抓取后回库
uint8_t pick_back(void)
{
    static uint8_t pick_back_ret   = 0;
    static uint8_t pick_back_state = 0;
    switch (pick_back_state) {
        case 0: {
            control.move_mode = VEL_CONTROL;
            control.vel.x     = -600;
            pick_back_state++;
            control.delay_tim = 100;
            break;
        }
        case 1: {
            control.delay_tim--;
            if (control.delay_tim < 10) {
                control.move_mode = STOP;
                pick_back_state++;
                control.delay_tim = 0;
            }
            break;
        }
        case 2: {//转180度准备往回走
            pick_back_ret = turn_angle_then_stop(180);
            if (pick_back_ret) {
                pick_back_state++;
            }
            break;
        }
        case 3: {
            pick_back_ret = l_f_then_turn(700, cross_right, -90);
            if (pick_back_ret) {
                pick_back_state++;
            }
            break;
        }
        case 4: {
            pick_back_ret = l_f_then_turn(700, cross_right, -90);
            if (pick_back_ret) {
                pick_back_state++;
            }
            break;
        }
		case 5:{
			pick_back_ret= l_f_then_turn(700, cross_left, 90);
            if (pick_back_ret) {
                pick_back_state++;
            }
            break;
        
				}
        case 6: {
            pick_back_ret = l_f_then_stop(400, cross_right);
            if (pick_back_ret) {
                pick_back_state++;
            }
            break;
        }
        case 7: {
            pick_back_ret = openmv_search();
            if (pick_back_ret) {
                pick_back_state++;
            }
            break;
        }
        default: {
            pick_back_state = 0;
            return 1;
        }
    }
    return 0;
}

// 去R回收点
uint8_t go_to_put_R(void)
{
    static uint8_t go_to_put_R_ret   = 0;
    static uint8_t go_to_put_R_state = 0;
    switch (go_to_put_R_state) {
        case 0: {
            go_to_put_R_ret = turn_angle_then_stop(90);
            if (go_to_put_R_ret) {
                go_to_put_R_state++;
            }
            break;
        }
			
        case 1: {
            go_to_put_R_ret = l_f_then_turn(700, cross_right, -90);
            if (go_to_put_R_ret) {
                go_to_put_R_state++;
            }
            break;
        }
        case 2: {
            go_to_put_R_ret = l_f_then_stop(700, cross_left);
            if (go_to_put_R_ret) {
                go_to_put_R_state++;
            }
            break;
        }
        default: {
            go_to_put_R_state = 0;
            return 1;
        }
    }
    return 0;
}

// 去G回收点
uint8_t go_to_put_B(void)
{
    static uint8_t go_to_put_R_ret   = 0;
    static uint8_t go_to_put_R_state = 0;
    switch (go_to_put_R_state) {
        case 0: {
            go_to_put_R_ret = turn_angle_then_stop(90);
            if (go_to_put_R_ret) {
                go_to_put_R_state++;
            }
            break;
        }
        case 1: {
            go_to_put_R_ret = l_f_then_stop(700, cross_right);
            if (go_to_put_R_ret) {
                go_to_put_R_state++;
            }
            break;
        }
		case 2: {
            control.move_mode = VEL_CONTROL;
            control.vel.x     = 700;
            go_to_put_R_state++;
            control.delay_tim = 30;
            break;
        }
        case 3: {
            control.delay_tim--;
            if (control.delay_tim < 10) {
                control.move_mode = STOP;
                go_to_put_R_state++;
                control.delay_tim = 0;
            }
            break;
        }
        case 4: {
            go_to_put_R_ret = l_f_then_turn(700, cross_right, -90);
            if (go_to_put_R_ret) {
                go_to_put_R_state++;
            }
            break;
        }
        case 5: {
            go_to_put_R_ret = l_f_then_stop(700, cross_left);
            if (go_to_put_R_ret) {
                go_to_put_R_state++;
            }
            break;
        }
        default: {
            go_to_put_R_state = 0;
            return 1;
        }
    }
    return 0;
}
// 去B回收点
uint8_t go_to_put_G(void)
{
    static uint8_t go_to_put_R_ret   = 0;
    static uint8_t go_to_put_R_state = 0;
    switch (go_to_put_R_state) {
        case 0: {
            go_to_put_R_ret = turn_angle_then_stop(90);
            if (go_to_put_R_ret) {
                go_to_put_R_state++;
            }
            break;
        }
				
        case 1: {
            go_to_put_R_ret = l_f_then_stop(700, cross_right);
            if (go_to_put_R_ret) {
                go_to_put_R_state++;
            }
            break;
        }
		case 2: {
            control.move_mode = VEL_CONTROL;
            control.vel.x     = 700;
            go_to_put_R_state++;
            control.delay_tim = 70;
            break;
        }
        case 3: {
            control.delay_tim--;
            if (control.delay_tim < 10) {
                control.move_mode = STOP;
                go_to_put_R_state++;
                control.delay_tim = 0;
            }
            break;
        }
        case 4: {
            go_to_put_R_ret = l_f_then_stop(700, cross_right);
            if (go_to_put_R_ret) {
                go_to_put_R_state++;
            }
            break;
        }
						case 5: {
            control.move_mode = VEL_CONTROL;
            control.vel.x     = 700;
            go_to_put_R_state++;
            control.delay_tim = 30;
            break;
        }
        case 6: {
            control.delay_tim--;
            if (control.delay_tim < 10) {
                control.move_mode = STOP;
                go_to_put_R_state++;
                control.delay_tim = 0;
            }
            break;
        }
        case 7: {
            go_to_put_R_ret = l_f_then_turn(700, cross_right, -90);
            if (go_to_put_R_ret) {
                go_to_put_R_state++;
            }
            break;
        }
        case 8: {
            go_to_put_R_ret = l_f_then_stop(700, cross_left);
            if (go_to_put_R_ret) {
                go_to_put_R_state++;
            }
            break;
        }
        default: {
            go_to_put_R_state = 0;
            return 1;
        }
    }
    return 0;
}
// 回家
uint8_t return_to_home(void)
{
    static uint8_t go_to_grab_B_ret   = 0;
    static uint8_t go_to_grab_B_state = 0;
    switch (go_to_grab_B_state) {
        case 0: {
            go_to_grab_B_ret = pre_grab();
            if (go_to_grab_B_ret) {
                go_to_grab_B_state++;
                go_to_grab_B_ret = 0;
            }
            break;
        }
        case 1: {
            control.move_mode = VEL_CONTROL;
            control.vel.x     = -500;
            go_to_grab_B_state++;
            control.delay_tim = 60;
            break;
        }
        case 2: {
            control.delay_tim--;
            if (control.delay_tim < 10) {
                control.move_mode = STOP;
                go_to_grab_B_state++;
                control.delay_tim = 0;
            }
            break;
        }
        case 3: {
            go_to_grab_B_ret = turn_angle_then_stop(-90);
            if (go_to_grab_B_ret) {
                go_to_grab_B_state++;
                go_to_grab_B_ret = 0;
            }
            break;
        }
        case 4: {
            go_to_grab_B_ret = l_f_then_stop(800, cross_right);
            if (go_to_grab_B_ret) {
                go_to_grab_B_state++;
                go_to_grab_B_ret = 0;
            }
            break;
        }
        case 5: {
            control.move_mode = VEL_CONTROL;
            control.vel.x     = 900;
            go_to_grab_B_state++;
            control.delay_tim = 100;     // 200
            break;
        }
        case 6: {
            control.delay_tim--;
            if (control.delay_tim < 10) {
                control.move_mode = STOP;
                go_to_grab_B_state++;
                control.delay_tim = 0;
            }
            break;
        }
        case 7: {
            go_to_grab_B_ret = l_f_then_stop(1000, cross_right);
            if (go_to_grab_B_ret) {
                go_to_grab_B_state++;
                go_to_grab_B_ret = 0;
            }
            break;
        }
        case 8: {
            control.move_mode = VEL_CONTROL;
            control.vel.x     = 900;
            go_to_grab_B_state++;
            control.delay_tim = 100;
            break;
        }
        case 9: {
            control.delay_tim--;
            if (control.delay_tim < 10) {
                control.move_mode = STOP;
                go_to_grab_B_state++;
                control.delay_tim = 0;
            }
            break;
        }
        default: {
            go_to_grab_B_state = 0;
            return 1;
            break;
        }
    }
    return 0;
}

/*************************************************任务函数*******************************************************/
uint8_t game_task(void)
{
    static uint8_t game_task_ret   = 0;
    static uint8_t game_task_state = 0;

    switch (game_task_state) {
		/*第一轮抓取*/
        case 0: {
            game_task_ret = go_to_grab_A();
            if (game_task_ret) {
                game_task_ret = 0;
                game_task_state++;
            }
            break;
        }
        case 1: {
            game_task_ret = grab();
            if (game_task_ret) {
                game_task_ret = 0;
                game_task_state++;
            }
            break;
        }
        case 2: {
            game_task_ret = deliver_to_PT();
            if (game_task_ret) {
                game_task_ret = 0;
                game_task_state++;
            }
            break;
        }
        case 3: {
            game_task_ret = pick_back();
            if (game_task_ret) {
                game_task_ret = 0;
                game_task_state++;
            }
            break;
        }
        case 4: {
            if (ball_color == 1)
                game_task_ret = go_to_put_R();
            else if (ball_color == 2)
                game_task_ret = go_to_put_G();
            else if (ball_color == 4)
                game_task_ret = go_to_put_B();

            if (game_task_ret) {
                game_task_ret = 0;
                game_task_state++;
            }
            break;
        }
        case 5: {
            game_task_ret = release();
            if (game_task_ret) {
                game_task_ret = 0;
                game_task_state++;
            }
            break;
        }

		/*第二轮抓取*/
        case 6: {
            game_task_ret = go_to_grab_B();
            if (game_task_ret) {
                game_task_ret = 0;
                game_task_state++;
            }
            break;
        }
        case 7: {
            game_task_ret = grab();
            if (game_task_ret) {
                game_task_ret = 0;
                game_task_state++;
            }
            break;
        }
        case 8: {
            game_task_ret = deliver_to_PT();
            if (game_task_ret) {
                game_task_ret = 0;
                game_task_state++;
            }
            break;
        }
        case 9: {
            game_task_ret = pick_back();
            if (game_task_ret) {
                game_task_ret = 0;
                game_task_state++;
            }
            break;
        }
        case 10: {
            if (ball_color == 1)
                game_task_ret = go_to_put_R();
            else if (ball_color == 2)
                game_task_ret = go_to_put_G();
            else if (ball_color == 4)
                game_task_ret = go_to_put_B();

            if (game_task_ret) {
                game_task_ret = 0;
                game_task_state++;
            }
            break;
        }
        case 11: {
            game_task_ret = release();
            if (game_task_ret) {
                game_task_ret = 0;
                game_task_state++;
            }
            break;
        }

       /*第三轮抓取*/
        case 12: {
            game_task_ret = go_to_grab_C();
            if (game_task_ret) {
                game_task_ret = 0;
                game_task_state++;
            }
            break;
        }
        case 13: {
            game_task_ret = grab();
            if (game_task_ret) {
                game_task_ret = 0;
                game_task_state++;
            }
            break;
        }
        case 14: {
            game_task_ret = deliver_to_PT();
            if (game_task_ret) {
                game_task_ret = 0;
                game_task_state++;
            }
            break;
        }
        case 15: {
            game_task_ret = pick_back();
            if (game_task_ret) {
                game_task_ret = 0;
                game_task_state++;
            }
            break;
        }
        case 16: {
            if (ball_color == 1)
                game_task_ret = go_to_put_R();
            else if (ball_color == 2)
                game_task_ret = go_to_put_G();
            else if (ball_color == 4)
                game_task_ret = go_to_put_B();

            if (game_task_ret) {
                game_task_ret = 0;
                game_task_state++;
            }
            break;
        }
        case 17: {
            game_task_ret = release();
            if (game_task_ret) {
                game_task_ret = 0;
                game_task_state++;
            }
            break;
        }
        case 18: {
            game_task_ret = return_to_home();
            if (game_task_ret) {
                game_task_ret = 0;
                game_task_state++;
            }
            break;
        }
        default: {
            game_task_state = 0;
            return 1;
        }
    }
    return 0;
}


