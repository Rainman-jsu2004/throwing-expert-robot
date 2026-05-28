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

/************************************* 一些测试开关 ************************************/

#define TWO_WHEEL
#define MID_VALUE      0 

//#define TEST_LINE_FOLLOW



// #define PRINTF_GRAY_DATA // 打印灰度值
// #define PRINTF_MID_VAL    // 打印中间值
// #define PRINTF_PID_OUTPUT // 打印PID输出

/*******************************************************************************/


// 两轮
#ifdef TWO_WHEEL
#define P 60.0
#define I 0.0
#define D 0.0
#endif

#if ((!defined FOUR_WHEEL&& !defined TWO_WHEEL))
#define P 0.0
#define I 0.0
#define D 0.0
#endif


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
