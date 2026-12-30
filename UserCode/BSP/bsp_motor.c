#include "bsp_motor.h"
#include "tim.h"

static uint16_t previous[2];

void BSP_Motor_SetDuty(BSP_Motor motor, int32_t duty)
{
    uint32_t in1, in2, ticks;
    if (motor != BSP_MOTOR_A && motor != BSP_MOTOR_B) return;

    in1 = (motor == BSP_MOTOR_A) ? TIM_CHANNEL_1 : TIM_CHANNEL_3;
    in2 = (motor == BSP_MOTOR_A) ? TIM_CHANNEL_2 : TIM_CHANNEL_4;
    if (duty > 1000) duty = 1000;
    if (duty < -1000) duty = -1000;
    ticks = (__HAL_TIM_GET_AUTORELOAD(&htim5) + 1U)
          * (uint32_t)(duty < 0 ? -duty : duty) / 1000U;

    /* Clear the opposite input first, even when reversing direction. */
    __HAL_TIM_SET_COMPARE(&htim5, duty < 0 ? in1 : in2, 0U);
    __HAL_TIM_SET_COMPARE(&htim5, duty < 0 ? in2 : in1, ticks);
}

void BSP_Motor_Stop(BSP_Motor motor)
{
    BSP_Motor_SetDuty(motor, 0);
}

bool BSP_Motor_Init(void)
{
    BSP_Motor_Stop(BSP_MOTOR_A);
    BSP_Motor_Stop(BSP_MOTOR_B);
    if (HAL_TIM_Encoder_Start(&htim3, TIM_CHANNEL_ALL) != HAL_OK ||
        HAL_TIM_Encoder_Start(&htim1, TIM_CHANNEL_ALL) != HAL_OK) return false;

    previous[BSP_ENCODER_1] = (uint16_t)__HAL_TIM_GET_COUNTER(&htim3);
    previous[BSP_ENCODER_2] = (uint16_t)__HAL_TIM_GET_COUNTER(&htim1);
    return HAL_TIM_PWM_Start(&htim5, TIM_CHANNEL_1) == HAL_OK &&
           HAL_TIM_PWM_Start(&htim5, TIM_CHANNEL_2) == HAL_OK &&
           HAL_TIM_PWM_Start(&htim5, TIM_CHANNEL_3) == HAL_OK &&
           HAL_TIM_PWM_Start(&htim5, TIM_CHANNEL_4) == HAL_OK;
}

int16_t BSP_Motor_ReadDelta(BSP_Encoder encoder)
{
    uint16_t now, delta;
    if (encoder != BSP_ENCODER_1 && encoder != BSP_ENCODER_2) return 0;
    now = (uint16_t)(encoder == BSP_ENCODER_1 ? __HAL_TIM_GET_COUNTER(&htim3)
                                              : __HAL_TIM_GET_COUNTER(&htim1));
    delta = (uint16_t)(now - previous[encoder]);
    previous[encoder] = now;
    return (int16_t)(delta < 32768U ? (int32_t)delta : (int32_t)delta - 65536);
}
