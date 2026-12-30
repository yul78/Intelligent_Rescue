#ifndef BSP_IMU963_H
#define BSP_IMU963_H

#include <stdbool.h>

typedef struct { float x, y, z; } BSP_IMU963_Vector;
typedef struct {
    BSP_IMU963_Vector accel_g;
    BSP_IMU963_Vector gyro_dps;
} BSP_IMU963_Motion;
typedef struct { float roll, pitch, yaw; } BSP_IMU963_Angles;

/* Single caller. Init only sets up the sensors. */
bool BSP_IMU963_Init(void);
bool BSP_IMU963_ReadMotion(BSP_IMU963_Motion *motion);
bool BSP_IMU963_ReadMag(BSP_IMU963_Vector *gauss);

/* Optional Fusion path. Keep still during blocking calibration. */
bool BSP_IMU963_Calibrate(void);
/* Pass elapsed seconds. Optional motion receives the same uncorrected sample. */
bool BSP_IMU963_Update(float dt_s, BSP_IMU963_Motion *motion);
/* Degrees. Returns false until Fusion has settled. Yaw is relative. */
bool BSP_IMU963_GetAngles(BSP_IMU963_Angles *angles);

#endif
