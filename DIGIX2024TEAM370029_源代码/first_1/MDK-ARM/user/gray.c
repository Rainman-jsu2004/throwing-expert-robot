/*  
 *  Nanjing JIYU Technology Co.,Ltd All rights reserved.
 *  Copyright (C) 2023 
 *  ==============================================================
 * 
 *  gray.c 
 *    ??????????
 *
 *  --------------------------------------------------------------
 *  
 */

#include "gray.h"
//小车通过 12 个灰度传感器 实时读取地面反射光强度，判断小车是否偏离轨迹。（0为黑线，1为白线）
int g[12]={0,0,0,0,0,0,0,0,0,0,0,0}; 
/**
 * @brief detect black and white
 * 
* @param through the value of pins,0 represent black (low)  ;1 represent white  (high)
 */
void get_gray(void)
{
	g[0]=HAL_GPIO_ReadPin(GRAY_F_2_GPIO_Port,GRAY_F_2_Pin);	// 
	g[1]=HAL_GPIO_ReadPin(GRAY_F_1_GPIO_Port,GRAY_F_1_Pin);	// 
	g[2]=HAL_GPIO_ReadPin(GRAY_F_0_GPIO_Port,GRAY_F_0_Pin);	// 
	g[3]=HAL_GPIO_ReadPin(GRAY_F_5_GPIO_Port,GRAY_F_5_Pin);	// 
	g[4]=HAL_GPIO_ReadPin(GRAY_F_4_GPIO_Port,GRAY_F_4_Pin);	// 
	g[5]=HAL_GPIO_ReadPin(GRAY_F_3_GPIO_Port,GRAY_F_3_Pin);	// 
	g[6]=HAL_GPIO_ReadPin(GRAY_F_8_GPIO_Port,GRAY_F_8_Pin);	// 
	g[7]=HAL_GPIO_ReadPin(GRAY_F_7_GPIO_Port,GRAY_F_7_Pin);	// 
	g[8]=HAL_GPIO_ReadPin(GRAY_F_6_GPIO_Port,GRAY_F_6_Pin);	// 
	g[9]=HAL_GPIO_ReadPin(GRAY_B_2_GPIO_Port,GRAY_B_2_Pin);	// 
    g[10]=HAL_GPIO_ReadPin(GRAY_B_1_GPIO_Port,GRAY_B_1_Pin);// 
	g[11]=HAL_GPIO_ReadPin(GRAY_B_0_GPIO_Port,GRAY_B_0_Pin);// 
	// 
	//printf("x1=%d x2=%d x3=%d x4=%d x5=%d x6=%d x7=%d x8=%d x9=%d x10=%d x11=%d x12=%d\r\n",g[0],g[1],g[2],g[3],g[4],g[5],g[6],g[7],g[8],g[9],g[10],g[11]);   
}
