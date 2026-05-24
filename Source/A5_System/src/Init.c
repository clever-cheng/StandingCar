#include "Cpu_Ainclude.h"
#include "Drv_Ainclude.h"
#include "Int_Ainclude.h"
#include "Alg_Ainclude.h"
#include "App_Ainclude.h"
#include "Sys_Ainclude.h"

// 系统外设
void SysInit(void)
{

}
// 初始化外设
void PeripheralInit(void)
{
    LedInit(); // 配置LED端口
    PwmInit(); // 配置PWM输出
    MyI2C_Init(); // I2C初始化
    MPU6050_Init(); // MPU6050初始化
}
//  参数外设
void DataInit(void)
{
    
}

