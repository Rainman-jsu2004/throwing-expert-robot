#ifndef __OPENMV_H__
#define __OPENMV_H__

#include "main.h"

/* 向上位机发送信息 */
typedef struct
{
	unsigned char mode;
    int x;
    int y;
    int h;
    int m;
} openmv_data_t;

extern openmv_data_t openmv;

void openmv_init(void);
int ByteToInt(char a);
void HAL_UART3_RxCpltCallback(UART_HandleTypeDef *huart);
void USER_UART3_IRQHandler(UART_HandleTypeDef *huart);

#endif
