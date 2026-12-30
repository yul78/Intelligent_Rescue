#include "bsp_servo.h"
#include "tim.h"

/* TIM9 counts at 1 MHz. CCR = 0 suppresses pulses. */
static void write_pulse(BSP_Servo servo, uint16_t us)
{
    if (servo == BSP_SERVO_SMALL) __HAL_TIM_SET_COMPARE(&htim9, TIM_CHANNEL_1, us);
    if (servo == BSP_SERVO_BIG) __HAL_TIM_SET_COMPARE(&htim9, TIM_CHANNEL_2, us);
}

bool BSP_Servo_Init(void)
{
    BSP_Servo_Disable(BSP_SERVO_SMALL);
    BSP_Servo_Disable(BSP_SERVO_BIG);
    return HAL_TIM_PWM_Start(&htim9, TIM_CHANNEL_1) == HAL_OK &&
           HAL_TIM_PWM_Start(&htim9, TIM_CHANNEL_2) == HAL_OK;
}

bool BSP_Servo_SetPulseUs(BSP_Servo servo, uint16_t us)
{
    if (servo != BSP_SERVO_SMALL && servo != BSP_SERVO_BIG) return false;
    if (us < 1000U || us > 2000U) return false;
    write_pulse(servo, us);
    return true;
}

void BSP_Servo_Disable(BSP_Servo servo)
{
    write_pulse(servo, 0U);
}
