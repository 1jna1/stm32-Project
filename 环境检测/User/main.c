/**
 ****************************************************************************************************
 * @file        main.c
 * @author      jna
 * @date        2025-07-24
 * @brief       环境检测
 * @email       2944309620@qq.com
 ****************************************************************************************************
 * @attention
 *
 * 实验平台:STM32F103ZET6开发板
 *
 ****************************************************************************************************
 */
#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "DHT11.h"
#include "MyRTC.h"
#include "Timer.h"
#include "Key.h"
#include "Motor.h"
#include "Serial.h"

//temp 温度 send_temp 通过串口发送的温度值 湿度同理 KeyNum 按键值 temp_high 高温阈值
uint8_t temp,send_temp,send_humidity,humidity,KeyNum,temp_high=22;
static int8_t Speed;  //直流电机转速

int main(void)
{
	
    OLED_Init();
	Timer_Init();
	Motor_Init();
	Key_Init();
	Serial_Init();
	
	MyRTC_Init();
	MyRTC_SetTime();
	
	OLED_ShowString(1,1,"Date:    -  -");
	OLED_ShowString(2,1,"Time:  :  :");
	OLED_ShowString(3,1,"temper:  C");
	OLED_ShowString(4,1,"humidity:  %");
	
	while(1)
	{	
		KeyNum=Key_GetNum();
		MyRTC_ReadTime();
			
		OLED_ShowNum(1,6,MyRTC_Time[0],4);
		OLED_ShowNum(1,11,MyRTC_Time[1],2);
		OLED_ShowNum(1,14,MyRTC_Time[2],2);
		OLED_ShowNum(2,6,MyRTC_Time[3],2);
		OLED_ShowNum(2,9,MyRTC_Time[4],2);
		OLED_ShowNum(2,12,MyRTC_Time[5],2);
		
		if(temp!=0&&humidity!=0)
		{
			if(send_temp!=temp||send_humidity!=humidity)
			{
				Serial_SendString("temper:");
				Serial_SendNumber(temp,2);
				Serial_SendString("C\r\n");

				Serial_SendString("humidity:");
				Serial_SendNumber(humidity,2);
				Serial_SendString("%\r\n");					
			}
			send_temp=temp;
			send_humidity=humidity;
			OLED_ShowNum(3,8,temp,2);
			OLED_ShowNum(4,10,humidity,2);				
		
		}

		if(temp>temp_high)
		{
			Motor_SetSpeed(100);
		}
		else
		{
			Motor_SetSpeed(0);
		}
		
		if(KeyNum==1)
		{
			Speed+=20;
			Motor_SetSpeed(Speed);
			if(Speed>100)
			{
				Speed=-100;
			}
		}
	}
}

void TIM1_UP_IRQHandler(void)  //每30秒测一次温湿度
{
	if(TIM_GetITStatus(TIM1,TIM_IT_Update)==SET)
	{
		DHT11_ReadData(&temp,&humidity);    //读取温湿度
		
		TIM_ClearITPendingBit(TIM1,TIM_IT_Update);
	}
}
