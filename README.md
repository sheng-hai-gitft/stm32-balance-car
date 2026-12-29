# stm32-balance-car

基于 **STM32F103C8T6 + HAL 库 + FreeRTOS** 的两轮平衡车工程，包含平衡车主工程与配套的 PID 调参板工程。

## 工程目录

| 目录 | 说明 |
| --- | --- |
| `balance_car/` | 平衡车主工程：姿态采集、编码器测速、直立/速度/转向 PID、电机驱动 |
| `controller/` | PID 调参板工程：OLED 显示参数、旋钮/按键调参、电位器采集，串口向下位机下发参数 |

## 主函数源码

- [平衡车主工程 `main.c`](https://github.com/sheng-hai-gitft/stm32-balance-car/blob/main/balance_car/Core/Src/main.c)
- [控制器 `main.c`](https://github.com/sheng-hai-gitft/stm32-balance-car/blob/main/controller/Core/Src/main.c)

## 硬件平台

- 主控：STM32F103C8T6（LQFP48，72 MHz）
- 开发环境：STM32CubeIDE（GCC 工具链）
- 实时系统：FreeRTOS（CMSIS-RTOS V2）

## 器材清单

整车器材明细见 [BOM.md](./BOM.md)，含主控板、R21 平衡小车底盘、DC-DC 降压模块、12V 电源模块、HC-05 蓝牙模块与电机驱动板。

## balance_car 平衡车主工程

### 外设分配

| 外设 | 用途 |
| --- | --- |
| I2C1 | 读取 ICM20602 / MPU6050 加速度计与陀螺仪 |
| TIM2 | 电机 PWM 输出（双通道） |
| TIM3 / TIM4 | 左右轮编码器测速 |
| USART1（DMA） | 蓝牙/串口通信，9600 8N1 |
| DWT | 控制周期高精度计时 |

### 任务划分

- `defaultTask`：姿态解算、互补滤波、直立环 PID 计算
- `Task02`：串口接收蓝牙调参帧，更新 PID 参数与目标角度/转向
- `Task03`：电机平衡输出，编码器速度环闭环

### 控制思路

- 姿态角由加速度计与陀螺仪经互补滤波融合得到；
- 直立环根据姿态角偏差与角速度输出基础驱动量；
- 编码器速度环闭环修正漂移，串级结构输出到左右电机；
- 串口支持在线调参（Kp / Ki / Kd）与目标角度、转向角下发。

## controller PID 调参板工程

### 外设分配

| 外设 | 用途 |
| --- | --- |
| I2C2 | SSD1306 128×64 OLED 显示 |
| TIM2 | 旋转编码器（旋钮增减参数） |
| ADC1 / ADC2 | 电位器采样（目标角度、转向） |
| USART1（DMA） | 串口向平衡车下发参数 |
| GPIO（PA2/PA3/PA4） | 按键：上移、下移、确认发送 |

### 功能

- OLED 分页显示 Kp / Kd / Ki，箭头指示当前选中项；
- 旋钮增减当前选中参数，按键切换选项并发送；
- ADC 读取两路电位器，换算为目标角度与转向角；
- 通过定长数据帧把参数发给平衡车主工程，并回显收到的目标值。

## 串口通信协议

定长 24 字节，帧头 `0xAA 0x1B`，DMA 接收。

### 调参板 → 平衡车

| 帧类型 | 标识 | 载荷 |
| --- | --- | --- |
| 参数帧 | `0x01` | Kp(2) / Kd(2) / Ki(2) |
| 角度帧 | `0x02` | 目标角度(4) / 转向角(4) |

### 平衡车 → 调参板

平衡车在调参模式下回显当前接收到的 Kp / Kd / Ki，便于上位机核对。

## 目录结构

```
stm32-balance-car/
├── balance_car/            # 平衡车主工程
│   ├── Core/              # 用户代码（Inc / Src / Startup）
│   ├── Drivers/            # STM32 HAL 库 + CMSIS
│   ├── Middlewares/         # FreeRTOS
│   ├── balance_car.ioc     # CubeMX 配置
│   └── STM32F103C8TX_FLASH.ld
├── controller/             # PID 调参板工程
│   ├── Core/
│   ├── Drivers/
│   ├── Middlewares/
│   ├── pid.ioc
│   └── STM32F103C8TX_FLASH.ld
├── BOM.md                  # 器材清单
└── README.md
```

## 编译说明

1. 用 STM32CubeIDE 分别导入 `balance_car/`、`controller/` 两个工程；
2. 保持 `Drivers/`、`Middlewares/` 目录与 CubeMX 生成结构一致，直接编译下载即可；
3. 仓库已通过 `.gitignore` 排除 `Debug/` 及 `.o/.elf/.map` 等编译中间产物。
