/**
 ****************************************************************************************************
 * @file        main.c
 * @author      jna
 * @date        2025-07-22
 * @brief       智能垃圾桶
 * @email       2944309620@qq.com
 ****************************************************************************************************
 * @attention
 *
 * 实验平台:STM32F103ZET6开发板
 *
 ****************************************************************************************************
 */
#include "stm32f10x.h"                  // Device header
#include "SG90.h"
#include "SR04.h"
#include "OLED.h"
#include "Delay.h"
#include "Serial.h"
#include <string.h>

#define  Distance_Control    

int main(void)
{
	OLED_Init();
	Serial_Init();
	OLED_ShowString(1,1,"Smart Trash Can");
	OLED_ShowString(2,1,"Distance:  cm");
	
	SG90_Init();
	
	Timer_Init();
	
	SR04_Init();
	
	char *String1="I am a Student";
	Serial_SendPacket(String1);
	
	while(1)
	{
		SR04_Trig();
		OLED_ShowNum(2,10,Distance,2);
#ifdef Distance_Control
		if(Distance<5)
		{
			SG90_SetAngle(90);
			OLED_ShowString(3,1,"Open ");
		}
		else
		{
			SG90_SetAngle(0);
			OLED_ShowString(3,1,"Close");
		}
#else
		if(Serial_RxFlag==1)
		{
//			if(strcmp(Serial_RxPacket,"Open")==0)
//			{
//				Serial_SendString("Open_OK\r\n");
//				SG90_SetAngle(90);
//				
//			}
//			else if(strcmp(Serial_RxPacket,"Close")==0)
//			{
//				Serial_SendString("Close_OK\r\n");
//				SG90_SetAngle(0);
//			    
//			}
//			else
//			{
//				Serial_SendString("Error Command\r\n");
//			}
//			Serial_RxFlag=0;
			if(RxBit==1)
			{
				Serial_SendString("Open_OK\r\n");
				SG90_SetAngle(90);
			}
			else if(RxBit==2)
			{
				Serial_SendString("Close_OK\r\n");
				SG90_SetAngle(0);		    
			}
			else
			{
				Serial_SendString("Error Command\r\n");		    
			}
			Serial_RxFlag=0;
		}
		Delay_ms(300);
#endif
	}
}
