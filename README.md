# 机掷专家 — 全球校园算法精英与人工智能大赛参赛代码

> **TEAM370029 | 南京集域科技**

基于 STM32F429 + STM32F103 双 MCU 架构，搭配 OpenMV 视觉模块的自主抓取与投掷机器人。

---

## 项目结构

```
├── 小车代码/                    # 底盘控制 (STM32F429IGT6)
│   ├── V1.0/huoxian/            # 初版：基础运动 + PID 控制
│   ├── V1.1/huoxian/            # 迭代：灰度循迹 + 任务状态机
│   │   ├── App/                 # 应用层：control, pid, task, track
│   │   ├── Bsp/                 # 板级支持：motor, gray(灰度), servo, mpu6500, openmv
│   │   ├── Core/                # HAL 库配置 + main 函数
│   │   └── MDK-ARM/             # Keil MDK 工程文件 (.uvprojx)
│   └── V2.0/huoxian/            # 进一步迭代版本
├── 抛投代码/                    # 投掷机构控制 (STM32F103RET6)
│   └── V1.0/paotou/
│       ├── Applications/        # 任务层：自动/受控/循迹/状态机
│       ├── Devices/             # 设备层：电机、灰度、超声、LED
│       ├── Peripherals/         # MCU 外设：GPIO、UART、Timer、DMA
│       ├── System/              # 系统层：时钟配置、中断处理
│       └── Keil/                # Keil MDK 工程文件
├── 视觉代码/                    # OpenMV 视觉识别 (MicroPython)
│   ├── V1.0/                    # 基础示例
│   └── V2.0/                    # 颜色追踪 + 波形识别 + 融合模式
├── DIGIX2024_源代码/             # 大赛最终提交源代码
│   ├── first_1/                 # STM32F429 主控 (含 OLED 显示)
│   └── send/                    # STM32F103 通信模块
├── 教材及PPT/                   # 机器人系统设计教程资料
│   └── PPT/                     # 8 章教学课件
└── 参考资料/                    # 芯片数据手册、驱动文档、调试图片
```

## 关键技术

| 模块 | 技术要点 |
|------|----------|
| **底盘控制** | STM32F429, PID 速度闭环, 全向移动底盘 |
| **灰度循迹** | 9 路灰度传感器, 交叉口/路口检测, 路径规划 |
| **投掷机构** | STM32F103, 自动运行 / 上位机受控 双模式 |
| **视觉识别** | OpenMV, 颜色追踪 (红/蓝/绿), PWM 波形占空比识别 |
| **通信协议** | UART 串口通信, OpenMV ↔ STM32 数据交互 |
| **任务调度** | 多任务状态机: 抓取 → 运输 → 投掷 → 返回 |
| **传感器** | MPU6500 六轴陀螺仪, 超声波测距, 灰度传感器阵列 |

## 开发环境

- **MCU**: STM32F429IGT6 (底盘), STM32F103RET6 (抛投)
- **IDE**: Keil MDK-ARM V5
- **视觉**: OpenMV IDE
- **调试**: J-Link / ST-Link
- **配置**: STM32CubeMX (.ioc 文件)

## 版权

© 2024 Nanjing JIYU Technology Co.,Ltd. All rights reserved.
