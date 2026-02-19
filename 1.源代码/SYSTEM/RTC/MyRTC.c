#include "stm32f10x.h"                  // Device header
#include <time.h>
#include "modules.h"
#include "flash.h"

uint16_t MyRTC_Time[] = {2023, 12, 17, 20, 15, 15};	//定义全局的时间数组，数组内容分别为年、月、日、时、分、秒
extern SensorThresholdValue Sensorthreshold;;
void MyRTC_SetTime(void);				//函数声明
extern  uint16_t wBuf[18] ;
extern SensorThresholdValue Sensorthreshold;
extern  uint16_t rBuf[18] ;

/**
  * 函    数：RTC初始化
  * 参    数：无
  * 返 回 值：无
  */
void MyRTC_Init(void)
{
//	/*开启时钟*/
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR, ENABLE);		//开启PWR的时钟
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_BKP, ENABLE);		//开启BKP的时钟
	
//	/*备份寄存器访问使能*/
	PWR_BackupAccessCmd(ENABLE);							
	
	if (BKP_ReadBackupRegister(BKP_DR1) != 0xA5A5)			
															
	{
		RCC_LSEConfig(RCC_LSE_ON);							
		while (RCC_GetFlagStatus(RCC_FLAG_LSERDY) != SET);	//等待LSE准备就绪
		
		RCC_RTCCLKConfig(RCC_RTCCLKSource_LSE);				//选择RTCCLK来源为LSE
		RCC_RTCCLKCmd(ENABLE);								//RTCCLK使能
		
		RTC_WaitForSynchro();								//等待同步
		RTC_WaitForLastTask();								//等待上一次操作完成
		
		RTC_SetPrescaler(32768 - 1);						//设置RTC预分频器，预分频后的计数频率为1Hz
		RTC_WaitForLastTask();								//等待上一次操作完成
		
		MyRTC_SetTime();									//设置时间，调用此函数，全局数组里时间值刷新到RTC硬件电路
		
		BKP_WriteBackupRegister(BKP_DR1, 0xA5A5);			//在备份寄存器写入自己规定的标志位，用于判断RTC是不是第一次执行配置
	}
	else												//RTC不是第一次配置
	{
		RTC_WaitForSynchro();								//等待同步
		RTC_WaitForLastTask();								//等待上一次操作完成
	}
}


/* 
void MyRTC_Init(void)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR, ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_BKP, ENABLE);
	
	PWR_BackupAccessCmd(ENABLE);
	
	if (BKP_ReadBackupRegister(BKP_DR1) != 0xA5A5)
	{
		RCC_LSICmd(ENABLE);
		while (RCC_GetFlagStatus(RCC_FLAG_LSIRDY) != SET);
		
		RCC_RTCCLKConfig(RCC_RTCCLKSource_LSI);
		RCC_RTCCLKCmd(ENABLE);
		
		RTC_WaitForSynchro();
		RTC_WaitForLastTask();
		
		RTC_SetPrescaler(40000 - 1);
		RTC_WaitForLastTask();
		
		MyRTC_SetTime();
		
		BKP_WriteBackupRegister(BKP_DR1, 0xA5A5);
	}
	else
	{
		RCC_LSICmd(ENABLE);				
		while (RCC_GetFlagStatus(RCC_FLAG_LSIRDY) != SET);
		
		RCC_RTCCLKConfig(RCC_RTCCLKSource_LSI);
		RCC_RTCCLKCmd(ENABLE);
		
		RTC_WaitForSynchro();
		RTC_WaitForLastTask();
	}
}*/

	
void MyRTC_SetTime(void)
{
	time_t time_cnt;		
	struct tm time_date;
	
	time_date.tm_year = MyRTC_Time[0] - 1900;		
	time_date.tm_mon = MyRTC_Time[1] - 1;
	time_date.tm_mday = MyRTC_Time[2];
	// time_date.tm_hour = MyRTC_Time[3];
	// time_date.tm_min = MyRTC_Time[4];
	// time_date.tm_sec = MyRTC_Time[5];


	
	time_date.tm_hour= Sensorthreshold.tim_h;
	time_date.tm_min= Sensorthreshold.tim_m;
	time_date.tm_sec= Sensorthreshold.tim_s;
	
	
	
	time_cnt = mktime(&time_date) - 8 * 60 * 60;	
													
	
	RTC_SetCounter(time_cnt);						
	RTC_WaitForLastTask();							
}


void MyRTC_ReadTime(void)
{
	time_t time_cnt;		
	struct tm time_date;	
	
	time_cnt = RTC_GetCounter() + 8 * 60 * 60;		
													
	
	time_date = *localtime(&time_cnt);				
	
	MyRTC_Time[0] = time_date.tm_year + 1900;		//
	MyRTC_Time[1] = time_date.tm_mon + 1;
	MyRTC_Time[2] = time_date.tm_mday;
	MyRTC_Time[3] = time_date.tm_hour;
	MyRTC_Time[4] = time_date.tm_min;
	MyRTC_Time[5] = time_date.tm_sec;

	
	wBuf[0] = Sensorthreshold.tim_h;
	wBuf[1] = Sensorthreshold.tim_m;
	wBuf[2] = Sensorthreshold.tim_s;
	wBuf[3] = Sensorthreshold.time1_h;
	wBuf[4] = Sensorthreshold.time1_m;
	wBuf[5] = Sensorthreshold.time1_s;
	wBuf[6] = Sensorthreshold.time2_h;
	wBuf[7] = Sensorthreshold.time2_m;
	wBuf[8] = Sensorthreshold.time2_s;
	wBuf[9] = Sensorthreshold.time3_h;
	wBuf[10] = Sensorthreshold.time3_m;
	wBuf[11] = Sensorthreshold.time3_s;
	wBuf[12] = Sensorthreshold.temp_up;
	wBuf[13] = Sensorthreshold.temp_down;
	wBuf[14] = Sensorthreshold.TDS_up;
	
	wBuf[15]=MyRTC_Time[3];
	wBuf[16]=MyRTC_Time[4];
	wBuf[17]=MyRTC_Time[5];
	//纯实时时间又确保其他阈值不变
	
	FLASH_WriteBuf(USER_PAGE_ADDR, wBuf, 18);
//	FLASH_WriteBuf(USER_PAGE_ADDR, &wBuf[16], 1);
//	FLASH_WriteBuf(USER_PAGE_ADDR, &wBuf[17], 1);
	
	// MyRTC_Time[3]=Sensorthreshold.tim_h;
	// MyRTC_Time[4]=Sensorthreshold.tim_m;
	// MyRTC_Time[5]=Sensorthreshold.tim_s;

}
/**
  * @brief  从Flash更新RTC时间
  * @param  无
  * @retval 无
  */
void MyRTC_UpdateFromFlash(void)
{
    time_t time_cnt;        
    struct tm time_date;
    
    // 设置固定的日期部分
    time_date.tm_year = MyRTC_Time[0] - 1900;        
    time_date.tm_mon = MyRTC_Time[1] - 1;
    time_date.tm_mday = MyRTC_Time[2];
    
    // 检查Flash中的时间数据是否有效
    if(rBuf[15]==0xFFFF || rBuf[16]==0xFFFF || rBuf[17]==0xFFFF)
    {
        // Flash中无有效数据，使用当前值
        time_date.tm_hour = Sensorthreshold.tim_h;
        time_date.tm_min = Sensorthreshold.tim_m;
        time_date.tm_sec = Sensorthreshold.tim_s;
    }
    else
    {
        // 使用Flash中保存的时间更新
        time_date.tm_hour = rBuf[15];
        time_date.tm_min = rBuf[16];
        time_date.tm_sec = rBuf[17];
        
        // 同时更新Sensorthreshold中的时间
        Sensorthreshold.tim_h = rBuf[15];
        Sensorthreshold.tim_m = rBuf[16];
        Sensorthreshold.tim_s = rBuf[17];
    }
    
    // 转换时间并设置RTC
    time_cnt = mktime(&time_date) - 8 * 60 * 60;    
    RTC_SetCounter(time_cnt);                        
    RTC_WaitForLastTask();
}