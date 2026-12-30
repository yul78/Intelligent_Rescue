# Intelligent Rescue 主控固件

主控采用 STM32F407VGT6（LQFP100），通过 STM32 HAL 配置双路直流电机、两组编码器、大小舵机、OLED、IMU963、四个按键和三路串口。

- 用 STM32CubeMX 打开 [Intelligent_Rescue.ioc](Intelligent_Rescue.ioc) 查看引脚和时钟树。工程记录的版本为 CubeMX 6.18.0、STM32Cube FW_F4 V1.28.3。
- 用 Keil µVision 打开 [Intelligent_Rescue.uvprojx](MDK-ARM/Intelligent_Rescue.uvprojx) 编译工程。
- [main.h](Core/Inc/main.h) 定义引脚宏。每个别名对应 `_GPIO_Port` 和 `_Pin` 两个宏，例如 `KEY1_GPIO_Port` 和 `KEY1_Pin`。

## 上电测试

[main.c](Core/Src/main.c) 默认运行 OLED 测试。连接 H1 上的 128×64 OLED 后上电，画面约每 100 ms 更新一次。无需连接电机或舵机，测试期间 PWM 和编码器均不启动。

```text
F407        12s
KEY  0  1  0  0
X  +12  Y   -8
Z +999 mg IMU OK
```

- 第一行显示上电秒数。第二行从左到右对应 KEY1～KEY4，按住为 1，松开为 0。
- 后两行显示 IMU963RA 的三轴加速度，1000 mg 等于 1 g。翻转板子可检查各轴响应。测试直接读取加速度，跳过姿态校准。
- 未连接 IMU 或读取失败时显示 `IMU963RA OFFLINE`，程序自动重试。OLED 通信失败时也会重试初始化。若一直黑屏，检查 H1 的 SDA（PB1）、SCL（PC5）、电源和 7 位地址 `0x3C`。

接入正式控制算法时，移除主循环中的 `RunDisplayTest()`，避免测试代码占用总线和按键扫描时间。

## BSP 调用指南

在所有 `MX_*_Init()` 完成后使用下列接口。初始化、校准和软件 I²C 均为同步调用，放在主循环或任务中执行。同一总线由一个调用者访问，避免在中断中抢占正在进行的传输。

### IMU963RA

[bsp_imu963.h](UserCode/BSP/bsp_imu963.h) 提供两种用法。只要加速度和角速度时，初始化后调用 `BSP_IMU963_ReadMotion(&motion)`，无需校准或启动姿态解算。需要角度时可按下面的方式调用。

```c
#include "bsp_imu963.h"

static BSP_IMU963_Motion motion;
static BSP_IMU963_Angles angles;

/* 上电时调用一次，校准期间保持静止约 1.5 秒。 */
bool Motion_Init(void)
{
    return BSP_IMU963_Init() && BSP_IMU963_Calibrate();
}

/* 初始化成功后约每 5 ms 调用一次，传入实际间隔（秒）。 */
bool Motion_Step(float dt_s)
{
    if (!BSP_IMU963_Update(dt_s, &motion)) return false;
    return BSP_IMU963_GetAngles(&angles);
}
```

- 初始化依次探测 7 位地址 `0x6B`、`0x6A`，并配置磁力计。默认量程为 ±8 g、±2000 °/s 和 ±8 G。接线或自检失败时返回 `false`。
- `Update` 一次读取六轴数据并更新 Fusion。可传入 `NULL` 跳过采样结果拷贝。返回的 `accel_g`、`gyro_dps` 是传感器坐标系下的换算值，未应用姿态算法的零偏补偿。
- Fusion 初始收敛期间或最近一次更新失败时，`GetAngles` 返回 `false`。角度单位为度。沿用原库的六轴融合，yaw 是相对航向，随时间可能漂移。Z 轴比例系数沿用原值 `0.9861f`，可在 [姿态参数](UserCode/BSP/imu963/imu963ra_attitude.h) 中按实测调整。
- `BSP_IMU963_ReadMag(&mag)` 单独读取三轴磁场，`mag` 类型为 `BSP_IMU963_Vector`，单位为高斯。无新数据或通信失败时返回 `false`。

### OLED

[bsp_oled.h](UserCode/BSP/bsp_oled.h) 使用 128×64 屏幕，默认 7 位地址为 `0x3C`。坐标单位为像素，原点在左上角。清屏和绘制只修改显存，刷新才发送到屏幕。

```c
#include "bsp_oled.h"

bool Display_Init(void)
{
    if (!BSP_OLED_Init()) return false;
    BSP_OLED_Clear();
    BSP_OLED_DrawText(0, 0, "IMU963RA");
    BSP_OLED_DrawNumber(0, 16, 208);
    return BSP_OLED_RefreshArea(0, 0, 64, 32);
}
```

整屏刷新用 `BSP_OLED_Refresh()`，需传输 1024 字节显存及控制命令。控制循环运行时优先分批刷新小区域，避免阻塞采样。更新变长数字时先清除旧显示区域。原库的图形、字模和格式化输出见 [OLED.h](UserCode/BSP/OLED/OLED.h)。

### 执行器和按键

| 头文件 | 调用方式 |
| --- | --- |
| [bsp_motor.h](UserCode/BSP/bsp_motor.h) | `BSP_Motor_Init()` 启动编码器和零占空比 PWM。`BSP_Motor_SetDuty(BSP_MOTOR_A, 250)` 输出正向 25%，负值反向，限幅 ±1000。AT8236 双输入低电平时滑行，`BSP_Motor_Stop()` 使用此状态。[驱动真值表](https://xonstorage.blob.core.windows.net/pdf/zhongkewei_at8236_apr22_xonlink.pdf#page=5) |
| [编码器](UserCode/BSP/bsp_motor.h) | `BSP_Motor_ReadDelta(BSP_ENCODER_1)` 返回相对于上次读取的有符号计数差。每路只由一个任务读取，两次读取间位移不超过 32767 个计数。 |
| [bsp_servo.h](UserCode/BSP/bsp_servo.h) | `BSP_Servo_Init()` 后默认无脉冲。`BSP_Servo_SetPulseUs(BSP_SERVO_SMALL, 1500)` 按微秒设置脉宽，超出 1000～2000 时拒绝修改。`BSP_Servo_Disable()` 停止输出脉冲。 |
| [bsp_key.h](UserCode/BSP/bsp_key.h) | 每 1～5 ms 调用 `BSP_Key_Update()`。稳定 20 ms 后，`BSP_Key_IsPressed(BSP_KEY_1)` 返回按下状态，`BSP_Key_TakePress(BSP_KEY_1)` 读取并清除一次按下事件。 |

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
