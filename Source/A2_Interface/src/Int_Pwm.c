#include "Cpu_Ainclude.h"
#include "Drv_Ainclude.h"
#include "Int_Ainclude.h"
/**
  * @brief  PWM控制
  * @param  无
  * @retval 无
  */
void PwmInit(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    TIM_OCInitTypeDef TIM_OCInitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    // 1. 时钟使能
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2 , ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	
	TIM_InternalClockConfig(TIM2);

    // 2. GPIO配置
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2 | GPIO_Pin_3;  // TIM2_CH3，TIM2_CH4
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
	
    // 3. TIM2时基配置
	// PWM频率 = TIMx_CLK / ((PSC + 1) * (ARR + 1))
	// PWM频率 = TIMx_CLK / ((Prescaler + 1) * (Period + 1))
    // TIM_TimeBaseStructure.TIM_Period = 999;  // 1kHz PWM频率
    // TIM_TimeBaseStructure.TIM_Prescaler = 71;  // 72MHz/72=1MHz
	TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseStructure.TIM_Period = 1000 - 1;
	TIM_TimeBaseStructure.TIM_Prescaler = 72 - 1;
	TIM_TimeBaseStructure.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM2, &TIM_TimeBaseStructure);

    // 4. PWM输出配置
	TIM_OCStructInit(&TIM_OCInitStructure);
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OCInitStructure.TIM_Pulse = 0;		//CCR
	TIM_OC3Init(TIM2, &TIM_OCInitStructure); // TIM2_CH3
	TIM_OC4Init(TIM2, &TIM_OCInitStructure); // TIM2_CH4

    // 5. 中断配置
	TIM_ClearFlag(TIM2, TIM_FLAG_Update);
	TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	
	NVIC_InitStructure.NVIC_IRQChannel = TIM2_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	NVIC_Init(&NVIC_InitStructure);
	
    // 6. 启动TIM2
    // 预装载使能，下个周期生效，避免出现乱波
    TIM_OC1PreloadConfig(TIM2, TIM_OCPreload_Enable);
    TIM_ARRPreloadConfig(TIM2, ENABLE);
    TIM_CtrlPWMOutputs(TIM2, ENABLE);
	TIM_Cmd(TIM2, ENABLE);
}

void PWM_SetCompare(float duty)
{
    if(duty > 0)
    {
        TIM_SetCompare3(TIM2, 1000*duty);
        TIM_SetCompare4(TIM2, 1000);
    }
    else
    {
        TIM_SetCompare3(TIM2, 1000);
        TIM_SetCompare4(TIM2, -1000*duty);
    }

}



