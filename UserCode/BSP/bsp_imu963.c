#include "bsp_imu963.h"
#include "imu963/zf_device_imu963ra.h"
#include "imu963/imu963ra_attitude.h"
#include <math.h>

static bool initialized;
static bool calibrated;
static bool valid_update;

static void copy_motion(BSP_IMU963_Motion *motion)
{
    motion->accel_g.x = imu963ra_acc_transition(imu963ra_acc_x);
    motion->accel_g.y = imu963ra_acc_transition(imu963ra_acc_y);
    motion->accel_g.z = imu963ra_acc_transition(imu963ra_acc_z);
    motion->gyro_dps.x = imu963ra_gyro_transition(imu963ra_gyro_x);
    motion->gyro_dps.y = imu963ra_gyro_transition(imu963ra_gyro_y);
    motion->gyro_dps.z = imu963ra_gyro_transition(imu963ra_gyro_z);
}

bool BSP_IMU963_Init(void)
{
    calibrated = false;
    valid_update = false;
    initialized = imu963ra_init() == IMU963RA_INIT_OK;
    return initialized;
}

bool BSP_IMU963_ReadMotion(BSP_IMU963_Motion *motion)
{
    if (!initialized || !motion || !imu963ra_get_acc_gyro()) return false;
    copy_motion(motion);
    return true;
}

bool BSP_IMU963_ReadMag(BSP_IMU963_Vector *gauss)
{
    if (!initialized || !gauss || !imu963ra_get_mag()) return false;
    gauss->x = imu963ra_mag_transition(imu963ra_mag_x);
    gauss->y = imu963ra_mag_transition(imu963ra_mag_y);
    gauss->z = imu963ra_mag_transition(imu963ra_mag_z);
    return true;
}

bool BSP_IMU963_Calibrate(void)
{
    valid_update = false;
    calibrated = initialized && imu963ra_attitude_init(IMU963RA_ATTITUDE_DEFAULT_SAMPLE_RATE_HZ);
    return calibrated;
}

bool BSP_IMU963_Update(float dt_s, BSP_IMU963_Motion *motion)
{
    valid_update = calibrated && isfinite(dt_s) && dt_s > 0.0f &&
                   imu963ra_attitude_update_with_delta_time(dt_s);
    if (valid_update && motion) copy_motion(motion);
    return valid_update;
}

bool BSP_IMU963_GetAngles(BSP_IMU963_Angles *angles)
{
    imu963ra_attitude_angle_struct value;
    if (!angles || !valid_update || !imu963ra_attitude_is_ready()) return false;
    imu963ra_attitude_get_euler(&value);
    angles->roll = value.roll;
    angles->pitch = value.pitch;
    angles->yaw = value.yaw;
    return true;
}
