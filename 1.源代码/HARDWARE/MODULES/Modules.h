#ifndef	__MODULES_H_
#define __MODULES_H_

#include "stm32f10x.h"                  // Device header
#include "dht11.h"
#include "adcx.h"

//传感器模块数据结构体
typedef struct
{	
	uint8_t temp;//温度	
	uint16_t water;//水位
	uint16_t servo;//舵机位置
	uint16_t HW_Off;//光电传感器关
	uint16_t HW_On;//光电传感器开
	float TDS;//TDS值
}SensorModules;




//传感器阈值结构体
typedef struct
{
	uint8_t tim_h;
	uint8_t tim_m;
	uint8_t tim_s;
	uint8_t time1_h;
	uint8_t time1_m;
	uint8_t time1_s;
	uint8_t time2_h;
	uint8_t time2_m;
	uint8_t time2_s;
	uint8_t time3_h;
	uint8_t time3_m;
	uint8_t time3_s;
	uint8_t temp_up;//温度上限
	uint8_t temp_down;//温度下限
	uint16_t TDS_up;//TDS上限

}SensorThresholdValue;

//驱动器状态结构体
typedef struct
{
	uint8_t Servo_On;	//开盖
	uint8_t FS;//风扇标准位
	uint8_t JR;//加热标准位
	uint8_t temp_beep;
	uint8_t TDS_flag;	//按键值
	uint8_t beep_flag;	//蜂鸣器标志
	//喝水标志位
	uint8_t drink_flag; //1为喝水 0为不喝水
	//水位低
	uint8_t water_flag; //1为缺水 0为水位正常
	uint8_t HW;//喝水感应
	uint8_t duoji;//舵机角度


}DriveModules;
 	
//蓝牙模块数据结构体
typedef struct{

	uint8_t A;
	uint8_t B;
	uint8_t C;
	uint8_t D;
}BluetoothModules;


extern SensorModules sensorData;			//声明传感器模块的结构体变量
extern SensorThresholdValue Sensorthreshold;	//声明传感器阈值结构体变量
extern DriveModules driveData;				//声明驱动器状态的结构体变量
extern BluetoothModules bluetoothData; //声明蓝牙模块的结构体变量
void SensorScan(void);

#endif
