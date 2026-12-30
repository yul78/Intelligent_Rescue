#ifndef BSP_SERVO_H
#define BSP_SERVO_H

#include <stdbool.h>
#include <stdint.h>

typedef enum { BSP_SERVO_SMALL, BSP_SERVO_BIG } BSP_Servo;

bool BSP_Servo_Init(void);
/* Reject pulses outside 1000..2000 us without changing the current output. */
bool BSP_Servo_SetPulseUs(BSP_Servo servo, uint16_t us);
void BSP_Servo_Disable(BSP_Servo servo);

#endif
