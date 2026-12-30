#ifndef BSP_MOTOR_H
#define BSP_MOTOR_H

#include <stdbool.h>
#include <stdint.h>

typedef enum { BSP_MOTOR_A, BSP_MOTOR_B } BSP_Motor;
typedef enum { BSP_ENCODER_1, BSP_ENCODER_2 } BSP_Encoder;

/* Call once after MX_TIM1/3/5_Init. No drive until SetDuty. */
bool BSP_Motor_Init(void);
/* Signed duty in permille. Saturates to [-1000, 1000]. */
void BSP_Motor_SetDuty(BSP_Motor motor, int32_t duty);
void BSP_Motor_Stop(BSP_Motor motor);
/* One consumer per encoder. Read before movement exceeds 32767 counts. */
int16_t BSP_Motor_ReadDelta(BSP_Encoder encoder);

#endif
