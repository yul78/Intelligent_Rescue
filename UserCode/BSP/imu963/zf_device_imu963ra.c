/*********************************************************************************************************************
* MSPM0G3507 Opensource Library ???MSPM0G3507 ??????????????????SDK ??????????????
* Copyright (c) 2022 SEEKFREE ??????
*
* ?????? MSPM0G3507 ???????????
*
* MSPM0G3507 ????? ????????* ???????????????????????GPL??NU General Public License??? GNU?????????????????* ??GPL ???3?????GPL3.0??????????????????????????????????????
*
* ??????????????????????????????????????????
* ???????????????????????????????
* ???????????GPL
*
* ??????????????????????????GPL ?????* ????????????<https://www.gnu.org/licenses/>
*
* ????????* ????????? GPL3.0 ??????????? ?????????????????* ???????????? libraries/doc ????????GPL3_permission_statement.txt ?????* ????????? libraries ?????? ???????????LICENSE ???
* ?????????????????? ??????????????????????????????????????*
* ??????          zf_device_imu963ra
* ??????          ???????????????
* ??????          ??? libraries/doc ?????? version ??? ??????
* ???????         MDK 5.37
* ??????          MSPM0G3507
* ??????          https://seekfree.taobao.com/
*
* ??????
* ???              ????               ???
* 2025-06-1        SeekFree            first version
********************************************************************************************************************/
/*********************************************************************************************************************
* ????????*                   ------------------------------------
*                   ??????            ????????*
*                   SCL/SPC             ??? zf_device_imu963ra.h ??IMU963RA_SPC_PIN ?????*                   SDA/DSI             ??? zf_device_imu963ra.h ??IMU963RA_SDI_PIN ?????*                   SA0/SDO             ??? zf_device_imu963ra.h ??IMU963RA_SDO_PIN ?????*                   CS                  ??? zf_device_imu963ra.h ??IMU963RA_CS_PIN  ?????*                   VCC                 3.3V???
*                   GND                 ?????*                   ?????????
*
*
*                   SCL/SPC             ??? zf_device_imu963ra.h ??IMU963RA_SCL_PIN ?????*                   SDA/DSI             ??? zf_device_imu963ra.h ??IMU963RA_SDA_PIN ?????*                   VCC                 3.3V???
*                   GND                 ?????*                   ?????????
*                   ------------------------------------
********************************************************************************************************************/

#include "zf_common_debug.h"
#include "main.h"
#include "soft_i2c.h"

#include "zf_device_imu963ra.h"

int16 imu963ra_gyro_x = 0, imu963ra_gyro_y = 0, imu963ra_gyro_z = 0;
int16 imu963ra_acc_x = 0,  imu963ra_acc_y = 0,  imu963ra_acc_z = 0;
int16 imu963ra_mag_x = 0,  imu963ra_mag_y = 0,  imu963ra_mag_z = 0;
float imu963ra_transition_factor[3] = {4098, 14.3, 3000};
uint8 imu963ra_device_addr = IMU963RA_DEV_ADDR;
uint8 imu963ra_who_am_i = 0;
/* STM32F407 port. Latch any failure until the end of this operation. */
static bool io_error;
static bool restore_bank;

static void imu963ra_write_acc_gyro_register(uint8 reg, uint8 data)
{
    if (!SoftI2C_Write(&imu_bus, imu963ra_device_addr, reg, &data, 1))
        io_error = true;
}

static bool imu963ra_read_acc_gyro_registers(uint8 reg, uint8 *data, uint8 size)
{
    /* A failed bank switch must not turn hub registers into motion data. */
    if (restore_bank) {
        uint8 normal = 0;
        if (!SoftI2C_Write(&imu_bus, imu963ra_device_addr, IMU963RA_FUNC_CFG_ACCESS, &normal, 1)) {
            io_error = true;
            return false;
        }
        restore_bank = false;
    }
    if (SoftI2C_Read(&imu_bus, imu963ra_device_addr, reg, data, size)) return true;
    io_error = true;
    return false;
}

static uint8 imu963ra_read_acc_gyro_register(uint8 reg)
{
    uint8 value = 0;
    imu963ra_read_acc_gyro_registers(reg, &value, 1);
    return value;
}


static uint8 imu963ra_write_mag_register (uint8 addr, uint8 reg, uint8 data)
{
    uint8 return_state = 0;
    uint16 timeout_count = 0;

    addr = addr << 1;
    imu963ra_write_acc_gyro_register(IMU963RA_SLV0_CONFIG, 0x00);
    imu963ra_write_acc_gyro_register(IMU963RA_SLV0_ADD, addr | 0);
    imu963ra_write_acc_gyro_register(IMU963RA_SLV0_SUBADD, reg);
    imu963ra_write_acc_gyro_register(IMU963RA_DATAWRITE_SLV0, data);
    imu963ra_write_acc_gyro_register(IMU963RA_MASTER_CONFIG, 0x4C);
    while(0 == (0x80 & imu963ra_read_acc_gyro_register(IMU963RA_STATUS_MASTER)))
    {
        if(io_error || IMU963RA_TIMEOUT_COUNT < timeout_count ++)
        {
            return_state = 1;
            break;
        }
        HAL_Delay(2);
    }
    return return_state;
}

static uint8 imu963ra_read_mag_register (uint8 addr, uint8 reg)
{
    uint16 timeout_count = 0;

    addr = addr << 1;
    imu963ra_write_acc_gyro_register(IMU963RA_SLV0_ADD, addr | 1);
    imu963ra_write_acc_gyro_register(IMU963RA_SLV0_SUBADD, reg);
    imu963ra_write_acc_gyro_register(IMU963RA_SLV0_CONFIG, 0x01);
    imu963ra_write_acc_gyro_register(IMU963RA_MASTER_CONFIG, 0x4C);
    while(0 == (0x01 & imu963ra_read_acc_gyro_register(IMU963RA_STATUS_MASTER)))
    {
        if(io_error || IMU963RA_TIMEOUT_COUNT < timeout_count ++)
        {
            break;
        }
        HAL_Delay(2);
    }

    if (io_error || timeout_count > IMU963RA_TIMEOUT_COUNT) return 0;
    return imu963ra_read_acc_gyro_register(IMU963RA_SENSOR_HUB_1);
}

static void imu963ra_connect_mag (uint8 addr, uint8 reg)
{
    addr = addr << 1;

    imu963ra_write_acc_gyro_register(IMU963RA_SLV0_ADD, addr | 1);
    imu963ra_write_acc_gyro_register(IMU963RA_SLV0_SUBADD, reg);
    imu963ra_write_acc_gyro_register(IMU963RA_SLV0_CONFIG, 0x06);
    imu963ra_write_acc_gyro_register(IMU963RA_MASTER_CONFIG, 0x6C);
}


static uint8 imu963ra_acc_gyro_self_check (void)
{
    uint8 return_state = 0;
    uint8 dat = 0;
    uint16 timeout_count = 0;

    while(0x6B != dat)
    {
        if(io_error || IMU963RA_TIMEOUT_COUNT < timeout_count ++)
        {
            return_state = 1;
            break;
        }
        dat = imu963ra_read_acc_gyro_register(IMU963RA_WHO_AM_I);
        HAL_Delay(10);
    }
    return return_state;
}

static uint8 imu963ra_mag_self_check (void)
{
    uint8 return_state = 0;
    uint8 dat = 0;
    uint16 timeout_count = 0;

    while(0xff != dat)
    {
        if(io_error || IMU963RA_TIMEOUT_COUNT < timeout_count ++)
        {
            return_state = 1;
            break;
        }
        dat = imu963ra_read_mag_register(IMU963RA_MAG_ADDR, IMU963RA_MAG_CHIP_ID);
        HAL_Delay(10);
    }
    return return_state;
}

void imu963ra_get_acc (void)
{
    uint8 dat[6];

    if (!imu963ra_read_acc_gyro_registers(IMU963RA_OUTX_L_A, dat, 6)) return;
    imu963ra_acc_x = (int16)(((uint16)dat[1] << 8 | dat[0]));
    imu963ra_acc_y = (int16)(((uint16)dat[3] << 8 | dat[2]));
    imu963ra_acc_z = (int16)(((uint16)dat[5] << 8 | dat[4]));
}


void imu963ra_get_gyro (void)
{
    uint8 dat[6];

    if (!imu963ra_read_acc_gyro_registers(IMU963RA_OUTX_L_G, dat, 6)) return;
    imu963ra_gyro_x = (int16)(((uint16)dat[1] << 8 | dat[0]));
    imu963ra_gyro_y = (int16)(((uint16)dat[3] << 8 | dat[2]));
    imu963ra_gyro_z = (int16)(((uint16)dat[5] << 8 | dat[4]));
}

//-------------------------------------------------------------------------------------------------------------------
// get IMU963RA accelerometer and gyroscope raw data together
//-------------------------------------------------------------------------------------------------------------------
bool imu963ra_get_acc_gyro (void)
{
    uint8 dat[12];

    if (!imu963ra_read_acc_gyro_registers(IMU963RA_OUTX_L_G, dat, 12)) return false;
    imu963ra_gyro_x = (int16)(((uint16)dat[1]  << 8 | dat[0]));
    imu963ra_gyro_y = (int16)(((uint16)dat[3]  << 8 | dat[2]));
    imu963ra_gyro_z = (int16)(((uint16)dat[5]  << 8 | dat[4]));
    imu963ra_acc_x  = (int16)(((uint16)dat[7]  << 8 | dat[6]));
    imu963ra_acc_y  = (int16)(((uint16)dat[9]  << 8 | dat[8]));
    imu963ra_acc_z  = (int16)(((uint16)dat[11] << 8 | dat[10]));
    return true;
}


bool imu963ra_get_mag (void)
{
    bool fresh = false;
    uint8 temp_status;
    uint8 dat[6];

    io_error = false;
    restore_bank = false;
    imu963ra_write_acc_gyro_register(IMU963RA_FUNC_CFG_ACCESS, 0x40);
    temp_status = imu963ra_read_acc_gyro_register(IMU963RA_STATUS_MASTER);
    if (!io_error && (temp_status & 1U) &&
        imu963ra_read_acc_gyro_registers(IMU963RA_SENSOR_HUB_1, dat, 6))
    {
        fresh = true;
        imu963ra_mag_x = (int16)(((uint16)dat[1] << 8 | dat[0]));
        imu963ra_mag_y = (int16)(((uint16)dat[3] << 8 | dat[2]));
        imu963ra_mag_z = (int16)(((uint16)dat[5] << 8 | dat[4]));
    }
    imu963ra_write_acc_gyro_register(IMU963RA_FUNC_CFG_ACCESS, 0x00);
    restore_bank = io_error;
    return fresh && !io_error;
}

uint8 imu963ra_init (void)
{
    uint8 return_state = 0;
    HAL_Delay(10);

    io_error = false;
    restore_bank = false;
    imu963ra_device_addr = IMU963RA_DEV_ADDR;
    imu963ra_who_am_i = imu963ra_read_acc_gyro_register(IMU963RA_WHO_AM_I);
    if (io_error || imu963ra_who_am_i != 0x6B) {
        io_error = false;
        imu963ra_device_addr ^= 1U; /* Try the other SA0 strap. */
        imu963ra_who_am_i = imu963ra_read_acc_gyro_register(IMU963RA_WHO_AM_I);
        if (io_error || imu963ra_who_am_i != 0x6B) return IMU963RA_INIT_MAIN_ERROR;
    }

    do
    {
        imu963ra_write_acc_gyro_register(IMU963RA_FUNC_CFG_ACCESS, 0x00);
        imu963ra_write_acc_gyro_register(IMU963RA_CTRL3_C, 0x01);
        HAL_Delay(2);
        imu963ra_write_acc_gyro_register(IMU963RA_FUNC_CFG_ACCESS, 0x00);
        if(imu963ra_acc_gyro_self_check())
        {
            zf_log(0, "IMU963RA acc and gyro self check error.");
            return_state = IMU963RA_INIT_MAIN_ERROR;
            break;
        }

        imu963ra_write_acc_gyro_register(IMU963RA_INT1_CTRL, 0x03);

        switch(IMU963RA_ACC_SAMPLE_DEFAULT)
        {
            default:
            {
                zf_log(0, "IMU963RA_ACC_SAMPLE_DEFAULT set error.");
                return_state = IMU963RA_INIT_ACC_CFG_ERROR;
            }break;
            case IMU963RA_ACC_SAMPLE_SGN_2G:
            {
                imu963ra_write_acc_gyro_register(IMU963RA_CTRL1_XL, 0x50);
                imu963ra_transition_factor[0] = 16393;
            }break;
            case IMU963RA_ACC_SAMPLE_SGN_4G:
            {
                imu963ra_write_acc_gyro_register(IMU963RA_CTRL1_XL, 0x58);
                imu963ra_transition_factor[0] = 8197;
            }break;
            case IMU963RA_ACC_SAMPLE_SGN_8G:
            {
                imu963ra_write_acc_gyro_register(IMU963RA_CTRL1_XL, 0x5C);
                imu963ra_transition_factor[0] = 4098;
            }break;
            case IMU963RA_ACC_SAMPLE_SGN_16G:
            {
                imu963ra_write_acc_gyro_register(IMU963RA_CTRL1_XL, 0x54);
                imu963ra_transition_factor[0] = 2049;
            }break;
        }
        if(IMU963RA_INIT_OK != return_state)
        {
            break;
        }

        switch(IMU963RA_GYRO_SAMPLE_DEFAULT)
        {
            default:
            {
                zf_log(0, "IMU963RA_GYRO_SAMPLE_DEFAULT set error.");
                return_state = IMU963RA_INIT_GYRO_CFG_ERROR;
            }break;
            case IMU963RA_GYRO_SAMPLE_SGN_125DPS:
            {
                imu963ra_write_acc_gyro_register(IMU963RA_CTRL2_G, 0x52);
                imu963ra_transition_factor[1] = 228.6;
            }break;
            case IMU963RA_GYRO_SAMPLE_SGN_250DPS:
            {
                imu963ra_write_acc_gyro_register(IMU963RA_CTRL2_G, 0x50);
                imu963ra_transition_factor[1] = 114.3;
            }break;
            case IMU963RA_GYRO_SAMPLE_SGN_500DPS:
            {
                imu963ra_write_acc_gyro_register(IMU963RA_CTRL2_G, 0x54);
                imu963ra_transition_factor[1] = 57.1;
            }break;
            case IMU963RA_GYRO_SAMPLE_SGN_1000DPS:
            {
                imu963ra_write_acc_gyro_register(IMU963RA_CTRL2_G, 0x58);
                imu963ra_transition_factor[1] = 28.6;
            }break;
            case IMU963RA_GYRO_SAMPLE_SGN_2000DPS:
            {
                imu963ra_write_acc_gyro_register(IMU963RA_CTRL2_G, 0x5C);
                imu963ra_transition_factor[1] = 14.3;
            }break;
            case IMU963RA_GYRO_SAMPLE_SGN_4000DPS:
            {
                imu963ra_write_acc_gyro_register(IMU963RA_CTRL2_G, 0x51);
                imu963ra_transition_factor[1] = 7.1;
            }break;
        }
        if(IMU963RA_INIT_OK != return_state)
        {
            break;
        }

        imu963ra_write_acc_gyro_register(IMU963RA_CTRL3_C, 0x44);
        imu963ra_write_acc_gyro_register(IMU963RA_CTRL4_C, 0x02);
        imu963ra_write_acc_gyro_register(IMU963RA_CTRL5_C, 0x00);
        imu963ra_write_acc_gyro_register(IMU963RA_CTRL6_C, 0x00);
        imu963ra_write_acc_gyro_register(IMU963RA_CTRL7_G, 0x00);
        imu963ra_write_acc_gyro_register(IMU963RA_CTRL9_XL, 0x01);

        imu963ra_write_acc_gyro_register(IMU963RA_FUNC_CFG_ACCESS, 0x40);
        imu963ra_write_acc_gyro_register(IMU963RA_MASTER_CONFIG, 0x80);
        HAL_Delay(2);
        imu963ra_write_acc_gyro_register(IMU963RA_MASTER_CONFIG, 0x00);
        HAL_Delay(2);

        if (imu963ra_write_mag_register(IMU963RA_MAG_ADDR, IMU963RA_MAG_CONTROL2, 0x80)) {
            return_state = IMU963RA_INIT_MAG_CFG_ERROR;
            break;
        }
        HAL_Delay(2);
        if (imu963ra_write_mag_register(IMU963RA_MAG_ADDR, IMU963RA_MAG_CONTROL2, 0x00)) {
            return_state = IMU963RA_INIT_MAG_CFG_ERROR;
            break;
        }
        HAL_Delay(2);

        if(imu963ra_mag_self_check())
        {
            zf_log(0, "IMU963RA mag self check error.");
            return_state = IMU963RA_INIT_MAG_ERROR;
            break;
        }

        switch(IMU963RA_MAG_SAMPLE_DEFAULT)
        {
            default:
            {
                zf_log(0, "IMU963RA_MAG_SAMPLE_DEFAULT set error.");
                return_state = IMU963RA_INIT_MAG_CFG_ERROR;
            }break;
            case IMU963RA_MAG_SAMPLE_2G:
            {
                if (imu963ra_write_mag_register(IMU963RA_MAG_ADDR, IMU963RA_MAG_CONTROL1, 0x09)) {
                    return_state = IMU963RA_INIT_MAG_CFG_ERROR;
                    break;
                }
                imu963ra_transition_factor[2] = 12000;
            }break;
            case IMU963RA_MAG_SAMPLE_8G:
            {
                if (imu963ra_write_mag_register(IMU963RA_MAG_ADDR, IMU963RA_MAG_CONTROL1, 0x19)) {
                    return_state = IMU963RA_INIT_MAG_CFG_ERROR;
                    break;
                }
                imu963ra_transition_factor[2] = 3000;
            }break;
        }
        if(IMU963RA_INIT_OK != return_state)
        {
            break;
        }

        if (imu963ra_write_mag_register(IMU963RA_MAG_ADDR, IMU963RA_MAG_FBR, 0x01)) {
            return_state = IMU963RA_INIT_MAG_CFG_ERROR;
            break;
        }
        imu963ra_connect_mag(IMU963RA_MAG_ADDR, IMU963RA_MAG_OUTX_L);

        imu963ra_write_acc_gyro_register(IMU963RA_FUNC_CFG_ACCESS, 0x00);
        HAL_Delay(20);
    }while(0);
    if (return_state || io_error)
        imu963ra_write_acc_gyro_register(IMU963RA_FUNC_CFG_ACCESS, 0x00);
    return io_error ? IMU963RA_INIT_MAIN_ERROR : return_state;
}
