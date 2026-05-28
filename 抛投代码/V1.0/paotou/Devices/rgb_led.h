/*  
 *  Nanjing JIYU Technology Co.,Ltd All rights reserved.
 *  Copyright (C) 2022 
 *  ==============================================================
 * 
 *  rgb_led.c 
 *    车上灯光控制接口
 *
 *  --------------------------------------------------------------
 *  
 */

#ifndef _RGB_LED_H
#define _RGB_LED_H

#include "system.h"

//void MX_DMA_Init(void);

void timer_rgb_led_init(void);

void rgb_led(u8 status);

//void ws281x_show(void);

//uint32_t ws281x_color(uint8_t r, uint8_t g, uint8_t b);

void ws281x_left(uint16_t n, uint8_t color[][3]);

//void ws281x_right(uint16_t n, uint8_t color[][3]);


#endif


