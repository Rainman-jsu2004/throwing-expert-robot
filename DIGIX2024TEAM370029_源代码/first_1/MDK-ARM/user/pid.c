#include "pid.h"
#include "gray.h"
#include "motor.h"
#include "main.h"
#include "servo.h"
#include "usart.h"
#include "stdio.h"
#include "string.h"
//通过PID算法实现循迹，通过任务调度器完成复杂路径规划、物块识别、抓取与释放
#define NUM_COUNT 5
float   Pkp=-60,Pki=0,Pkd =-35;//Pkp=-70,Pki=0,Pkd =-65;
float   Pkp_1=-80,Pki_1=0,Pkd_1 =-50;//Pkp=-70,Pki=0,Pkd =-65;
int16_t PWM0=800,PWM1=0,PWM2=0;
uint8_t task=0;
uint8_t choose=0; // red 0 green 1  blue 2
uint8_t count_choose=0;
uint8_t count=0;
uint16_t cx;
extern uint8_t a;
extern int g[];
extern uint8_t model;
extern uint8_t number1;
extern uint8_t number2;
extern uint8_t number3;
uint8_t su_f=0;
uint8_t su_b=0;
uint8_t su_l=0;
uint8_t su_r=0;
uint8_t turn=0;
uint8_t servo_down=0;
extern char uart_tx[];
uint8_t l=3;
float x_final=0;
float color_final=0;
float number_x[NUM_COUNT];
float number_color[NUM_COUNT];
int receive_count = 0; 

//连续多次收到的目标物块数据做平均滤波，得到稳定可靠的中心坐标和颜色值
void process_received_data(float n1, float n3) {
    if (receive_count < NUM_COUNT) {
			// receive_count：保存当前目标的X坐标,receive_count:保存当前目标的颜色编号
        number_x[receive_count] = n1;
        number_color[receive_count] = n3;
        receive_count++;

			//已收满5次，开始计算平均值
        if (receive_count == NUM_COUNT) {
            float sum1 = 0, sum3 = 0;
            for (int i = 0; i < NUM_COUNT; i++) {
                sum1 += number_x[i];
                sum3 += number_color[i];
            }
            x_final = sum1 / NUM_COUNT;
            color_final = sum3 / NUM_COUNT;
           
        }
    }
}

float pid_openmv()
{
	cx=number1;                     // 来自OpenMV的物体 x 坐标
	static float last_error;      
	static float integral; 
	static float line_err;
	float output;
	//把摄像头横向 160 像素映射成 7 档转向指令
	if(0<cx &&cx <=32) line_err=3;             //目标在最左侧，猛右转
	else if (32<cx &&cx <=47) line_err=2;      //目标在左侧，中速右转
	else if (47<cx &&cx <=65) line_err=1;      //	目标稍偏左，轻右转
	else if (65<cx &&cx <=100) line_err=0;     //目标在“容忍带”内，直行
	else if (100<cx &&cx <=118) line_err=-1;   //目标稍偏右，轻左转
	else if (118<cx &&cx <=133) line_err=-2;   //目标在右侧，中速左转
	else if (133<cx ) line_err=-3;             //	目标在最右侧，猛左转
	else line_err=0;
	//pid计算
	integral += line_err;
	output = Pkp_1 * line_err + Pki_1 * integral + Pkd_1 * (line_err - last_error);
	last_error = line_err;
	if(model==0) last_error=0,line_err=0;      //切换纯巡线”(model==0)，强制误差、积分全部清零，防止 OpenMV 误动作。
	return output;
}

float PID_out()       //主循迹PID
{
	static float last_error;      
	static float integral; 
	static float line_err;   
	float output;
	get_gray();                  // 读取12个灰度传感器
	su_f=g[0] + g[1] + g[2] + g[3] + g[4] + g[5] + g[6] + g[7] + g[8];
	su_b=g[9]+g[10]+g[11];
	su_l=g[0]+g[1]+g[2]+g[3];
	su_r=g[7]+g[8]+g[6]+g[5];
	if(task==20 && su_f == 1)     // 根据黑线位置，设定line_err(1为白色，0为黑色)
	{
		if(g[4] == 1) line_err = 0;
        else if(g[3] == 1) line_err = 2;//right
        else if(g[5] == 1) line_err = -2;//left
        else if(g[2] == 1) line_err = 6;
        else if(g[6] == 1) line_err = -6;
        else if(g[1] == 1) line_err = 9;
        else if(g[7] == 1) line_err = -9;
        else if(g[0] == 1) line_err = 12;
        else if(g[8] == 1) line_err = -12;
		else line_err=0;
	}
	else if(task!=20 && su_f == 1)//0 1 2 //3 4 5// 6 7 8
	{
        if(g[4] == 1) line_err = 0;
        else if(g[3] == 1) line_err = 2;//right
        else if(g[5] == 1) line_err = -2;//left
        else if(g[2] == 1) line_err = 6;
        else if(g[6] == 1) line_err = -6;
        else if(g[1] == 1) line_err = 8;
        else if(g[7] == 1) line_err = -8;
        else if(g[0] == 1) line_err = 10;
        else if(g[8] == 1) line_err = -10;
		else line_err=0;
	}
	else if(su_f==0)
	{
		if(last_error>=10) line_err=12;
		else if(last_error<=-10) line_err=-12;
	}
	//pid计算
	integral += line_err;
	output = Pkp * line_err + Pki * integral + Pkd * (line_err - last_error);
	last_error = line_err;
	if(model==0) last_error=0,line_err=0;
	return output;  
}

//与 PID_out() 类似，但line_err范围更小（±4），用于低速精准控制（如接近物块时）。
float PID_out_1()
{
	static float last_error;      
	static float integral; 
	static float line_err;
	float output;
	get_gray();
	su_f=g[0] + g[1] + g[2] + g[3] + g[4] + g[5] + g[6] + g[7] + g[8];
	su_b=g[9]+g[10]+g[11];
	su_l=g[0]+g[1]+g[2]+g[3];
	su_r=g[7]+g[8]+g[6]+g[5];
	 if(su_f == 1)//0 1 2 //3 4 5// 6 7 8
	{
        if(g[4] == 1) line_err = 0;
        else if(g[3] == 1) line_err = 2;//right
        else if(g[5] == 1) line_err = -2;//left
        else if(g[2] == 1) line_err = 3;
        else if(g[6] == 1) line_err = -3;
        else if(g[1] == 1) line_err = 4;
        else if(g[7] == 1) line_err = -4;
        else if(g[0] == 1) line_err = 4;
        else if(g[8] == 1) line_err = -4;
		else line_err=0;
	}
	else line_err=0;
//	else if(su_f==0)
//	{
//		if(last_error>=10) line_err=12;
//		else if(last_error<=-10) line_err=-12;
//	}
	integral += line_err;
	output = Pkp * line_err + Pki * integral + Pkd * (line_err - last_error);
	last_error = line_err;
	if(model==0) last_error=0,line_err=0;
	return output;  
}

//PWM限幅器，用于保护电机不会因为PID输出过大而超速或反转
void PWM_Xianfu(int max,int *PWM1,int *PWM2)
{
	if(*PWM1>max)  *PWM1 = max;
	if(*PWM1<-max) *PWM1 =-max;
	
	if(*PWM2>max)  *PWM2 = max;
	if(*PWM2<-max) *PWM2 =-max;
}

void stop(void)
{
	Motor_l(0);
	Motor_r(0);
}


void turn_right1(void)       //turn_right1  右转	较小	4 次循环	≈ 14 ms
{
	static uint16_t tim_21=0;
	tim_21++;
	if(tim_21>=10)
	{
	Motor_l(1000);
	Motor_r(-1000);
	static uint16_t tim_11=0;
	tim_11++;
	if(tim_11>4)               //持续4次调用后停止
	{	
	  stop();
	  tim_11=0;
	  tim_21=0;
	  task++;
//	  model=0;
	}
	}
}

void turn_right2(void)     //turn_right2	右转	稍大	5 次循环	≈ 15 ms
{
	static uint16_t tim_21=0;
	tim_21++;
	if(tim_21>=10)
	{
	Motor_l(1000);
	Motor_r(-1000);
	static uint16_t tim_11=0;
	tim_11++;
	if(tim_11>5)
	{	
	  stop();
	  tim_11=0;
	  tim_21=0;
	  task++;
//	  model=0;
	}
	}
}
void turn_left1(void)   //turn_left1	左转	较小	4 次循环	≈ 14 ms
{
	static uint16_t tim_21=0;
	tim_21++;
	if(tim_21>=10)
	{
	Motor_l(-1000);
	Motor_r(1000);
	static uint16_t tim_11=0;
	tim_11++;
	if(tim_11>4)
	{	
	  stop();
	  tim_11=0;
	  tim_21=0;
	  task++;
//	  model=0;
	}
	}
}
void turn_left2(void)  //turn_left2	左转	稍大	7 次循环	≈ 17 ms
{
	static uint16_t tim_21=0;
	tim_21++;
	if(tim_21>=10)
	{
	Motor_l(-1000);
	Motor_r(1000);
	static uint16_t tim_11=0;
	tim_11++;
	if(tim_11>7)
	{	
	  stop();
	  tim_11=0;
	  tim_21=0;
	  task++;
//	  model=0;
	}
	}
}

void turn_r(void)  //turn_r 	task_2=18/19	 18/19(转弯持续次数) 	28/29 ms  十字路口右转
{
	static uint16_t tim_21=0;
	tim_21++;
	if(tim_21>=10)
	{
	Motor_l(1000);
	Motor_r(-1000);
	static uint16_t tim_11=0;
	tim_11++;
	static uint8_t task_2=0;
	// 根据当前 task 决定转弯时长
	if(task==1 || task==23 || task==25 || task==28) task_2=19;
	else task_2=18;
	if(tim_11>task_2)//19
	{	
	  stop();
	  tim_11=0;
	  tim_21=0;
	  task++;
//		model=0;
	}
	}
}
void turn_l(void)   //turn_r	task_2=18/19 	18/19  	28/29 ms	普通弯道右转
{
	static uint16_t tim_10=0;
	tim_10++;
	if(tim_10>=10)
	{
	Motor_l(-1000);
	Motor_r(1000);
	static uint16_t tim_11=0;
	tim_11++;
	static uint8_t tl=0;
	if(task==33) tl=19;
	else tl=18;
	 if(tim_11>tl)//18
	{	
	  stop();
	  tim_11=0;
	  tim_10=0;
//		model=0;
	  task++;
	}
	}
}

void turn_all(void)    //turn_all  	34（转弯次数）	 49 ms	 180°  调头
{
	static uint16_t tim_10=0;
	tim_10++;
	if(tim_10>=15)
	{
	Motor_l(-1000);
	Motor_r(1000);
	static uint16_t tim_11=0;
	tim_11++;
	if(tim_11>34)
	{	
	  stop();
	  tim_11=0;
	  tim_10=0;
//	    model=0;
	  task++;
	}
	}
}
void task_1(void)
{
	  static uint8_t ok=0;
	  Motor_l(1000);
	  Motor_r(1000);
	static uint8_t tim_4=0;
	tim_4++;
	if(tim_4>=6)
	{
	if((g[0]+g[1]+g[2])==0 && su_r>=3)
	{
		ok=1;
	}
	if(ok==1)
	{
	    static uint16_t tim_1=0;
		tim_1++;
		if(tim_1>5)
		{
		  stop();
		  ok=0;
		  tim_4=0;
		  task++;
		}
	}
    }
}
void task_2(void)
{
	static uint8_t Task_2=0;
	if(Task_2==0) Motor_l(500),Motor_r(500);
	if(su_f>=7) Task_2=1;
    if(Task_2==1)
	{
	stop();
	static uint16_t tim_4=0;
	tim_4++;
	if(tim_4>=10)//stop
	{
	ServoGrab();
	static uint16_t tim_1=0;
	tim_1++;
	if(tim_1>=30)//grab
	{
		ServoUp_1();
		static uint16_t tim_5=0;
		static uint8_t Task_3=0;
		tim_5++;
		if(tim_5>=20)//up
		{
		if(Task_3==0)Motor_l(-500), Motor_r(-500);
		static uint16_t tim_2=0;
	    tim_2++;
		if(tim_2>=20)//back
		{
			Task_3=1;
			stop();
			tim_4=0;
			tim_1=0;
			Task_2=0;
			tim_5=0;
			tim_2=0;
			task++;
			Task_3=0;
		}
		}
	}
	}
	}
}
void task_3(void)//1
{
		static uint8_t Task_3=0;
		if(Task_3==0)Motor_l(PWM1),Motor_r(PWM2);
		if((g[8]+g[7]+g[6])<=1 && su_l>=3 && task==25)Task_3=1;
		else if((g[8]+g[7]+g[6])==0 && su_l>=3 && task!=25)Task_3=1;
		if(Task_3==1)
		{
			static uint16_t tim_2=0;
			tim_2++;
			if(tim_2>=5)
			{
				
				stop();
				Task_3=0;
				tim_2=0;
				count_choose=1;
				task++;
				
			}
		}
		
}
void task_4(void)//2
{
	static uint8_t Task_4=0;
	if(Task_4==0)
	{
		if(task<=10)Motor_l(800+PID_out()),Motor_r(800-PID_out());
		else Motor_l(400+PID_out_1()),Motor_r(400-PID_out_1());
	}
	if(su_f>=4)Task_4=1;
	if(Task_4==1)
	{
		static uint16_t tim_2=0;
		tim_2++;
		if(tim_2>=5)
		{
			stop();
			tim_2=0;
			Task_4=0;
			count_choose=1;
			task++;
				
		}	
		
	}
}
void task_5(void)//3
{
	static uint8_t Task_4=0;
	if(Task_4==0)
	{
		if(task==27)Motor_l(600+PID_out()),Motor_r(600-PID_out());
		else Motor_l(PWM1),Motor_r(PWM2);
	}
	if((g[0]+g[1]+g[2])==0 && su_r>=l)Task_4=1;
	if(Task_4==1)
	{
		static uint16_t tim_2=0;
		tim_2++;
		static uint8_t tr=0;
		if(task==27)tr=3;
		else tr=5;
		if(tim_2>=5)
		{
			stop();
			tim_2=0;
			Task_4=0;
			count_choose=1;
			task++;
		}		
	}
	
}
void task_6(void)//4
{
	ServoGrab();
	static uint8_t Task_4=0;
	if(Task_4==0)Motor_l(PWM1),Motor_r(PWM2);
	if((g[0]+g[1]+g[2])==0 && su_r>=l)Task_4=1;
	if(Task_4==1)
	{
		static uint16_t tim_2=0;
		tim_2++;
		if(tim_2>=5)
		{
			stop();
			tim_2=0;
			Task_4=0;
			count_choose=1;
			task++;
		}		
	}
	
}
void task_7(void)//5
{
	static uint8_t Task_4=0;
	if(Task_4==0)Motor_l(PWM1),Motor_r(PWM2);
	if((g[8]+g[7]+g[6])==0 && su_l>=l)Task_4=1;
	if(Task_4==1)
	{
		static uint16_t tim_2=0;
		tim_2++;
		if(tim_2>=5)
		{
			stop();
			tim_2=0;
			Task_4=0;
			count_choose=1;
			task++;
		}		
	}
	
}
void task_8(void)//6
{
	static uint8_t Task_4=0;
	if(Task_4==0)Motor_l(PWM1),Motor_r(PWM2);
	if(su_f>=4)Task_4=1;
	if(Task_4==1)
	{
		static uint16_t tim_2=0;
		tim_2++;
		if(tim_2>=5)
		{
			stop();
			tim_2=0;
			Task_4=0;
			count_choose=1;
			task++;
			
		}		
	}
}
void task_9(void)//7
{
	ServoGrab();
	static uint8_t Task_4=0;
	if(Task_4==0)Motor_l(PWM1),Motor_r(PWM2);
	if((g[0]+g[1]+g[2])==0 && su_r>=l)Task_4=1;
	if(Task_4==1)
	{
		static uint16_t tim_2=0;
		tim_2++;
		if(tim_2>=5)
		{
			stop();
			tim_2=0;
			Task_4=0;
			count_choose=1;
			task++;
			
		}		
	}
	
}
void task_10(void)//8
{
	ServoGrab();
	static uint8_t Task_4=0;
	if(Task_4==0)Motor_l(PWM1),Motor_r(PWM2);
	if((g[0]+g[1]+g[2])==0 && su_r>=l)Task_4=1;
	if(Task_4==1)
	{
		static uint16_t tim_2=0;
		tim_2++;
		if(tim_2>=5)
		{
			stop();
			tim_2=0;
			Task_4=0;
			count_choose=1;
			task++;
			
		}		
	}
	
}
void task_11(void)//9
{
	static uint8_t Task_4=0;
	static uint8_t Task_5=0;
	if(Task_4==0)Motor_l(PWM1),Motor_r(PWM2);
	if(su_f>=4)Task_4=1;
	if(Task_4==1)
	{
		if(Task_5==0)Motor_l(300),Motor_r(300);
		static uint16_t tim_2=0;
		tim_2++;
		if(tim_2>=25)
		{
			stop();
			tim_2=0;
			Task_4=0;
			Task_5=0;
			count_choose=1;
			task++;
			
		}		
	}
}
void task_12(void)//turn_all
{
	ServoRelease();
	static uint8_t Task_5=0;
	static uint16_t tim_4=0;
	tim_4++;
	if(tim_4>30)
	{
		static uint16_t tim_2=0;
		tim_2++;
		if(Task_5==0)Motor_l(-1000),Motor_r(-1000);
		if(tim_2>=15) Task_5=1,stop(),tim_2=0,Task_5=0,count_choose=1,tim_4=0,task++;
	}
}
void task_13(void)
{
	ServoDown();
	static uint8_t Task_5=0;
	static uint16_t tim_2=0;
	static uint8_t Task_6=0;
	tim_2++;
	if(tim_2>20)
	{
		static uint16_t tim_3=0;
		tim_3++;
	    if(Task_5==0)Motor_l(800),Motor_r(800);
	    if(tim_3>=40)//
		{
			static uint8_t open=0;
			if(open==0) printf("1"),open=1;
			pid_openmv();
			if(number3<200)
			{
				Motor_l(300+pid_openmv()),Motor_r(300-pid_openmv());
				if(number2>=95)Task_5=1;//Task_5=1,stop(),tim_2=0,Task_5=0,tim_3=0,count_choose=1,choose=number3,task++;
				if(Task_5==1)
				{
//					if(color_final<0.4) choose=0;
//					else if(color_final>=0.4 && color_final<1.1) choose=1;
//					else choose=2;
					if(Task_6==0)Motor_l(800),Motor_r(800);
					static uint16_t tim_4=0;
					tim_4++;
					if(tim_4>50)
					{
						Task_6=1;
						ServoGrab();
						static uint16_t tim_20=0;
						tim_20++;
						if(tim_20>30)
						{
							Task_5=1,stop(),tim_2=0,Task_5=0,tim_4=0,tim_3=0,count_choose=1,receive_count=0,Task_6=0,tim_20=0,open=0,printf("0"),task++;
						}
					}
					
				}
			}
			else
			{
				if(Task_6==0)Motor_l(800),Motor_r(800);
				static uint16_t tim_4=0;
				tim_4++;
				if(tim_4>50)
				{
					x_final=65;
					choose=2;
					Task_6=1;
					ServoGrab();
					static uint16_t tim_20=0;
					tim_20++;
					if(tim_20>30)
					{
						Task_5=1,stop(),tim_2=0,Task_6=0,Task_5=0,tim_4=0,tim_3=0,count_choose=1,tim_20=0,printf("0"),task++;
					}
				}
			}
			
		}
		
	}
}
void task_14(void)
{
//	ServoGrab();
//	static uint16_t tim_3=0;
//	tim_3++;
//	if(tim_3>20)
//	{
		ServoUp_2();
		static uint8_t Task_5=0;
		static uint16_t tim_4=0;
		static uint8_t Task_6=0;
		tim_4++;
		if(tim_4>20)
		{
			static uint16_t gray=0;
			if(Task_5==0)Motor_l(1000),Motor_r(1000);
			if(su_f>=3) gray=1;
			if(gray==1)
			{
				static uint16_t tim_5=0;
				tim_5++;
				if(tim_5>3)
				{
					if(su_f>=3) Task_6=1;
					if(Task_6==1)
					{								
						static uint16_t tim_6=0;
						tim_6++;
						if(tim_6>=3)Task_5=1,stop(),tim_4=0,gray=0,tim_5=0,Task_5=0,Task_6=0,count_choose=1,task++;
					}
				}
			}
			
		}
//	}
}
void task_15(void)
{
	static uint8_t Task_4=0;
	static uint8_t Task_5=0;
	static uint8_t Task_6=0;
	if(Task_4==0)Motor_l(600+PID_out()),Motor_r(600-PID_out());
		if(choose==0)
		{
			if((g[0]+g[1]+g[2])==0 && su_r>=l)Task_4=1;
			if(Task_4==1)
			{
				static uint16_t tim_2=0;
				tim_2++;
				if(tim_2>=5)
				{
				stop();
				tim_2=0;
				Task_4=0;
				count_choose=1;
				task++;
			
				}		
			}
		}
		else if(choose==1)
		{
			if((g[0]+g[1]+g[2])==0 && su_r>=l) Task_5=1;
			if(Task_5==1)
			{
				static uint16_t tim_2=0;
				tim_2++;
				if(tim_2>5)
				{
					if((g[0]+g[1]+g[2])==0 && su_r>=l)Task_4=1;
					if(Task_4==1)
					{
						static uint16_t tim_3=0;
						tim_3++;
						if(tim_3>=5)
						{
							stop();
							tim_2=0;
							tim_3=0;
							Task_4=0;
							Task_5=0;
							count_choose=1;
							task++;
							
						}		
					}
				}
			}
			
		}
		else if(choose==2)
		{
			if((g[0]+g[1]+g[2])==0 && su_r>=l) Task_6=1;
			if(Task_6==1)
			{
				static uint16_t tim_2=0;
				tim_2++;
				if(tim_2>5)
				{
					if((g[0]+g[1]+g[2])==0 && su_r>=l) Task_5=1;
					if(Task_5==1)
					{
						static uint16_t tim_3=0;
						tim_3++;
						if(tim_3>5)
						{
							if((g[0]+g[1]+g[2])==0 && su_r>=l)Task_4=1;
							if(Task_4==1)
							{
								static uint16_t tim_4=0;
								tim_4++;
								if(tim_4>=5)
								{
								stop();
								tim_2=0;
								tim_3=0;
								tim_4=0;
								Task_4=0;
								Task_5=0;
								Task_6=0;
								count_choose=1;
								task++;
								
								}		
							}
						}
					}
				}
			}
			
		}
}
void task_16(void)
{
	static uint8_t Task_2=0;
	if(Task_2==0) Motor_l(500),Motor_r(500);
	if(su_f>=5) Task_2=1;
    if(Task_2==1)
	{
	stop();
	static uint16_t tim_4=0;
	tim_4++;
	if(tim_4>=10)//stop
	{
	ServoRelease();
	static uint16_t tim_1=0;
	tim_1++;
	if(tim_1>=20)//release
	{
		
		static uint8_t Task_3=0;
		if(Task_3==0)Motor_l(-500), Motor_r(-500);
		static uint16_t tim_2=0;
	    tim_2++;
		if(tim_2>=20)//back
		{
			Task_3=1;
			stop();
			tim_4=0;
			tim_1=0;
			Task_2=0;
			tim_2=0;
			count_choose=1;
			Task_3=0;
			count++;
			task++;
			
			
		}	
	}
	}
	}
}
void task_17(void)
{
	static uint8_t Task_3=0;
	static uint8_t Task_5=0;
	static uint16_t tim_3=0;
	tim_3++;
	if(Task_5==0)Motor_l(PWM1),Motor_r(PWM2);
	if(tim_3>80)
	{
		if(count==1)
		{
			if((g[8]+g[7]+g[6])==0 && su_l>=l)Task_3=1;
			if(Task_3==1)
			{
				
				static uint16_t tim_4=0;
				tim_4++;
				if(tim_4>5)
				{
					static uint8_t Task_4=0;
					if((g[8]+g[7]+g[6])==0 && su_l>=l)Task_4=1;
					if(Task_4==1)
					{
						static uint16_t tim_2=0;
						tim_2++;
						if(tim_2>=5)
						{
							stop();
							tim_2=0;
							Task_3=0;
							Task_4=0;
							Task_5=0;
							tim_3=0;
							tim_4=0;
							count_choose=1;
							task++;
							
						}
					}
				}
				
			}
		}
		else if(count==2)
		{
			if((g[8]+g[7]+g[6])==0 && su_l>=l)Task_3=1;
			if(Task_3==1)
			{
				static uint16_t tim_4=0;
				tim_4++;
				if(tim_4>5)
				{
					stop();
					Task_3=0;
					Task_5=0;
					tim_3=0;
					tim_4=0;
					count_choose=1;
					task++;
				}
			}
		}
		else if(count==3)
		{
			if(su_f>=7)Task_3=1;
			if(Task_3==1)
			{
				static uint16_t Task_9=0;
				Motor_l(500),Motor_r(500);
				if(su_b==0)
				{
					static uint16_t tim_4=0;
					tim_4++;
					if(tim_4>10)
					{
						stop();
						Task_3=0;
						Task_5=0;
						Task_9=0;
						tim_3=0;
						tim_4=0;
						count_choose=1;
						task=100;
					}
				}
			}
		}
	}
}
void task_18(void)
{
	static uint8_t Task_1=0;
	if(Task_1==0)Motor_l(500+PID_out_1()),Motor_r(500-PID_out_1());
	if(su_f>=6) Task_1=1;
	if(Task_1==1)
	{
		stop();
		static uint16_t tim_4=0;
		tim_4++;
		if(tim_4>=10)//stop
		{
		ServoGrab();
		static uint16_t tim_1=0;
		tim_1++;
		if(tim_1>=20)//grab
		{
			ServoUp_1();
			static uint16_t tim_5=0;
			static uint8_t Task_3=0;
			tim_5++;
			if(tim_5>=20)//up
			{
			if(Task_3==0)Motor_l(-500), Motor_r(-500);
			static uint16_t tim_2=0;
			tim_2++;
			if(tim_2>=20)//back
			{
				Task_3=1;
				stop();
				tim_4=0;
				tim_1=0;
				Task_1=0;
				tim_5=0;
				tim_2=0;
				Task_3=0;
				count_choose=1;
				task++;
				
			
				
			}
			}
		}
		}
	}
}
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	
    if (htim->Instance == TIM7)
    {
//		if(a==1)
//		{
//			ServoUp_1();
//		}
//		else if(a==2)
//		{
//			ServoDown();
//		}
//		else if(a==3)
//		{
//			ServoUp_2();
//	    }
	
	if(model==1)
	{
        PID_out();
		PWM1=PWM0+ PID_out();
		PWM2=PWM0- PID_out();
		PID_out_1();
//		Motor_l(PWM1);
//		Motor_r(PWM2);
//		turn_right2();
		if(task==0)
		{
			task_1();////////////1
		}
		else if(task==1) turn_r();
		else if(task==2)
		{
			static uint16_t tim_3=0;
			tim_3++;
			if(tim_3>=10)//task
			{
				task_2();//////////2
			}
		}
		else if(task==3) turn_l();
		else if(task==4)
		{
			static uint16_t tim_3=0;
			if(count_choose==1) tim_3=0,count_choose++;
			tim_3++;
			if(tim_3>=10)//task
			{
				task_3();//////////////////3
				
			}
			
		}
		else if(task==5) turn_l();
		else if(task==6)
		{
			static uint16_t tim_3=0;
			if(count_choose==1) tim_3=0,count_choose++;
			tim_3++;
			if(tim_3>=10)//task
			{
				task_4();/////////////////4
				
			}
		}
		else if(task==7) turn_l();
		else if(task==8)
		{
			static uint16_t tim_3=0;
			if(count_choose==1) tim_3=0,count_choose++;
			tim_3++;
			if(tim_3>=10)//task
			{
				task_5();//////////////////5
				
			}
		}
		else if(task==9) turn_r();
		else if(task==10)
		{
			static uint16_t tim_3=0;
			if(count_choose==1) tim_3=0,count_choose++;
			tim_3++;
			if(tim_3>=10)//task
			{
				task_6();////////////////////6
				
			}
		}
		else if(task==11) turn_r();
		else if(task==12)
		{
			static uint16_t tim_3=0;
			if(count_choose==1) tim_3=0,count_choose++;
			tim_3++;
			if(tim_3>=10)//task
			{
				task_7();///////////////7
				
			}
		}
		else if(task==13) turn_l();
		else if(task==14)
		{
			static uint16_t tim_3=0;
			if(count_choose==1) tim_3=0,count_choose++;
			tim_3++;
			if(tim_3>=10)//task
			{
				task_8();///////////////////8
				
			}
		}
		else if(task==15) turn_l();
		else if(task==16)
		{
			static uint16_t tim_3=0;
			if(count_choose==1) tim_3=0,count_choose++;
			tim_3++;
			if(tim_3>=10)//task
			{
				task_9();/////////////////9
				
			}
		}
		else if(task==17) turn_r();
		else if(task==18)
		{
			static uint16_t tim_3=0;
			if(count_choose==1) tim_3=0,count_choose++;
			tim_3++;
			if(tim_3>=10)//task
			{
				task_10();/////////////////10
				
			}
		}
		else if(task==19) turn_r();
		else if(task==20)
		{
			static uint16_t tim_3=0;
			if(count_choose==1) tim_3=0,count_choose++;
			tim_3++;
			if(tim_3>=10)//task
			{
				task_11();//////////////11
				
			}
		}
		////////////////////////////////////////////////////////
		else if(task==21) 
		{
			static uint16_t tim_3=0;
			if(count_choose==1) tim_3=0,count_choose++;
			tim_3++;
			if(tim_3>=20)//task
			{
				task_12();//////////////////////12
				
			}
		}
		else if(task==22) turn_all();
		else if(task==23)
		{
			static uint16_t tim_3=0;
			if(count_choose==1) tim_3=0,count_choose++;
			tim_3++;
			if(tim_3>=10)//task
			{
				task_3();/////////////////13
				
			}
		}
		else if(task==24) turn_l();
		else if(task==25)
		{
			static uint16_t tim_3=0;
			if(count_choose==1) tim_3=0,count_choose++;
			tim_3++;
			if(tim_3>=10)//task
			{
				task_3();/////////////////14
				
			}
		}
		else if(task==26) turn_l();
		else if(task==27)
		{
			static uint16_t tim_3=0;
			if(count_choose==1) tim_3=0,count_choose++;
			tim_3++;
			if(tim_3>=10)//task
			{
				task_5();/////////////////15
				
			}
		}
		else if(task==28) turn_r();
//		{
//			static uint16_t tim_3=0;
//			if(count_choose==1) tim_3=0,count_choose++;
//			tim_3++;
//			if(tim_3>=10)
//			{
//				turn_r();
//			}
//		}
		else if(task==29)
		{
			static uint16_t tim_3=0;
			if(count_choose==1) tim_3=0,count_choose++;
			tim_3++;
			if(tim_3>=10)//task
			{
				task_4();/////////////////16
			}
		}
		else if(task==30) 
		{
			
			static uint16_t tim_3=0;
			if(count_choose==1) tim_3=0,count_choose++;
			tim_3++;
			if(tim_3>=30)//task
			{
				task_13();/////////////////17
				
			}
			
		}
		else if(task==31)
		{
			task++;
//			if(x_final<=25) turn_right2();
//			else if(25<x_final && x_final<=42)turn_right1();
//			else if(42<x_final && x_final<=112)task++;
//			else if(112<x_final && x_final<=125)turn_left1();
//			else if(125<x_final)turn_left2();
		}
		else if(task==32) 
		{
			static uint16_t tim_3=0;
			if(count_choose==1) tim_3=0,count_choose++;
			tim_3++;
			if(tim_3>=30)//task
			{
				task_14();/////////////////18
				
			}
			
		}
		else if(task==33) turn_l();
		else if(task==34) 
		{
			static uint16_t tim_3=0;
			if(count_choose==1) tim_3=0,count_choose++;
			tim_3++;
			if(tim_3>=30)//task
			{
				task_15();/////////////////19
				
			}
			
		}
		else if(task==35) turn_r();
		else if(task==36) 
		{
			static uint16_t tim_3=0;
			if(count_choose==1) tim_3=0,count_choose++;
			tim_3++;
			if(tim_3>=30)//task
			{
				task_16();/////////////////20
				
			}
			
		}
		else if(task==37) turn_r();
		else if(task==38) 
		{
			static uint16_t tim_3=0;
			if(count_choose==1) tim_3=0,count_choose++;
			tim_3++;
			if(tim_3>=30)//task
			{
				task_17();/////////////////21
				
			}
			
		}
		else if(task==39) turn_l();
		else if(task==40) 
		{
			static uint16_t tim_3=0;
			if(count_choose==1) tim_3=0,count_choose++;
			tim_3++;
			if(tim_3>=30)//task
			{
				task_18();/////////////////22
			}
			
		}
		else if(task==41) turn_l();
		else if(task==42) 
		{
			task=4,servo_down++,choose++;
		}
		else 
		{
		 stop();
		}

	}
	else 
	{
	  stop();
	}
		
    }
	
}
//		sprintf(uart_tx,"%d %d %d %d %d %d %d %d %d %d %d %d\n",g[0],g[1],g[2],g[3],g[4],g[5],g[6],g[7],g[8],g[9],g[10],g[11]);
//		HAL_UART_Transmit(&huart3,(uint8_t *)uart_tx,strlen(uart_tx),50);
