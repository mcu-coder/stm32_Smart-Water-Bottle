#include "usart2.h"
#include "delay.h"
#include "fan.h"
#include "Modules.h"

// 接收缓冲区和长度计数
uint8_t usart2_rx_buf[USART2_RX_BUF_SIZE] = {0};
uint16_t usart2_rx_len = 0;
extern uint8_t mode;//系统模式  1自动  2手动  3设置


/**
 * @brief  初始化USART2（PA2-TX, PA3-RX）
 * @param  无
 * @retval 无
 */
void USART2_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    USART_InitTypeDef USART_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    // 使能时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_AFIO, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE);

    // 配置TX引脚（PA2）为复用推挽输出
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    // 配置RX引脚（PA3）为浮空输入
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    // 初始化USART2
    USART_InitStructure.USART_BaudRate = USART2_BAUDRATE;
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
    USART_Init(USART2, &USART_InitStructure);

    // 配置中断
    USART_ITConfig(USART2, USART_IT_RXNE, ENABLE);

    NVIC_InitStructure.NVIC_IRQChannel = USART2_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    // 使能USART2
    USART_Cmd(USART2, ENABLE);
}

/**
 * @brief  发送单个字节
 * @param  data: 要发送的字节
 * @retval 无
 */
void USART2_SendByte(uint8_t data)
{
    USART_SendData(USART2, data);
    while (USART_GetFlagStatus(USART2, USART_FLAG_TXE) == RESET);
}

/**
 * @brief  发送字符串
 * @param  str: 字符串指针（以'\0'结尾）
 * @retval 无
 */
void USART2_SendString(uint8_t *str)
{
    while (*str != '\0')
    {
        USART2_SendByte(*str++);
    }
}

/**
 * @brief  发送指定长度的数据
 * @param  data: 数据指针
 * @param  len: 数据长度
 * @retval 无
 */
void USART2_SendData(uint8_t *data, uint16_t len)
{
    for (uint16_t i = 0; i < len; i++)
    {
        USART2_SendByte(data[i]);
    }
}

/**
 * @brief  获取接收数据长度
 * @param  无
 * @retval 接收缓冲区中的数据长度
 */
uint16_t USART2_GetRxLen(void)
{
    return usart2_rx_len;
}

/**
 * @brief  清空接收缓冲区
 * @param  无
 * @retval 无
 */
void USART2_ClearRxBuf(void)
{
    usart2_rx_len = 0;
    memset(usart2_rx_buf, 0, USART2_RX_BUF_SIZE);
}

/**
 * @brief  获取接收缓冲区指针
 * @param  无
 * @retval 接收缓冲区地址
 */
uint8_t* USART2_GetRxBuf(void)
{
    return usart2_rx_buf;
}



/**
 * @brief  USART2中断服务函数
 * @param  无
 * @retval 无
 */
void USART2_IRQHandler(void)
{
    uint8_t rx_data;

    if (USART_GetITStatus(USART2, USART_IT_RXNE) != RESET)
    {
        rx_data = USART_ReceiveData(USART2);

        // 缓冲区未满则存入数据
        if (usart2_rx_len < USART2_RX_BUF_SIZE - 1)
        {
            usart2_rx_buf[usart2_rx_len++] = rx_data;
        }

        USART_ClearITPendingBit(USART2, USART_IT_RXNE);
    }
}
    


//上传数据
void USART2_SendSensorData(void)
{
     uint8_t send_buf[100] = {0};
    // 拼接格式："水温：XX.X℃，TDS：XXX.Xppm，水位：正常\r\n"
    sprintf((char*)send_buf, 
            "水温：%.1f℃，TDS：%.1fppm，水位：%s\r\n",
            (float)sensorData.temp / 1.0f,  // 水温
            sensorData.TDS,                  // TDS值
            sensorData.water ? "缺水" : "正常");  // 水位状态（汉字描述）
    
    USART2_SendString(send_buf);
}
