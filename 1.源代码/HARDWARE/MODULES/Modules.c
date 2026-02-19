# include "Modules.h"
#include "stdio.h"
#include  "oled.h"
#include  "tds.h"
#include "hw.h"
#include "ds18b20.h"
#include "beep.h"
#include "myrtc.h"
#include "usart2.h"
/**
  * @brief  传感器数据扫描
  * @param  无
  * @retval 无
  */

//光电传感器标志位
uint8_t LightSensorFlag = 0;
//温度传感器温度值
short TemperatureValue = 0;
//水位传感器水位值
uint16_t WaterLevelValue = 0;
//杯盖状态标志位
uint8_t CupFlag = 0;
//TDS传感器水质值
uint16_t TDSValue = 0;


void SensorScan(void)
{
  //光电传感器
	if(HW_GetData())
	{
		LightSensorFlag = 1;
		// BEEP_On();
		sensorData.HW_On = 1;
		driveData.HW=1;

	}
	else
	{
		LightSensorFlag = 0;
		// BEEP_Off();
		sensorData.HW_Off = 1;
		driveData.HW=0;
	}

  	sensorData.water = !WATER_GetData(); //水位传感器
  	sensorData.temp = DS18B20_Get_Temp()/10;		//温湿度传感器
	sensorData.TDS=TDS_GetData_PPM();//TDS传感器
	MyRTC_ReadTime();//读取时间
	USART2_ProcessData();//数据蓝牙处理函数
	USART2_SendSensorData();//蓝牙发送传感器数据
}


