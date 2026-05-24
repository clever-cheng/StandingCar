#include "Cpu_Ainclude.h"
#include "Drv_Ainclude.h"
#include "Int_Ainclude.h"
#include "Alg_Ainclude.h"
#include "App_Ainclude.h"
#include "Sys_Ainclude.h"
//#include "Drv_MPU6050.h"

// 中断服务函数
uint16_t LedFlipAdd = 0;
uint8_t ID;
// int16_t AX, AY, AZ, GX, GY, GZ;
float Pitch, Roll;
void TIM2_IRQHandler(void) // 10ms
{
	if (TIM_GetITStatus(TIM2, TIM_IT_Update) == SET)
	{
		LedFlipAdd++;
		if(LedFlipAdd < 500)
		{
				GPIO_ResetBits(GPIOC, GPIO_Pin_13);
		}
		else if(LedFlipAdd < 1000)
		{
				GPIO_SetBits(GPIOC, GPIO_Pin_13);
		}
		else
		{
				LedFlipAdd = 0;
		}

		MPU6050_GetData(&AX, &AY, &AZ, &GX, &GY, &GZ);
		ComplementaryFilter(AX, AY, AZ, GX, GY, GZ, &Pitch, &Roll);
		
		PWM_SetCompare(200);

		TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
	}
}
#if 0
void TIM1_UP_IRQHandler(void)
{
    // static uint16_t LedFlipAdd = 0;
    if (TIM_GetITStatus(TIM1, TIM_IT_Update) != RESET)
    {
        // 可以在此处理PWM周期结束的中断任务
        // 例如：更新占空比、状态切换等
        if(TimeAdd < 1000)
            TimeAdd++;
        else
            TimeAdd = 0;
            
        LedFlipAdd++;
        if(LedFlipAdd < 5)
        {
            GPIO_ResetBits(GPIOC, GPIO_Pin_13);
        }
        else if(LedFlipAdd < 10)
        {
            GPIO_SetBits(GPIOC, GPIO_Pin_13);
        }
        else
        {
            LedFlipAdd = 0;
        }
        // GPIO_ResetBits(GPIOC, GPIO_Pin_13);
		// Delay_ms(500);
		// GPIO_SetBits(GPIOC, GPIO_Pin_13);
		// Delay_ms(500);
        
        TIM_ClearITPendingBit(TIM1, TIM_IT_Update);
    }
}
#endif

