#include "stm32f10x.h"
#include "beep.h"
#include "usart.h"
#include "delay.h"
#include "oled.h"
#include "key.h"
#include "Modules.h"
#include "TIM2.h"
#include "adcx.h"
#include "flash.h"
#include "fan.h"
#include "ds18b20.h"
#include "jdq.h"
#include "hw.h"
#include "servo.h"
#include "tds.h"
#include "water.h"
#include "usart3.h"
#include "usart2.h"
#include "stdio.h"
#include "string.h"
#include "MyRTC.h"
#include "time.h"

 

#define KEY_Long1	11

#define KEY_1	1
#define KEY_2	2
#define KEY_3	3
#define KEY_4	4

#define FLASH_START_ADDR	0x0801f000	//写入的起始地址

SensorModules sensorData;								//声明传感器数据结构体变量
SensorThresholdValue Sensorthreshold;		//声明传感器阈值结构体变量
DriveModules driveData;									//声明驱动器状态结构体变量
BluetoothModules bluetoothData;
	
extern uint16_t MyRTC_Time[];
extern uint8_t usart2_rx_buf[USART2_RX_BUF_SIZE] ;
extern uint16_t usart2_rx_len ;

uint8_t mode = 1;	//系统模式  1自动  2手动  3设置
u8 dakai;//串口3使用的传递变量
u8 Flag_dakai;//串口3接收标志位
 uint16_t wBuf[18] = {0};
 uint16_t rBuf[18] = {0};
uint8_t key1num=0;//按键1计数
uint8_t gb_flag=0;//系统设置光标标志位
 uint8_t zdduoji_flag=0;

//系统静态变量
static uint8_t count_a = 1;  //自动模式按键数
static uint8_t count_m = 1;  //手动模式按键数
static uint8_t count_s = 1;	 //设置模式按键数
uint8_t time_set_flag=0;//进入时间设置标志位							
uint8_t time1_set_flag=0;//提醒时1间设置标志位
uint8_t time2_set_flag=0;//提醒时2间设置标志位
uint8_t time3_set_flag=0;//提醒时3间设置标志位
/**
  * @brief  显示菜单内容
  * @param  无
  * @retval 无
  */
enum 
{
	AUTO_MODE = 1,
	MANUAL_MODE,
	SETTINGS_MODE//
	
}MODE_PAGES;

/**
  * @brief  显示菜单1的固定内容
  * @param  无
  * @retval 无
  */
void OLED_autoPage1(void)		//自动模式菜单第一页
{
	//显示时间

	
	OLED_ShowChinese(0,0,50,16,1); 	
	OLED_ShowChinese(16,0,51,16,1);	
	OLED_ShowChar(32,0,':',16,1);



	//温度
	OLED_ShowChinese(0,16,52,16,1); 	//环
	OLED_ShowChinese(16,16,53,16,1);	//境
	OLED_ShowChar(32,16,':' ,16,1);
 
	
	OLED_Refresh();
	
}
void OLED_autoPage2(void)   //自动模式菜单第二页
{
	//提醒时间1
	OLED_ShowChinese(0,0,67,16,1);	
	OLED_ShowChinese(16,0,68,16,1);
	OLED_ShowNum(32,0,1,1,16,1);
	OLED_ShowChar(40,0,':',16,1); 

	
	OLED_Refresh();
}

void SensorDataDisplay1(void)		//传感器数据显示第一页
{
	//显示温度数据
	OLED_ShowNum(48,16,sensorData.temp,2,16,1);

	//显示TDS数据
	OLED_ShowNum(104,16,(uint16_t)sensorData.TDS,3,16,1);
 
	
	//显示杯盖状态  
	if(driveData.water_flag==1  || (driveData.drink_flag==1 && driveData.water_flag==0))
	{
		OLED_ShowChinese(48,48,62,16,1);
		OLED_ShowChinese(64,48,63,16,1);
	}

	if(driveData.drink_flag==0 && driveData.water_flag==0 && driveData.HW == 0)
	{
		OLED_ShowChinese(48,48,60,16,1);
		OLED_ShowChinese(64,48,61,16,1);
	}
	
}

void SensorDataDisplay2(void)		//传感器数据显示第二页
{

	
	 
	OLED_ShowNum(48,32,Sensorthreshold.time3_h,2,16,1);
	OLED_ShowChar(64,32,':',16,1);
	OLED_ShowNum(72,32,Sensorthreshold.time3_m,2,16,1);
	OLED_ShowChar(88,32,':',16,1);
	OLED_ShowNum(96,32,Sensorthreshold.time3_s,2,16,1);
		

}

/**
  * @brief  显示手动模式设置界面1
  * @param  无
  * @retval 无
  */
void OLED_manualPage1(void)
{
	//杯盖
	OLED_ShowChinese(16,0,56,16,1);	
	OLED_ShowChinese(32,0,57,16,1);	
	OLED_ShowChar(64,0,':',16,1);
 


}

/**
  * @brief  显示手动模式设置界面2
  * @param  无
  * @retval 无
  */
void OLED_manualPage2(void)
{
	//显示“加湿器”
	OLED_ShowChinese(16,0,35,16,1);	
	OLED_ShowChinese(32,0,36,16,1);	
 

	OLED_ShowChar(64,16,':',16,1);
}

/**
  * @brief  显示手动模式设置参数界面1
  * @param  无
  * @retval 无
  */
void ManualSettingsDisplay1(void)
{ 
	
	if(driveData.JR)
	{
		OLED_ShowChinese(96,32,40,16,1); 	//开
	}
	else
	{
		OLED_ShowChinese(96,32,42,16,1); 	//关
	}
	
}


/**
  * @brief  显示系统阈值设置界面1
  * @param  无
  * @retval 无
  */
void OLED_settingsPage1(void)
{
	//系统时间
	OLED_ShowChinese(16,0,74,16,1);	
	OLED_ShowChinese(32,0,75,16,1);	
	OLED_ShowChinese(48,0,50,16,1);	
	OLED_ShowChinese(64,0,51,16,1);	
	OLED_ShowChar(80,0,':',16,1);
	OLED_ShowString(88,0,"xxx",16,1);
//	OLED_ShowChar(88,0,'x',16,1);
//	OLED_ShowChar(96,0,'x',16,1);
//	OLED_ShowChar(104,0,'x',16,1);
 

	
}

void OLED_settingsPage2(void)
{
		//提醒时间1
	OLED_ShowChinese(16,0,67,16,1);	
	OLED_ShowChinese(32,0,68,16,1);
	OLED_ShowChar(48,0,'1',16,1);
	OLED_ShowChar(56,0,':',16,1);
 

}
//系统设置时间界面
void SettingsTimeDisplay(void)
{
	//系统时间
	OLED_ShowChinese(32,0,74,16,1);	
	OLED_ShowChinese(48,0,75,16,1);	
	OLED_ShowChinese(64,0,50,16,1);
	OLED_ShowChinese(80,0,51,16,1);
	OLED_ShowChar(96,0,':',16,1);

}


void SettingsThresholdDisplay1(void)
{
	//显示系统时间
	// OLED_ShowNum(56,0, Sensorthreshold.tim_h, 2,16,1);
	// OLED_ShowChar(72,0,':',16,1);
	// OLED_ShowNum(80,0, Sensorthreshold.tim_m, 2,16,1);
	// OLED_ShowChar(96,0,':',16,1);
	// OLED_ShowNum(104,0, Sensorthreshold.tim_s, 2,16,1);

	//显示温度上限数值
	OLED_ShowNum(90, 16, Sensorthreshold.temp_up, 2,16,1);
}

void SettingsThresholdDisplay2(void)
{
	//显示TIM1
	OLED_ShowNum(64,0, Sensorthreshold.time1_h, 2,16,1);
	OLED_ShowChar(80,0,':',16,1);
	OLED_ShowNum(88,0, Sensorthreshold.time1_m, 2,16,1);
	OLED_ShowChar(104,0,':',16,1);
	OLED_ShowNum(112,0, Sensorthreshold.time1_s	, 2,16,1);


 
}
//显示时间
void DisplayTime(void)
{
	OLED_ShowNum(32,32, Sensorthreshold.tim_h, 2,16,1);
	OLED_ShowChar(48,32,':',16,1);
 
}


	
/**
  * @brief  记录自动模式界面下按KEY2的次数
  * @param  无
  * @retval 返回次数
  */
uint8_t SetAuto(void)  
{
	if(KeyNum == KEY_2)
	{
		KeyNum = 0;
		count_a++;
		if (count_a > 2)
		{
			count_a = 1;
		}
		OLED_Clear();
	}
	return count_a;
}

/**
  * @brief  记录手动模式界面下按KEY2的次数
  * @param  无
  * @retval 返回次数
  */
uint8_t SetManual(void)  
{

	if(KeyNum == KEY_2)
	{
		KeyNum = 0;
		count_m++;
		if (count_m > 3)   // 只循环前三行
        {
            count_m = 1;
        }
	}
	return count_m;
}

/**
  * @brief  记录阈值界面下按KEY2的次数
  * @param  无
  * @retval 返回次数
  */
 uint8_t set_flag=0;//进入设置标志位
 uint8_t n=1;
uint8_t SetSelection(void)
{
	if(KeyNum == KEY_2)
	{
		KeyNum = 0;
		count_s++;
			if(count_s >3 && time_set_flag == 1 && n==1) //时间设置时只循环前三行
			{
				count_s = 1;
			}

			if(count_s >7 && time1_set_flag == 1) //提醒时间1设置时只循环前三行
			{
				count_s = 5;
				
	 
	}
	
		if(count_s==1 && KeyNum == KEY_3 && set_flag==0)
		{
			set_flag=1;
			KeyNum=0;
			OLED_Clear();
			time_set_flag=1;//进入时间设置标志位
			n=1;
		}
	}



	return count_s;
}


/**
  * @brief  显示手动模式界面的选择符号
  * @param  num 为显示的位置
  * @retval 无
  */
void OLED_manualOption(uint8_t num)
{
	switch(num)
	{
		case 1:	
			OLED_ShowChar(0, 0,'>',16,1);
			OLED_ShowChar(0,16,' ',16,1);
			OLED_ShowChar(0,32,' ',16,1);
			OLED_ShowChar(0,48,' ',16,1);
			break;
		case 2:	
			OLED_ShowChar(0, 0,' ',16,1);
			OLED_ShowChar(0,16,'>',16,1);
			OLED_ShowChar(0,32,' ',16,1);
			OLED_ShowChar(0,48,' ',16,1);
			break;
	 
	}
}

/**
  * @brief  显示阈值界面的选择符号
  * @param  num 为显示的位置
  * @retval 无
  */
void OLED_settingsOption(uint8_t num)
{
	switch(num)
	{
		case 1:	
		if(count_s==1 && time_set_flag == 0)
		{
			OLED_ShowChar(0, 0,'>',16,1);
			OLED_ShowChar(0,16,' ',16,1);
			OLED_ShowChar(0,32,' ',16,1);
			OLED_ShowChar(0,48,' ',16,1);

		}
		if(count_s==1 && time_set_flag == 1)
		{
				gb_flag=1;
				OLED_ShowChar(40,16,'v',16,1);
				OLED_ShowChar(64,16,' ',16,1);
				OLED_ShowChar(88,16,' ',16,1);
				// OLED_ShowNum(32,16, Sensorthreshold.tim_h, 2,16,0);
		}

			break;

		    
		default: break;
	}
}

/**
  * @brief  自动模式控制函数
  * @param  无
  * @retval 无
  */
void AutoControl(void)
{
	//有水才能开风扇
	if(sensorData.temp>Sensorthreshold.temp_up && sensorData.water==0)
		driveData.FS = 1;
	else
		driveData.FS = 0;

	 


}

/**
  * @brief  手动模式控制函数
  * @param  无
  * @retval 无
  */
void ManualControl(uint8_t num)
{
	switch(num)
	{
		case 1:	
			//显示外设开关
			if(KeyNum == KEY_3)
				
				driveData.Servo_On = 1;
			if(KeyNum == KEY_4)
			
				driveData.Servo_On = 0;

			break;
		 
		
	
		default: break;
	}

}

/**
  * @brief  控制函数
  * @param  无
  * @retval 无
  */
 uint8_t i=0;//喝水提醒标志位
uint8_t drink_time=0;//喝水提醒计时
uint8_t drink_time_flag=0;//喝水提醒计时标志位
uint8_t water_time=0;//缺水提醒计时
uint8_t water_time_flag=0;//缺水提醒计时标志位

void Control_Manager(void)
{
	
	//提醒喝水(且有水的情况下)或者缺水  打开杯盖
	if((driveData.drink_flag	==1 && driveData.water_flag==0) || driveData.water_flag==1)
	{
		Servo_SetAngle(90);
		zdduoji_flag=1;
	}
	// 关盖条件：播报已停止 且 没有检测到红外（人已离开）
else if(drink_time_flag == 0 && driveData.HW == 0)
{
    Servo_SetAngle(0);   // 关盖
    zdduoji_flag = 0;
	
}

 

	if(driveData.beep_flag)
	{
		BEEP_On();
	}
	else
	{
		BEEP_Off();
	}



// 喝水提醒  提醒时间到，请您喝水
//有水才进行提醒喝水
if(driveData.drink_flag && driveData.water_flag == 0)
{

	  
}
	// 关闭杯盖
	if (i==1 && driveData.drink_flag==0 && driveData.HW==0)
	{
		i=0;
		// Servo_SetAngle
		driveData.Servo_On=0;
	}

	
	//缺水提醒  水位低，请加水
	if(driveData.water_flag)
	{
		static uint8_t elapsed_sec = 0;  // 累计流逝的秒数
		static uint8_t last_sec = 0;     // 上一次的秒数
		 
		 

	}
	else
	{
		
	}
	
}

/**
  * @brief  阈值设置函数
  * @param  无
  * @retval 无
  */

 
 
void ThresholdSettings(uint8_t num)
{
	switch (num)
	{
		 

		case 1:
			static uint16_t m=0;//承接 Sensorthreshold.tim_m的值 如果发送变化刷新MyRTC_SetTime
			if(count_s==2 && time_set_flag == 1)
			{
				if (KeyNum == KEY_3)
				{
					KeyNum = 0;
					Sensorthreshold.tim_m += 1;
				
					if (Sensorthreshold.tim_m > 59)
					{
						Sensorthreshold.tim_m = 0;
						
					}
					DisplayTime(); 
				}
				else if (KeyNum == KEY_4)
				{
					KeyNum = 0;
					if(Sensorthreshold.tim_m==0)
					{
						Sensorthreshold.tim_m=59;
					}
					else
					{
						Sensorthreshold.tim_m -= 1;
					}	
					DisplayTime(); 		
				}	

			}

			if(m!=Sensorthreshold.tim_m)
		{
					m=Sensorthreshold.tim_m;
					MyRTC_SetTime();
				}


			if(count_s==2 && time_set_flag == 0)
			{
				if (KeyNum == KEY_3)
			{
				KeyNum = 0;
				
				
				Sensorthreshold.temp_up += 1;
				if (Sensorthreshold.temp_up > 99)
				{
					Sensorthreshold.temp_up = 0;
				}
			}
			else if (KeyNum == KEY_4)
			{
				KeyNum = 0;

				if(Sensorthreshold.temp_up > Sensorthreshold.temp_down)
				{
					Sensorthreshold.temp_up -= 1;
				}	
				if(Sensorthreshold.temp_up==0)
				{
					Sensorthreshold.temp_up=99;
				}
							
			}	
			}	
			
			
			break;
		case 3:
				static uint16_t s=0;//承接 Sensorthreshold.tim_s的值 如果发送变化刷新MyRTC_SetTime
			//设置系统时间
			//秒
			if(count_s==3 && time_set_flag == 1)
			{
				if (KeyNum == KEY_3)
			{
				KeyNum = 0;
				Sensorthreshold.tim_s += 1;
				
				if (Sensorthreshold.tim_s > 59)
				{
					Sensorthreshold.tim_s = 0;
					
				}
				DisplayTime(); 
			}
			else if (KeyNum == KEY_4)
			{
				KeyNum = 0;
				if(Sensorthreshold.tim_s==0)
				{
					Sensorthreshold.tim_s=59;
				}
				else
				{
					Sensorthreshold.tim_s -= 1;
				}	
				DisplayTime(); 		
			}
			}
			//温度下限
			if(count_s==3 && time_set_flag == 0)
			{
				if (KeyNum == KEY_3)
			{
				KeyNum = 0;
				if(Sensorthreshold.temp_down < Sensorthreshold.temp_up)
				{
					Sensorthreshold.temp_down += 1;
				}
				if (Sensorthreshold.temp_down > 99)
				{
					Sensorthreshold.temp_down = 0;
				}
			}
			else if (KeyNum == KEY_4)
			{
				KeyNum = 0;
				if(Sensorthreshold.temp_down==0)
				{
					Sensorthreshold.temp_down=99;
				}
				else
				{
					Sensorthreshold.temp_down -= 1;
				}
				
			}

			}	
			if(s!=Sensorthreshold.tim_s)
				{
					s=Sensorthreshold.tim_s;
					MyRTC_SetTime();
				}

			
			break;
		//TDS上限
		case 4:
			if (KeyNum == KEY_3)
			{
				KeyNum = 0;
				Sensorthreshold.TDS_up += 10;
				if (Sensorthreshold.TDS_up > 1000)
				{
					Sensorthreshold.TDS_up = 0;
				}
			}
			else if (KeyNum == KEY_4)
			{
				KeyNum = 0;

				if(Sensorthreshold.TDS_up==0)
				{
					Sensorthreshold.TDS_up=1000;
				}
				else
				{
					Sensorthreshold.TDS_up -= 10;
					
				}
			}
			break;
		//提醒时间1H






		case 5:
			if (KeyNum == KEY_3&& time1_set_flag == 1)
			{
				KeyNum = 0;
				Sensorthreshold.time1_h += 1;
				if (Sensorthreshold.time1_h > 23)
				{
					Sensorthreshold.time1_h = 0;
				}
			}
			else if (KeyNum == KEY_4 && time1_set_flag == 1)
			{
				KeyNum = 0;
				if(Sensorthreshold.time1_h==0)
				{
					Sensorthreshold.time1_h=23;
				}
				else
				{
					Sensorthreshold.time1_h -= 1;
				}

			}

			if (KeyNum == KEY_3&& time2_set_flag == 1)
			{
				KeyNum = 0;
				Sensorthreshold.time2_h += 1;
				if (Sensorthreshold.time2_h > 23)
				{
					Sensorthreshold.time2_h = 0;
				}
			}
			else if (KeyNum == KEY_4 && time2_set_flag == 1)
			{
				KeyNum = 0;
				if(Sensorthreshold.time2_h==0)
				{
					Sensorthreshold.time2_h=23;
				}
				else
				{
					Sensorthreshold.time2_h -= 1;
				}

			}

			if (KeyNum == KEY_3&& time3_set_flag == 1)
			{
				KeyNum = 0;
				Sensorthreshold.time3_h += 1;
				if (Sensorthreshold.time3_h > 23)
				{
					Sensorthreshold.time3_h = 0;
				}
			}
			else if (KeyNum == KEY_4 && time3_set_flag == 1)
			{
				KeyNum = 0;
				if(Sensorthreshold.time3_h==0)
				{
					Sensorthreshold.time3_h=23;
				}
				else
				{
					Sensorthreshold.time3_h -= 1;
				}

			}




			break;
		//提醒时间1M
		case 6:
			if (KeyNum == KEY_3 && time1_set_flag == 1)
			{
				KeyNum = 0;
				Sensorthreshold.time1_m += 1;
				if (Sensorthreshold.time1_m > 59)
				{
					Sensorthreshold.time1_m = 0;
				}
			}
			else if (KeyNum == KEY_4 && time1_set_flag == 1)
			{
				KeyNum = 0;
				if(Sensorthreshold.time1_m==0)
				{
					Sensorthreshold.time1_m=59;
				}
				else
				{
					Sensorthreshold.time1_m -= 1;
				}			
			}
			if (KeyNum == KEY_3 && time2_set_flag == 1)
			{
				KeyNum = 0;
				Sensorthreshold.time2_m += 1;
				if (Sensorthreshold.time2_m > 59)
				{
					Sensorthreshold.time2_m = 0;
				}
			}
			else if (KeyNum == KEY_4 && time2_set_flag == 1)
			{
				KeyNum = 0;
				if(Sensorthreshold.time2_m==0)
				{
					Sensorthreshold.time2_m=59;
				}
				else
				{
					Sensorthreshold.time2_m -= 1;
				}			
			}
			if (KeyNum == KEY_3 && time3_set_flag == 1)
			{
				KeyNum = 0;
				Sensorthreshold.time3_m += 1;
				if (Sensorthreshold.time3_m > 59)
				{
					Sensorthreshold.time3_m = 0;
				}
			}
			else if (KeyNum == KEY_4 && time3_set_flag == 1)
			{
				KeyNum = 0;
				if(Sensorthreshold.time3_m==0)
				{
					Sensorthreshold.time3_m=59;
				}
				else
				{
					Sensorthreshold.time3_m -= 1;
				}			
			}



			break;
		//提醒时间1S
		case 7:
			if (KeyNum == KEY_3 && time1_set_flag == 1)
			{
				KeyNum = 0;
				Sensorthreshold.time1_s += 1;
				if (Sensorthreshold.time1_s > 59)
				{
					Sensorthreshold.time1_s = 0;
				}
			}
			else if (KeyNum == KEY_4 && time1_set_flag == 1)
			{
				KeyNum = 0;
				if(Sensorthreshold.time1_s==0)
				{
					Sensorthreshold.time1_s=59;
				}
				else
				{
					Sensorthreshold.time1_s -= 1;
				}			
			}

			if (KeyNum == KEY_3 && time2_set_flag == 1)
			{
				KeyNum = 0;
				Sensorthreshold.time2_s += 1;
				if (Sensorthreshold.time2_s > 59)
				{
					Sensorthreshold.time2_s = 0;
				}
			}
			else if (KeyNum == KEY_4 && time2_set_flag == 1)
			{
				KeyNum = 0;
				if(Sensorthreshold.time2_s==0)
				{
					Sensorthreshold.time2_s=59;
				}
				else
				{
					Sensorthreshold.time2_s -= 1;
				}			
			}

			if (KeyNum == KEY_3 && time3_set_flag == 1)
			{
				KeyNum = 0;
				Sensorthreshold.time3_s += 1;
				if (Sensorthreshold.time3_s > 59)
				{
					Sensorthreshold.time3_s = 0;
				}
			}
			else if (KeyNum == KEY_4 && time3_set_flag == 1)
			{
				KeyNum = 0;
				if(Sensorthreshold.time3_s==0)
				{
					Sensorthreshold.time3_s=59;
				}
				else
				{
					Sensorthreshold.time3_s -= 1;
				}			
			}
			break;

		default: break;
	}
}


void flash_read(void)
{

	//读取flash中存储的传感器阈值
	FLASH_ReadBuf(USER_PAGE_ADDR, rBuf, 18);
	


	if(rBuf[0]==0xFFFF)
	{
		Sensorthreshold.tim_h =12;
	}
	else
	{
		Sensorthreshold.tim_h = rBuf[0];	//从指定页的地址读FLASH
	}
	if(rBuf[1]==0xFFFF)
	{
		Sensorthreshold.tim_m =0;
	}
	else
	{
		Sensorthreshold.tim_m = rBuf[1];	//从指定页的地址读FLASH
	}
	if(rBuf[2]==0xFFFF)
	{
		Sensorthreshold.tim_s =0;
	}
	else
	{
		Sensorthreshold.tim_s = rBuf[2];	//从指定页的地址读FLASH
	}
	if(rBuf[3]==0xFFFF)
	{
		Sensorthreshold.time1_h =12;
	}
	else
	{
		Sensorthreshold.time1_h = rBuf[3];	//从指定页的地址读FLASH
	}
	if(rBuf[4]==0xFFFF)
	{
		Sensorthreshold.time1_m =1;
	}
	else
	{
		Sensorthreshold.time1_m = rBuf[4];	//从指定页的地址读FLASH
	}
	if(rBuf[5]==0xFFFF)
	{
		Sensorthreshold.time1_s =0;
	}
	else
	{
		Sensorthreshold.time1_s = rBuf[5];	//从指定页的地址读FLASH
	}
	if(rBuf[6]==0xFFFF)
	{
		Sensorthreshold.time2_h =12;
	}
	else
	{
		Sensorthreshold.time2_h = rBuf[6];	//从指定页的地址读FLASH
	}

	if(rBuf[7]==0xFFFF)
	{
		Sensorthreshold.time2_m =2;
	}
	else
	{
		Sensorthreshold.time2_m = rBuf[7];	//从指定页的地址读FLASH
	}
	if(rBuf[8]==0xFFFF)
	{
		Sensorthreshold.time2_s =0;
	}
	else
	{
		Sensorthreshold.time2_s = rBuf[8];	//从指定页的地址读FLASH
	}
	if(rBuf[9]==0xFFFF)
	{
		Sensorthreshold.time3_h =12;
	}
	else
	{
		Sensorthreshold.time3_h = rBuf[9];	//从指定页的地址读FLASH
	}
	if(rBuf[10]==0xFFFF)
	{
		Sensorthreshold.time3_m =3;
	}
	else
	{
		Sensorthreshold.time3_m = rBuf[10];	//从指定页的地址读FLASH
	}
	if(rBuf[11]==0xFFFF)
	{
		Sensorthreshold.time3_s =0;
	}
	else
	{
		Sensorthreshold.time3_s = rBuf[11];	//从指定页的地址读FLASH
	}
	if(rBuf[12]==0xFFFF)
	{
		Sensorthreshold.temp_up =27;
	}
	else
	{
		Sensorthreshold.temp_up = rBuf[12];	//从指定页的地址读FLASH
	}
	if(rBuf[13]==0xFFFF)
	{
		Sensorthreshold.temp_down =25;
	}
	else
	{
		Sensorthreshold.temp_down = rBuf[13];	//从指定页的地址读FLASH
	}
	if(rBuf[14]==0xFFFF)
	{
		Sensorthreshold.TDS_up =200;
	}
	else
	{
		Sensorthreshold.TDS_up = rBuf[14];	//从指定页的地址读FLASH
	}
	MyRTC_UpdateFromFlash();
}



/**
 * @brief  数据处理函数：解析接收的数据并执行对应操作
 * @param  无
 * @retval 无
 */
uint8_t buf[2]={0};
void USART2_ProcessData(void)
{
    uint16_t len = USART2_GetRxLen();
    if (len == 0) return;

    uint8_t *data = USART2_GetRxBuf();
		buf[0]=data[0];
    

 if(data[0] == 'A')
    {
        if(mode == AUTO_MODE)
        {
            mode = MANUAL_MODE;
            count_m = 1;  // 重置手动模式页面为第一页
            KeyNum = 0;   // 重置按键值
            OLED_Clear();
					
				if(zdduoji_flag==1)
				{
					driveData.Servo_On = 1;
				}
				else
				{
					driveData.Servo_On = 0;
				}
					
					
        }
        else if(mode == MANUAL_MODE)
        {
            mode = AUTO_MODE;  // 改为切换回自动模式,而不是系统设置
            count_a = 1;  // 重置自动模式页面为第一页
            KeyNum = 0;   // 重置按键值
            OLED_Clear();
        }
        
    }


    if (data[0] == 'B' && mode==MANUAL_MODE )
{
	if(driveData.Servo_On==0)
	{
		driveData.Servo_On = 1;
	}
	else
	{
		driveData.Servo_On = 0;
	}


}
else if (data[0] == 'C' && mode==MANUAL_MODE) //缺水时风扇不能打开
{
	if(driveData.FS==0)
	{
		driveData.FS = 1;
	}
	else
	{
		driveData.FS = 0;
	}


}
else if(data[0] == 'D' && mode==MANUAL_MODE) //缺水时加热不能打开
{

	if(driveData.JR==0)
	{
		driveData.JR = 1;
	}
	else
	{
		driveData.JR = 0;
	}

}
    // 其他指令
   	 else
   	 {
        USART2_SendString((uint8_t*)"未知指令，请发送1或2\r\n");
   	 }
	
    USART2_ClearRxBuf();  // 处理完成后清空缓冲区
}





short temp;
int main(void)
{ 
		wBuf[1]=59;
	
  SystemInit();//配置系统时钟为72M	
	delay_init(72);
	Key_Init();//按键初始化
	FAN_Init();//风扇初始化
	BEEP_Init();//蜂鸣器初始化
	DS18B20_Init();//温度传感器
	temp = DS18B20_Get_Temp(); // 获取温度
	WATER_Init();//水位传感器
	  
	delay_ms(1000);
	
  while (1)
  {
		SensorScan();	//获取传感器数据
		

		switch(mode)
		{
			case AUTO_MODE:
				
				if(SetAuto() ==1 )
				{
					OLED_autoPage1();	//显示主页面1固定信息
					SensorDataDisplay1();	//显示传感器1数据
					OLED_Refresh();//刷新显示
				}
				else
				{
					OLED_autoPage2();	//显示主页面2固定信息
					SensorDataDisplay2();	//显示传感器2数据
				}
				AutoControl();
				
				/*按键1按下时切换模式*/
				if (KeyNum == KEY_1)   //系统模式mode  1自动  2手动  3设置
				{
					KeyNum = 0;
					mode = MANUAL_MODE;
					count_m = 1;
					OLED_Clear();
					
					
				if(zdduoji_flag==1)
				{
					driveData.Servo_On = 1;
				}
				else
				{
					driveData.Servo_On = 0;
				}
					
				}
				
				if (KeyNum == KEY_Long1)
				{
					KeyNum = 0;
					mode = SETTINGS_MODE;
					count_s = 1;
					OLED_Clear();
					
				}
				
				Control_Manager();
				
				break;
		
				case MANUAL_MODE:
			
				
				OLED_manualOption(SetManual());//显示手动模式界面的选择符号
				OLED_manualPage1();//显示手动模式界面1固定信息
				ManualSettingsDisplay1();//显示手动模式界面1数据
				
				// 按键3控制开
				if(KeyNum == KEY_3) 
				{
						switch(SetManual())
						{
								case 1:
										driveData.Servo_On = 1;
										break;
								case 2:
										// if(sensorData.water == 0)  // 缺水时不能开启风扇
												driveData.FS = 1;
										break;
								case 3:
										// if(sensorData.water == 0)  // 缺水时不能开启加热
												driveData.JR = 1;
										break;
						}
						KeyNum = 0;
				}
				// 按键4控制关
				else if(KeyNum == KEY_4) 
				{
						switch(SetManual())
						{
								case 1:
										driveData.Servo_On = 0;
										break;
								case 2:
										driveData.FS = 0;
										break;
								case 3:
										driveData.JR = 0;
										break;
						}
						KeyNum = 0;
				}
		 
				// 退出手动模式
				if (KeyNum == KEY_1)   
				{
						KeyNum = 0;
						mode = AUTO_MODE;
						count_a = 1;
						OLED_Clear();
						OLED_Refresh();//刷新显示
				}

				break;


				
			case SETTINGS_MODE:

					OLED_settingsOption(SetSelection());	//实现阈值设置页面的选择功能
					ThresholdSettings(SetSelection());	//实现阈值调节功能	
					
				if (SetSelection() <= 4 && time_set_flag == 0)	//如果选择的是前四个选项则显示设置页面1 		
				{				
					OLED_settingsPage1();	//显示阈值设置界面1固定信息
					SettingsThresholdDisplay1();	//显示传感器阈值1数据	

				}
			 
				if(key1num==1 && KeyNum==KEY_1)
				{
					KeyNum = 0;
					key1num=0;
					if(time_set_flag == 1)
					{
						OLED_Clear();	//清屏

					}

					time_set_flag=0;
					time1_set_flag=0;
					time2_set_flag=0;
					time3_set_flag=0;
					
					set_flag=0;
					n=1;
					count_s=gb_flag;
				}
 
				default: break;
		}
  }
}
