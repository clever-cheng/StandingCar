#include "Cpu_Ainclude.h"
#include "Drv_Ainclude.h"
#include "Int_Ainclude.h"
#include <math.h>

int16_t AX, AY, AZ, GX, GY, GZ;

float mpu_acc_y;
float mpu_acc_x;
float mpu_gyro_z;

float Car_Gyro_Z;

float Gyro_Z_init0;
float Gyro_Speed_Z;
float Gyro_speed_Z_Ratio;

float Ang_ACC;
float Ang_Gyro;
/**
  * @brief  由加速度计计算得到角度值
  * @param  无
  * @retval 无
  */
void ACC_Ang_Caculate(void)
{
  mpu_acc_y = AY;
  mpu_acc_x = AX;
  float  ACC_Y , ACC_X;
  ACC_Y=-1.0*mpu_acc_y;
  ACC_X=mpu_acc_x;
  //Ang_ACC是车与水平方向的夹角，实际值在0~90之间（车正常运行），其实没有限幅的必要
  Ang_ACC=(180.0/3.1415926*(float)(atan2(ACC_Y,ACC_X)))+180 ;
  // if(Ang_ACC>180)   {Ang_ACC=0  ;} 
  // if(Ang_ACC>90) Ang_ACC=90;    //限幅
  // if(Ang_ACC<0) Ang_ACC=0;

}
/**
  * @brief  由陀螺仪的角速度计算出角度
  * @param  无
  * @retval 无
  */
void Gyro_Ang_Caculate(void)
{
	mpu_gyro_z = GZ;
	float  Gyro_Z;
	Gyro_Z=mpu_gyro_z;
	Car_Gyro_Z=(float)(Gyro_Z*1.0-Gyro_Z_init0);
	Gyro_Speed_Z=(float)((Gyro_Z*1.0-Gyro_Z_init0)*Gyro_speed_Z_Ratio);
	Ang_Gyro=(float)(Ang_Gyro+(float)(Gyro_Speed_Z));

	if(Ang_Gyro>90) Ang_Gyro=90;    //限幅
	if(Ang_Gyro<0) Ang_Gyro=0;
}
// 量程设置（默认）
#define ACCEL_SCALE    16384.0f   // ±2g
#define GYRO_SCALE       131.0f   // ±250°/s

// 互补滤波系数 (推荐 0.98 或 0.95)
#define ALPHA           0.96f

// 全局变量，存储上一次角度
float pitch_filtered = 0.0f;
float roll_filtered  = 0.0f;

// 采样时间间隔 (秒)，需要在定时器中更新
float dt = 0.01f;   // 例如 10ms

// 输入：原始数据，输出：经过互补滤波后的 Pitch 和 Roll (单位:度)
void ComplementaryFilter(int16_t anx, int16_t any, int16_t anz,
                         int16_t gyx, int16_t gyy, int16_t gyz,
                         float *pitch_out, float *roll_out)
{
    // 1. 加速度转 g
    float ax = (float)anx / ACCEL_SCALE;
    float ay = (float)any / ACCEL_SCALE;
    float az = (float)anz / ACCEL_SCALE;

    // 2. 用加速度计计算角度
    // float pitch_acc = atan2f(ax, sqrtf(ay*ay + az*az)) * 180.0f / 3.14159265f;
    float roll_acc  = atan2f(ay, sqrtf(ax*ax + az*az)) * 180.0f / 3.14159265f;

    // 3. 陀螺仪转 °/s
    // float gx_dps = (float)gyx / GYRO_SCALE;
    float gy_dps = (float)gyy / GYRO_SCALE;

    // 4. 互补滤波更新
    // pitch_filtered = ALPHA * (pitch_filtered + gx_dps * dt) + (1.0f - ALPHA) * pitch_acc;
    roll_filtered  = ALPHA * (roll_filtered  + gy_dps * dt) + (1.0f - ALPHA) * roll_acc;

    // 输出
    // *pitch_out = pitch_filtered;
    *roll_out  = roll_filtered;
}

