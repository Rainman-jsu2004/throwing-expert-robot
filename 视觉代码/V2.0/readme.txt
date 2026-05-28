操作说明：
	openmvide 
		打开 capture_high_duty_cycle.py 采集占空比大于50%的图像特征点
		打开 capture_low_duty_cycle.py 采集占空比小于50%的图像特征点	

		调节颜色追踪功能的颜色阈值
		
如何切换功能，通过串口发送字符1， 2来切换功能 （这些切换操作写在小车的主控stm32中）
	字符1 ： 颜色追踪模式
	字符2 ： 波形图识别模式
	

上电自动运行，需要将ronghe.py 写入openmv
	
	
	