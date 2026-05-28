#include "PCF8591.h"

static void delay_us(uint32_t nus)
{
    uint16_t temp = 0;
    while (nus--) {
        temp = 42; // 168 MHz 大约需要 42 次循环来产生 1 微秒延时
        while (temp--);
    }
}


static void IIC_SDA_Mode_OUT(void)
{
    GPIO_InitStruct.Pin   = SDA_GPIO;
    GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull  = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(SDA_Type, &GPIO_InitStruct);
}

static void IIC_SDA_Mode_IN(void)
{
    GPIO_InitStruct.Pin   = SDA_GPIO;
    GPIO_InitStruct.Mode  = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull  = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(SDA_Type, &GPIO_InitStruct);
}


// IIC开始信号
void IIC_Start(void) 
{
    IIC_SDA_Mode_OUT();

    SDA_OUT(1);
    SCL_OUT(1);
    delay_us(5);

    SDA_OUT(0);
    delay_us(5);

    SCL_OUT(0);
    delay_us(5);
}


// IIC停止信号
void IIC_Stop(void)
{
    IIC_SDA_Mode_OUT();

    SDA_OUT(0);
    SCL_OUT(0);
    delay_us(5);

    SCL_OUT(1);
    delay_us(5);

    SDA_OUT(1);
    delay_us(5);
}

// 主机发送8位数据给从机MSB 高位先发
void IIC_Send_Byte(uint8_t d) 
{
    uint8_t i = 0;

    IIC_SDA_Mode_OUT();

    SDA_OUT(0);
    SCL_OUT(0);
    delay_us(5);
    for (i = 0; i < 8; i++) {
        if (d & (0x1 << (7 - i))) 
            SDA_OUT(1)
        else
            SDA_OUT(0);

        delay_us(5);
        SCL_OUT(1); 

        delay_us(5);
        SCL_OUT(0); 
    }
}

 // 等待从机给主机应答或者不应答
uint8_t IIC_Wait_Ack(void)
{
    uint8_t ack = 0;
    
    IIC_SDA_Mode_IN();

    SCL_OUT(1);
    delay_us(5);

    if (SDA_IN == 1)
        ack = 1;
    else
        ack = 0;

    SCL_OUT(0);

    delay_us(5);
    return ack;
}

uint8_t IIC_Read_Byte(void) // 从机发送8位数据给主机
{
    uint8_t i    = 0;
    uint8_t data = 0;

    IIC_SDA_Mode_IN();

    SCL_OUT(0);
    delay_us(5);

    for (i = 0; i < 8; i++) {
        SCL_OUT(1); 
        delay_us(5);
        if (SDA_IN == 1)
            data |= (0x1 << (7 - i)); 
        else
            data &= ~(0x1 << (7 - i)); 

        SCL_OUT(0); 
        delay_us(5);
    }
    return data;
}

// 主机发送应答或者不应答给从机
void IIC_Ack(uint8_t ack) 
{
    IIC_SDA_Mode_OUT();

    SDA_OUT(0);
    SCL_OUT(0);
    delay_us(5);

    SDA_OUT(ack);
    delay_us(5);

    SCL_OUT(1); 
    delay_us(5);

    SCL_OUT(0);
    delay_us(5);
}

void PCF8591T_Read_AD(uint8_t addr, uint8_t *data)
{
    IIC_Start();
    IIC_Send_Byte(addr);
    IIC_Wait_Ack();
    IIC_Send_Byte(0x40);
    IIC_Wait_Ack();
    IIC_Start();
    IIC_Send_Byte(addr + 1);
    IIC_Wait_Ack();
    data[3] = IIC_Read_Byte();
    IIC_Stop();
    delay_us(40);
    IIC_Start();
    IIC_Send_Byte(addr);
    IIC_Wait_Ack();
    IIC_Send_Byte(0x41);
    IIC_Wait_Ack();
    IIC_Start();
    IIC_Send_Byte(addr + 1);
    IIC_Wait_Ack();
    data[0] = IIC_Read_Byte();
    IIC_Stop();
    delay_us(40);
    IIC_Start();
    IIC_Send_Byte(addr);
    IIC_Wait_Ack();
    IIC_Send_Byte(0x42);
    IIC_Wait_Ack();
    IIC_Start();
    IIC_Send_Byte(addr + 1);
    IIC_Wait_Ack();
    data[1] = IIC_Read_Byte();
    IIC_Stop();
    delay_us(40);
    IIC_Start();
    IIC_Send_Byte(addr);
    IIC_Wait_Ack();
    IIC_Send_Byte(0x43);
    IIC_Wait_Ack();
    IIC_Start();
    IIC_Send_Byte(addr + 1);
    IIC_Wait_Ack();
    data[2] = IIC_Read_Byte();
    IIC_Stop();
    delay_us(100);
}


#define IIC_MAX_ADDRESS 0x7F  // 最大地址范围

void IIC_Scan(void)
{
    uint8_t address;
    uint8_t response;

    printf("Scanning IIC bus...\r\n");
    
    for (address = 0; address <= IIC_MAX_ADDRESS; address++) {
        IIC_Start();                 // 发送IIC开始信号
        IIC_Send_Byte(address << 1); // 发送地址并进行写操作
        response = IIC_Wait_Ack();   // 等待应答信号
        
        if (response == 0) { // 如果应答信号有效，表示有设备
            printf("IIC device found at address 0x%02X\r\n", address);
        }

        IIC_Stop(); // 发送IIC停止信号
    }

    printf("IIC scan complete.\r\n");
}

uint8_t A_front[8];

void PCF8591T_DATE_NUM(int16_t front[])
{
    PCF8591T_Read_AD(0x92, &A_front[4]);
    PCF8591T_Read_AD(0x90, &A_front[0]);
    for (uint8_t i = 0; i < 8; i++) {
             front[7 - i] = A_front[i];
     }
	
#ifdef PRINTF_PCF_DATA
    printf("%d %d %d %d %d %d %d %d\r\n", A_front[0], A_front[1], A_front[2], A_front[3], A_front[4], A_front[5], A_front[6], A_front[7]);
#endif
	}
	
