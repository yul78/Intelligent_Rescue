# Intelligent Rescue 主控固件

主控采用 STM32F407VGT6（LQFP100），通过 STM32 HAL 配置双路直流电机、两组编码器、大小舵机、OLED、IMU963、四个按键和三路串口。

- 用 STM32CubeMX 打开 [Intelligent_Rescue.ioc](Intelligent_Rescue.ioc) 查看引脚和时钟树。工程记录的版本为 CubeMX 6.18.0、STM32Cube FW_F4 V1.28.3。
- 用 Keil µVision 打开 [Intelligent_Rescue.uvprojx](MDK-ARM/Intelligent_Rescue.uvprojx) 编译工程。
- [main.h](Core/Inc/main.h) 定义引脚宏。每个别名对应 `_GPIO_Port` 和 `_Pin` 两个宏，例如 `KEY1_GPIO_Port` 和 `KEY1_Pin`。

**当前运行状态**：上电后，[main.c](Core/Src/main.c) 初始化 GPIO、定时器和串口。程序尚未启动 PWM 或编码器计数，也未实现 OLED、IMU963 的软件 I²C 通信。下表中的 PWM 频率为通道启动后的配置值。

## 引脚分配

表中位号对应主控板原理图，接口脚号从 1 开始。串口 TX、RX 均以主控为参照。

### 电机和编码器 · U13

| U13 脚号 | MCU 引脚 | CubeMX 别名 | 定时器通道 | 用途 |
| --- | --- | --- | --- | --- |
| 1 | PE11 | `MOTOR_ENC2_B` | TIM1_CH2 | 编码器 2 B 相 |
| 2 | PE9 | `MOTOR_ENC2_A` | TIM1_CH1 | 编码器 2 A 相 |
| 3 | PA7 | `MOTOR_ENC1_B` | TIM3_CH2 | 编码器 1 B 相 |
| 4 | PA6 | `MOTOR_ENC1_A` | TIM3_CH1 | 编码器 1 A 相 |
| 5 | PA3 | `MOTOR_B_IN2` | TIM5_CH4 | 电机 B 输入 2 |
| 6 | PA2 | `MOTOR_B_IN1` | TIM5_CH3 | 电机 B 输入 1 |
| 7 | PA1 | `MOTOR_A_IN2` | TIM5_CH2 | 电机 A 输入 2 |
| 8 | PA0 | `MOTOR_A_IN1` | TIM5_CH1 | 电机 A 输入 1 |

### 舵机 · U5、U6

| 接口 | MCU 引脚 | CubeMX 别名 | 定时器通道 | 用途 |
| --- | --- | --- | --- | --- |
| U5 第 1 脚 | PE6 | `SERVO_BIG_PWM` | TIM9_CH2 | 大舵机 |
| U6 第 1 脚 | PE5 | `SERVO_SMALL_PWM` | TIM9_CH1 | 小舵机 |

两个接口的第 2 脚均为 5 V，第 3 脚均为 GND。

### OLED 和 IMU963 · H1、H2

| 接口 | MCU 引脚 | CubeMX 别名 | 信号 |
| --- | --- | --- | --- |
| H1 第 1 脚 | PB1 | `OLED_SDA` | OLED 数据 |
| H1 第 2 脚 | PC5 | `OLED_SCL` | OLED 时钟 |
| H2 第 5 脚 | PD3 | `IMU_SDA` | IMU963 数据 |
| H2 第 6 脚 | PC8 | `IMU_SCL` | IMU963 时钟 |

两组独立的软件 I²C 均使用开漏输出、内部上拉和高速 GPIO。初始化时写高以释放总线。GPIO 速度设置不决定 I²C 时钟频率，实际时序由软件驱动控制。接入模块时需核对总线的外部上拉。

### 按键

| MCU 引脚 | CubeMX 别名 | 外部上拉 |
| --- | --- | --- |
| PD2 | `KEY1` | R1 |
| PC10 | `KEY2` | R2 |
| PE4 | `KEY3` | R3 |
| PE2 | `KEY4` | R4 |

四路均为普通 GPIO 输入，板上各有 10 kΩ 电阻上拉至 3.3 V，内部上下拉关闭。松开时为高电平，按下时为低电平。读取示例见下方，GPIO 初始化见 [gpio.c](Core/Src/gpio.c)。

```c
if (HAL_GPIO_ReadPin(KEY1_GPIO_Port, KEY1_Pin) == GPIO_PIN_RESET) {
    /* KEY1 按下 */
}
```

### 串口 · U2、U3、U4

| 接口 | 外设 | 第 3 脚 · MCU 接收 | 第 4 脚 · MCU 发送 | 第 1 脚供电 |
| --- | --- | --- | --- | --- |
| U2 蓝牙 | USART2 | PD6 · `BT_USART2_RX` | PD5 · `BT_USART2_TX` | 5 V |
| U3 | USART1 | PB7 · `U3_USART1_RX` | PB6 · `U3_USART1_TX` | 5 V |
| U4 | USART3 | PB11 · `U4_USART3_RX` | PB10 · `U4_USART3_TX` | 3.3 V |

三个接口的第 2 脚均为 GND。U2 的原理图网络名采用蓝牙模块视角，`BL_TX` 接 PD6，`BL_RX` 接 PD5。供电电压与串口信号电平需分别核对。

[usart.c](Core/Src/usart.c) 将三路串口配置为异步双向通信，均为 **115200 bit/s、8N1**（8 位数据、无校验、1 位停止位），无硬件流控，16 倍过采样。

## 时钟与定时器

系统使用 16 MHz HSI 经 PLL 倍频，SYSCLK 和 HCLK 均为 168 MHz。APB1、APB2 均为 42 MHz，对应定时器时钟均为 84 MHz。CubeMX 为 HSE 预留 PH0、PH1，当前 PLL 输入源为 HSI。PA13、PA14 分别用于 SWDIO、SWCLK 调试。

| 定时器 | 模式 | PSC | ARR | 配置效果 |
| --- | --- | ---: | ---: | --- |
| TIM1 | 编码器 TI1 | 0 | 65535 | 编码器 2，16 位计数 |
| TIM3 | 编码器 TI1 | 0 | 65535 | 编码器 1，16 位计数 |
| TIM5 | PWM 模式 1 | 1 | 8399 | 4 路电机 PWM，5 kHz |
| TIM9 | PWM 模式 1 | 83 | 19999 | 2 路舵机 PWM，50 Hz |

PWM 频率按 `84 MHz / (PSC + 1) / (ARR + 1)` 计算。两组 PWM 均为高电平有效，初始比较值为 0。TIM9 每计数一次为 1 µs，例如比较值 1500 对应 1.5 ms 高电平。舵机行程需按实际型号标定。

两个编码器均使用 `TIM_ENCODERMODE_TI1`，输入滤波值为 0。计算转速时应按实际计数倍率换算，并处理 16 位计数器回绕。通道配置见 [tim.c](Core/Src/tim.c)。
