/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "stm32f4xx.h"
#include "oled.h"
#include "stdio.h"
#include "string.h"
#include "motor.h"
#include "gray.h"
#include "pid.h"
#include "servo.h"
#include "stdlib.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */       
#ifdef __GNUC__                                                    //串口重定向
  #define PUTCHAR_PROTOTYPE int __io_putchar(int ch)
#else
  #define PUTCHAR_PROTOTYPE int fputc(int ch, FILE *f)
#endif

PUTCHAR_PROTOTYPE
{
  HAL_UART_Transmit(&huart3,(uint8_t *)&ch,1,0xFFFF);
  return ch;
}

char uart_tx[50];                                                 // 发送缓冲区
char uart_rx[50];                                                 // 接收缓冲区
int number1 = 0, number2 = 0, number3 = 0;                        // 用于调试或状态记录 //1： x坐标   2：颜色ID     3：距离或面积
uint8_t model=0;                                                  // 工作模式（寻线 / 找物块）
uint8_t a=0;                                    
extern int g[];                                                   // OpenMV 返回的某种数组（可能是物块编号）
extern uint8_t choose;                                            // 当前选中的物块编号
extern float x_final;                                             // 最终目标物块的 X 坐标（用于舵机对准）
extern float color_final;                                         // 最终目标物块的颜色
extern float number_x[];                                          // 所有物块的 X 坐标数组
extern float number_color[];                                      // 所有物块的颜色数组
extern int receive_count;                                         // 接收到的物块数量
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_USART3_UART_Init();
  MX_TIM2_Init();
  MX_TIM7_Init();
  MX_TIM4_Init();
  MX_UART4_Init();
  /* USER CODE BEGIN 2 */
  
// HAL_GPIO_WritePin(GPIOG,GPIO_PIN_12,0);
// HAL_GPIO_WritePin(GPIOG,GPIO_PIN_14,0);
// HAL_GPIO_WritePin(GPIOG,GPIO_PIN_15,0);
//  HAL_GPIO_WritePin(GPIOG,GPIO_PIN_12,1);
  HAL_TIM_Base_Start_IT(&htim7);
//  HAL_UART_Receive_IT(&huart3,(void *)&uart_rx,1);
  HAL_UARTEx_ReceiveToIdle_IT(&huart3,(uint8_t *)uart_rx,50);
  MotorInit();
  ServoInit();
  HAL_GPIO_WritePin(GPIOD,GPIO_PIN_2,1);
  HAL_GPIO_WritePin(GPIOD,GPIO_PIN_3,1);
  ServoSet_1(10);
  ServoSet_2(90);
  /* USER CODE END 2 */



//主循环

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */
//		
	  
    /* USER CODE BEGIN 3 */
//		 ServoSet_1(135);
		
		// 按键切换模式（寻线/搬运）
		if(HAL_GPIO_ReadPin(GPIOG,GPIO_PIN_14)==GPIO_PIN_RESET)         // 按键切换模式（寻线/搬运）
		{
			HAL_Delay(10);
			while(HAL_GPIO_ReadPin(GPIOG,GPIO_PIN_14)==GPIO_PIN_RESET)
			HAL_Delay(10);                                                // 切换模式
//			printf("1");
//			HAL_GPIO_TogglePin(GPIOD,GPIO_PIN_2);
//			HAL_GPIO_TogglePin(GPIOD,GPIO_PIN_3);
			model=!model;
//			a++;
		}
		// 根据choose变量控制LED灯指示颜色
		if(choose==0)//red
		{
			  HAL_GPIO_WritePin(GPIOD,GPIO_PIN_2,1);
			  HAL_GPIO_WritePin(GPIOD,GPIO_PIN_3,0);
		}
		else if(choose==1)//green
		{
			  HAL_GPIO_WritePin(GPIOD,GPIO_PIN_2,0);
			  HAL_GPIO_WritePin(GPIOD,GPIO_PIN_3,1);
		}
		else if(choose==2)//blue
		{
			  HAL_GPIO_WritePin(GPIOD,GPIO_PIN_2,1);
			  HAL_GPIO_WritePin(GPIOD,GPIO_PIN_3,1);
		}
//		sprintf(uart_tx,"x1=%d x2=%d x3=%d x4=%d x5=%d x6=%d x7=%d x8=%d x9=%d x10=%d x11=%d x12=%d \r\n",g[0],g[1],g[2],g[3],g[4],g[5],g[6],g[7],g[8],g[9],g[10],g[11]);
//		HAL_UART_Transmit(&huart4,(uint8_t *)uart_tx,strlen(uart_tx),50);
//	    HAL_Delay(20);
//		printf("re=%d \r\n",1);
//		 printf("numbers: %d, %d, %d\n", number1, number2, number3);
//		HAL_Delay(20);

   
	

  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 180;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Activate the Over-Drive mode
  */
  if (HAL_PWREx_EnableOverDrive() != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}



/* USER CODE BEGIN 4 */
//UART中断回调函数（接收OpenMV数据）
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
	
//	HAL_GPIO_TogglePin(GPIOD,GPIO_PIN_2);
//	HAL_GPIO_TogglePin(GPIOD,GPIO_PIN_3);
    char *start_ptr = NULL;
    char *end_ptr = NULL;
    start_ptr = strchr(uart_rx, '#');
    if (start_ptr != NULL) {
        start_ptr++; 
        end_ptr = strchr(start_ptr, '$'); 
        if (end_ptr != NULL) {
            *end_ptr = '\0'; 
            number1 = atoi(start_ptr);              // x坐标
        }
    }
    start_ptr = end_ptr + 1; 
    end_ptr = strchr(start_ptr, '!'); 
    if (end_ptr != NULL) {
        *end_ptr = '\0'; 
        number2 = atoi(start_ptr);                // 颜色ID 
    }
    start_ptr = end_ptr + 1; 
    end_ptr = strchr(start_ptr, '*');  
    if (end_ptr != NULL) {
        *end_ptr = '\0';  
        number3 = atoi(start_ptr);                // 距离或面积
    }
	process_received_data(number1,number3);
//    printf("numbers: %d, %d, %d,%.2f,%.2f\n", number1, number2, number3,x_final,color_final);
	HAL_UARTEx_ReceiveToIdle_IT(&huart3,(uint8_t *)uart_rx,50);
//		sprintf(uart_tx,"%s \r\n",new_rx);
//		HAL_UART_Transmit(&huart4,(uint8_t *)uart_tx,strlen(uart_tx),50);
}
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
