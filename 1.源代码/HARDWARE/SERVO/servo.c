#include "servo.h"

void Servo_Init(void)
{
    // 1. 使能 TIM4 时钟（原 TIM2）和 GPIOB 时钟
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);  // 改为 TIM4
    RCC_APB2PeriphClockCmd(SERVO_CLK, ENABLE);            // 已在.h中改为 GPIOB 时钟
    
    /*2. GPIO 初始化（PB8 复用推挽输出）*/
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;       // 复用推挽输出（定时器复用）
    GPIO_InitStructure.GPIO_Pin = SERVO_GPIO_PIN;         // PB8（已在.h中定义）
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(SERVO_GPIO_PORT, &GPIO_InitStructure);      // GPIOB（已在.h中定义）
    
    // 3. 配置 TIM4 内部时钟
    TIM_InternalClockConfig(TIM4);  // 改为 TIM4
    
    // 4. 配置定时器时基参数（保持 20ms 周期，与舵机匹配）
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
    TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInitStructure.TIM_Period = 20000 - 1;     // 周期 20ms（72MHz/72=1MHz，20000*1us=20ms）
    TIM_TimeBaseInitStructure.TIM_Prescaler = 72 - 1;     // 预分频 72，计数频率 1MHz
    TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;
    TIM_TimeBaseInit(TIM4, &TIM_TimeBaseInitStructure);   // 改为 TIM4
    
    // 5. 配置 PWM 输出（通道3，对应 PB8 的 TIM4_CH3）
    TIM_OCInitTypeDef TIM_OCInitStructure;
    TIM_OCStructInit(&TIM_OCInitStructure);
    TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;     // PWM 模式1
    TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
    TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
    TIM_OCInitStructure.TIM_Pulse = 0;                    // 初始占空比 0
    TIM_OC3Init(TIM4, &TIM_OCInitStructure);              // 改为 TIM4 的通道3（CH3）
    
    // 6. 使能 TIM4
    TIM_Cmd(TIM4, ENABLE);  // 改为 TIM4
}

// 7. 修改 PWM 比较值设置函数，指向 TIM4 通道3
void PWM_SetCompare3(uint16_t Compare)
{
    TIM_SetCompare3(TIM4, Compare);  // 改为 TIM4
}

// 8. 角度控制函数无需修改（保持角度到占空比的映射）
void Servo_SetAngle(float Angle)
{
    PWM_SetCompare3(Angle / 180 * 2000 + 500);  // 0°对应500，180°对应2500（20ms周期内）
}