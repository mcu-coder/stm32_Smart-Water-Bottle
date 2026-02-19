#include "TIM4.h"                  // Device header

/**
 * @brief 初始化TIM4定时器为定时中断模式
 * @param Prescaler：预分频值
 * @param Period：自动重装载值
 */
void TIM4_Init(u16 Prescaler, u16 Period)
{
    // 1. 使能TIM4时钟（APB1总线）
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);
    
    // 2. 配置定时器时基参数
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
    TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;  // 时钟分频：不分频
    TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;  // 向上计数模式
    TIM_TimeBaseInitStructure.TIM_Period = Period;  // 自动重装载值
    TIM_TimeBaseInitStructure.TIM_Prescaler = Prescaler;  // 预分频值
    TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;  // 重复计数器（仅高级定时器有效）
    TIM_TimeBaseInit(TIM4, &TIM_TimeBaseInitStructure);
    
    // 3. 使能更新中断
    TIM_ITConfig(TIM4, TIM_IT_Update, ENABLE);
    
    // 4. 配置NVIC中断优先级
    NVIC_InitTypeDef NVIC_InitStructure;
    NVIC_InitStructure.NVIC_IRQChannel = TIM4_IRQn;  // TIM4中断通道
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;  // 使能中断通道
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;  // 抢占优先级（可根据需求调整）
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;  // 子优先级（可根据需求调整）
    NVIC_Init(&NVIC_InitStructure);
    
    // 5. 启动定时器
    TIM_Cmd(TIM4, ENABLE);
}

/**
 * @brief TIM4中断服务函数（定时执行按键扫描）
 */
void TIM4_IRQHandler(void)
{
    // 检查更新中断标志位
    if (TIM_GetITStatus(TIM4, TIM_IT_Update) != RESET)
    {
        Key_scan();  // 定时扫描按键（与原TIM2功能一致）
        
        // 清除中断标志位
        TIM_ClearITPendingBit(TIM4, TIM_IT_Update);
    }
}