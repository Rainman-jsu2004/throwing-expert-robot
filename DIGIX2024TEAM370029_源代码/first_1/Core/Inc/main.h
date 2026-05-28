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

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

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
#define MotorLeftDir2_Pin GPIO_PIN_0
#define MotorLeftDir2_GPIO_Port GPIOF
#define MotorLeftDir3_Pin GPIO_PIN_1
#define MotorLeftDir3_GPIO_Port GPIOF
#define MotorLeftDir1_Pin GPIO_PIN_2
#define MotorLeftDir1_GPIO_Port GPIOF
#define MotorLeftDir4_Pin GPIO_PIN_3
#define MotorLeftDir4_GPIO_Port GPIOF
#define MotorRightDir3_Pin GPIO_PIN_0
#define MotorRightDir3_GPIO_Port GPIOC
#define MotorRightDir1_Pin GPIO_PIN_1
#define MotorRightDir1_GPIO_Port GPIOC
#define MotorRightDir4_Pin GPIO_PIN_2
#define MotorRightDir4_GPIO_Port GPIOC
#define MotorRightDir2_Pin GPIO_PIN_3
#define MotorRightDir2_GPIO_Port GPIOC
#define GRAY_B_0_Pin GPIO_PIN_4
#define GRAY_B_0_GPIO_Port GPIOC
#define GRAY_B_1_Pin GPIO_PIN_5
#define GRAY_B_1_GPIO_Port GPIOC
#define GRAY_B_2_Pin GPIO_PIN_0
#define GRAY_B_2_GPIO_Port GPIOB
#define GRAY_F_0_Pin GPIO_PIN_11
#define GRAY_F_0_GPIO_Port GPIOF
#define GRAY_F_1_Pin GPIO_PIN_12
#define GRAY_F_1_GPIO_Port GPIOF
#define GRAY_F_2_Pin GPIO_PIN_13
#define GRAY_F_2_GPIO_Port GPIOF
#define GRAY_F_3_Pin GPIO_PIN_14
#define GRAY_F_3_GPIO_Port GPIOF
#define GRAY_F_4_Pin GPIO_PIN_15
#define GRAY_F_4_GPIO_Port GPIOF
#define GRAY_F_5_Pin GPIO_PIN_0
#define GRAY_F_5_GPIO_Port GPIOG
#define GRAY_F_6_Pin GPIO_PIN_1
#define GRAY_F_6_GPIO_Port GPIOG
#define GRAY_F_7_Pin GPIO_PIN_7
#define GRAY_F_7_GPIO_Port GPIOE
#define GRAY_F_8_Pin GPIO_PIN_8
#define GRAY_F_8_GPIO_Port GPIOE

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
