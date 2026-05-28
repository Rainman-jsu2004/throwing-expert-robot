工程结构：

```md
  /Applications           # 应用，高层逻辑，
  ├── main.c                  
  │      ...
  /Devices                # 设备，能叫的上名字的模块，模块的逻辑
  ├── device.c            
  ├── gray.c               
  │      ...
  /Peripherals            # MCU外设的初始化和配置，外设中断的逻辑
  ├── peripheral.c             
  ├── gpio.c
  ├── uart.c
  │      ...
  /System                 # 系统级功能，内核中断处理、系统时钟修改、延时功能配置
  ├── system.c 
  ├── stm32f1xx_it.c 
  │      ...
  /Hal_lib                # 外设库
  ├── stm32f1xx_hal.c 
  │      ...
```

修改信息：
- 2022/4/15   补充版权信息和注释



