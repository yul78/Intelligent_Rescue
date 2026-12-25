/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define MOTOR_A_IN1_Pin GPIO_PIN_0
#define MOTOR_A_IN1_GPIO_Port GPIOA
#define MOTOR_A_IN2_Pin GPIO_PIN_1
#define MOTOR_A_IN2_GPIO_Port GPIOA
#define MOTOR_B_IN1_Pin GPIO_PIN_2
#define MOTOR_B_IN1_GPIO_Port GPIOA
#define MOTOR_B_IN2_Pin GPIO_PIN_3
#define MOTOR_B_IN2_GPIO_Port GPIOA
#define MOTOR_ENC1_A_Pin GPIO_PIN_6
#define MOTOR_ENC1_A_GPIO_Port GPIOA
#define MOTOR_ENC1_B_Pin GPIO_PIN_7
#define MOTOR_ENC1_B_GPIO_Port GPIOA
#define MOTOR_ENC2_A_Pin GPIO_PIN_9
#define MOTOR_ENC2_A_GPIO_Port GPIOE
#define MOTOR_ENC2_B_Pin GPIO_PIN_11
#define MOTOR_ENC2_B_GPIO_Port GPIOE
#define SERVO_SMALL_PWM_Pin GPIO_PIN_5
#define SERVO_SMALL_PWM_GPIO_Port GPIOE
#define SERVO_BIG_PWM_Pin GPIO_PIN_6
#define SERVO_BIG_PWM_GPIO_Port GPIOE
#define U3_USART1_TX_Pin GPIO_PIN_6
#define U3_USART1_TX_GPIO_Port GPIOB
#define U3_USART1_RX_Pin GPIO_PIN_7
#define U3_USART1_RX_GPIO_Port GPIOB
#define BT_USART2_TX_Pin GPIO_PIN_5
#define BT_USART2_TX_GPIO_Port GPIOD
#define BT_USART2_RX_Pin GPIO_PIN_6
#define BT_USART2_RX_GPIO_Port GPIOD
#define U4_USART3_TX_Pin GPIO_PIN_10
#define U4_USART3_TX_GPIO_Port GPIOB
#define U4_USART3_RX_Pin GPIO_PIN_11
#define U4_USART3_RX_GPIO_Port GPIOB
#define KEY1_Pin GPIO_PIN_2
#define KEY1_GPIO_Port GPIOD
#define KEY2_Pin GPIO_PIN_10
#define KEY2_GPIO_Port GPIOC
#define KEY3_Pin GPIO_PIN_4
#define KEY3_GPIO_Port GPIOE
#define KEY4_Pin GPIO_PIN_2
#define KEY4_GPIO_Port GPIOE
#define IMU_SCL_Pin GPIO_PIN_8
#define IMU_SCL_GPIO_Port GPIOC
#define IMU_SDA_Pin GPIO_PIN_3
#define IMU_SDA_GPIO_Port GPIOD
#define OLED_SCL_Pin GPIO_PIN_5
#define OLED_SCL_GPIO_Port GPIOC
#define OLED_SDA_Pin GPIO_PIN_1
#define OLED_SDA_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
