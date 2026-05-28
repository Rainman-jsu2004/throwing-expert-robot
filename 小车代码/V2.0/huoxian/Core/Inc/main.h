/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.h
 * @brief          : Header for main.c file.
 *                   This file contains the common defines of the application.
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2024 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

#include "tim.h"
#include "usart.h"
#include "gpio.h"
#include "spi.h"
#include "adc.h"

#include "servo.h"
#include "motor.h"
#include "openmv.h"
#include "mpu6500.h"
#include "PCF8591.h"

#include "track.h"
#include "control.h"
#include "task_new.h"
/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */
#define LED0_TOGGLE HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_2);
#define LED1_TOGGLE HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_3);

/*选择当前模式，三个不能同时打开，只能打开一个
** GAME_SATRT  任务模式
** LINE_FOLLOW_TEST 巡线测试模式
** GRAY_THRESHOLD_SET 设置灰度传感器阈值模式
*/
//#define GRAY_THRESHOLD_SET
//#define LINE_FOLLOW_TEST
#define GAME_SATRT

// 打印灰度传感器开关
#define PRINTF_GRAY_ANALOG   // 打印模拟量
#define PRINTF_GRAY          // 打印对应数字量


// pid参数
#define P 60.0
#define I 0.0
#define D 0.0


/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
