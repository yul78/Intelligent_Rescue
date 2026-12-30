/*********************************************************************************************************************
* MSPM0G3507 Opensource Library 鍗筹紙MSPM0G3507 寮€婧愬簱锛夋槸涓€涓熀浜庡畼鏂?SDK 鎺ュ彛鐨勭涓夋柟寮€婧愬簱
* Copyright (c) 2022 SEEKFREE 閫愰绉戞妧
*
* 鏈枃浠舵槸 MSPM0G3507 寮€婧愬簱鐨勪竴閮ㄥ垎
*
* MSPM0G3507 寮€婧愬簱 鏄厤璐硅蒋浠?* 鎮ㄥ彲浠ユ牴鎹嚜鐢辫蒋浠跺熀閲戜細鍙戝竷鐨?GPL锛圙NU General Public License锛屽嵆 GNU閫氱敤鍏叡璁稿彲璇侊級鐨勬潯娆?* 鍗?GPL 鐨勭3鐗堬紙鍗?GPL3.0锛夋垨锛堟偍閫夋嫨鐨勶級浠讳綍鍚庢潵鐨勭増鏈紝閲嶆柊鍙戝竷鍜?鎴栦慨鏀瑰畠
*
* 鏈紑婧愬簱鐨勫彂甯冩槸甯屾湜瀹冭兘鍙戞尌浣滅敤锛屼絾骞舵湭瀵瑰叾浣滀换浣曠殑淇濊瘉
* 鐢氳嚦娌℃湁闅愬惈鐨勯€傞攢鎬ф垨閫傚悎鐗瑰畾鐢ㄩ€旂殑淇濊瘉
* 鏇村缁嗚妭璇峰弬瑙?GPL
*
* 鎮ㄥ簲璇ュ湪鏀跺埌鏈紑婧愬簱鐨勫悓鏃舵敹鍒颁竴浠?GPL 鐨勫壇鏈?* 濡傛灉娌℃湁锛岃鍙傞槄<https://www.gnu.org/licenses/>
*
* 棰濆娉ㄦ槑锛?* 鏈紑婧愬簱浣跨敤 GPL3.0 寮€婧愯鍙瘉鍗忚 浠ヤ笂璁稿彲鐢虫槑涓鸿瘧鏂囩増鏈?* 璁稿彲鐢虫槑鑻辨枃鐗堝湪 libraries/doc 鏂囦欢澶逛笅鐨?GPL3_permission_statement.txt 鏂囦欢涓?* 璁稿彲璇佸壇鏈湪 libraries 鏂囦欢澶逛笅 鍗宠鏂囦欢澶逛笅鐨?LICENSE 鏂囦欢
* 娆㈣繋鍚勪綅浣跨敤骞朵紶鎾湰绋嬪簭 浣嗕慨鏀瑰唴瀹规椂蹇呴』淇濈暀閫愰绉戞妧鐨勭増鏉冨０鏄庯紙鍗虫湰澹版槑锛?*
* 鏂囦欢鍚嶇О          zf_device_imu963ra
* 鍏徃鍚嶇О          鎴愰兘閫愰绉戞妧鏈夐檺鍏徃
* 鐗堟湰淇℃伅          鏌ョ湅 libraries/doc 鏂囦欢澶瑰唴 version 鏂囦欢 鐗堟湰璇存槑
* 寮€鍙戠幆澧?         MDK 5.37
* 閫傜敤骞冲彴          MSPM0G3507
* 搴楅摵閾炬帴          https://seekfree.taobao.com/
*
* 淇敼璁板綍
* 鏃ユ湡              浣滆€?               澶囨敞
* 2025-06-1        SeekFree            first version
********************************************************************************************************************/
/********************************************************************************************************************
* 鎺ョ嚎瀹氫箟锛?*                  ------------------------------------
*                  妯″潡绠¤剼             鍗曠墖鏈虹鑴?*
*                  SCL/SPC            鏌ョ湅 zf_device_imu963ra.h 涓?IMU963RA_SPC_PIN 瀹忓畾涔?*                  SDA/DSI            鏌ョ湅 zf_device_imu963ra.h 涓?IMU963RA_SDI_PIN 瀹忓畾涔?*                  SA0/SDO            鏌ョ湅 zf_device_imu963ra.h 涓?IMU963RA_SDO_PIN 瀹忓畾涔?*                  CS                 鏌ョ湅 zf_device_imu963ra.h 涓?IMU963RA_CS_PIN  瀹忓畾涔?*                  VCC                3.3V鐢垫簮
*                  GND                鐢垫簮鍦?*                  鍏朵綑寮曡剼鎮┖
*
*
*                  SCL/SPC            鏌ョ湅 zf_device_imu963ra.h 涓?IMU963RA_SCL_PIN 瀹忓畾涔?*                  SDA/DSI            鏌ョ湅 zf_device_imu963ra.h 涓?IMU963RA_SDA_PIN 瀹忓畾涔?*                  VCC                3.3V鐢垫簮
*                  GND                鐢垫簮鍦?*                  鍏朵綑寮曡剼鎮┖
*                  ------------------------------------
********************************************************************************************************************/

#ifndef _zf_device_imu963ra_h_
#define _zf_device_imu963ra_h_

#include "zf_common_typedef.h"

#define IMU963RA_INIT_OK              (0U)
#define IMU963RA_INIT_MAIN_ERROR      (1U)
#define IMU963RA_INIT_MAG_ERROR       (2U)
#define IMU963RA_INIT_ACC_CFG_ERROR   (3U)
#define IMU963RA_INIT_GYRO_CFG_ERROR  (4U)
#define IMU963RA_INIT_MAG_CFG_ERROR   (5U)

extern uint8 imu963ra_device_addr;
extern uint8 imu963ra_who_am_i;

typedef enum
{
    IMU963RA_ACC_SAMPLE_SGN_2G ,
    IMU963RA_ACC_SAMPLE_SGN_4G ,
    IMU963RA_ACC_SAMPLE_SGN_8G ,
    IMU963RA_ACC_SAMPLE_SGN_16G,
}imu963ra_acc_sample_config;

typedef enum
{
    IMU963RA_GYRO_SAMPLE_SGN_125DPS ,
    IMU963RA_GYRO_SAMPLE_SGN_250DPS ,
    IMU963RA_GYRO_SAMPLE_SGN_500DPS ,
    IMU963RA_GYRO_SAMPLE_SGN_1000DPS,
    IMU963RA_GYRO_SAMPLE_SGN_2000DPS,
    IMU963RA_GYRO_SAMPLE_SGN_4000DPS,
}imu963ra_gyro_sample_config;

typedef enum
{
    IMU963RA_MAG_SAMPLE_2G,
    IMU963RA_MAG_SAMPLE_8G,
}imu963ra_mag_sample_config;

#define IMU963RA_ACC_SAMPLE_DEFAULT                 ( IMU963RA_ACC_SAMPLE_SGN_8G )
#define IMU963RA_GYRO_SAMPLE_DEFAULT                ( IMU963RA_GYRO_SAMPLE_SGN_2000DPS )
#define IMU963RA_MAG_SAMPLE_DEFAULT                 ( IMU963RA_MAG_SAMPLE_8G )
#define IMU963RA_TIMEOUT_COUNT                      ( 10 )

#define IMU963RA_DEV_ADDR                           (0x6B)
#define IMU963RA_SPI_W                              (0x00)
#define IMU963RA_SPI_R                              (0x80)

#define IMU963RA_FUNC_CFG_ACCESS                    (0x01)
#define IMU963RA_INT1_CTRL                          (0x0D)
#define IMU963RA_WHO_AM_I                           (0x0F)
#define IMU963RA_CTRL1_XL                           (0x10)
#define IMU963RA_CTRL2_G                            (0x11)
#define IMU963RA_CTRL3_C                            (0x12)
#define IMU963RA_CTRL4_C                            (0x13)
#define IMU963RA_CTRL5_C                            (0x14)
#define IMU963RA_CTRL6_C                            (0x15)
#define IMU963RA_CTRL7_G                            (0x16)
#define IMU963RA_CTRL9_XL                           (0x18)
#define IMU963RA_OUTX_L_G                           (0x22)
#define IMU963RA_OUTX_L_A                           (0x28)
#define IMU963RA_SENSOR_HUB_1                       (0x02)
#define IMU963RA_MASTER_CONFIG                      (0x14)
#define IMU963RA_SLV0_ADD                           (0x15)
#define IMU963RA_SLV0_SUBADD                        (0x16)
#define IMU963RA_SLV0_CONFIG                        (0x17)
#define IMU963RA_DATAWRITE_SLV0                     (0x21)
#define IMU963RA_STATUS_MASTER                      (0x22)

#define IMU963RA_MAG_ADDR                           (0x0D)
#define IMU963RA_MAG_OUTX_L                         (0x00)
#define IMU963RA_MAG_CONTROL1                       (0x09)
#define IMU963RA_MAG_CONTROL2                       (0x0A)
#define IMU963RA_MAG_FBR                            (0x0B)
#define IMU963RA_MAG_CHIP_ID                        (0x0D)

#define IMU963RA_ACC_SAMPLE                         (0x3C)

#define IMU963RA_GYR_SAMPLE                         (0x5C)

#define IMU963RA_MAG_SAMPLE                         (0x19)

extern int16 imu963ra_acc_x,  imu963ra_acc_y,  imu963ra_acc_z;
extern int16 imu963ra_gyro_x, imu963ra_gyro_y, imu963ra_gyro_z;
extern int16 imu963ra_mag_x,  imu963ra_mag_y,  imu963ra_mag_z;
extern float imu963ra_transition_factor[3];

//================================================Basic IMU963RA function declarations=============================================
void    imu963ra_get_acc            (void);                                     // get IMU963RA accelerometer raw data
void    imu963ra_get_gyro           (void);                                     // get IMU963RA gyroscope raw data
bool    imu963ra_get_acc_gyro       (void);                                     // get IMU963RA accelerometer and gyroscope raw data together
bool    imu963ra_get_mag            (void);                                     // get IMU963RA magnetometer raw data
uint8   imu963ra_init               (void);                                     // initialize IMU963RA
//================================================Basic IMU963RA function declarations=============================================
//-------------------------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------------------------
#define imu963ra_acc_transition(acc_value)      ((float)acc_value / imu963ra_transition_factor[0])

//-------------------------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------------------------
#define imu963ra_gyro_transition(gyro_value)    ((float)gyro_value / imu963ra_transition_factor[1])

//-------------------------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------------------------
#define imu963ra_mag_transition(mag_value)    ((float)mag_value / imu963ra_transition_factor[2])

#endif
