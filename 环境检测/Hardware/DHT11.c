/**
 ****************************************************************************************************
 * @file        DHT11.c
 * @author      jna
 * @date        2025-07-24
 * @brief       环境检测-温湿度检测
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

void DHT11_Start(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	
	GPIO_ResetBits(GPIOB,GPIO_Pin_10);
	Delay_ms(20);
	GPIO_SetBits(GPIOB,GPIO_Pin_10);
	Delay_us(30);
}

uint8_t DHT11_Check(void)
{
	uint8_t  Num=0;
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);	
	
	while(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_10)==SET && Num<100)
	{
		Num++;
		Delay_us(1);
	}
	if(Num>=100)
	{
		return 1;
	}
	else
	{
		Num=0;
	}
	while(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_10)==RESET && Num<100)
	{
		Num++;
		Delay_us(1);
	}
	if(Num>=100)
	{
		return 1;
	}
	else
	{
		return 0;
	}
}

uint8_t DHT11_ReadBit(void)
{
	uint8_t Data=0;
	while(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_10)==SET && Data<100)
	{
		Data++;
		Delay_us(1);
	}
	Data=0;
	while(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_10)==RESET && Data<100)
	{
		Data++;
		Delay_us(1);
	}
	Delay_us(40);
	if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_10)==SET)
	{
		return 1;
	}
	else
	{
		return 0;
	}
}

uint8_t DHT11_ReadByte(void)
{
	uint8_t i,Data=0;
	for(i=0;i<8;i++)
	{
		Data<<=1;
		Data|=DHT11_ReadBit();	
	}
	return Data;
}

uint8_t DHT11_ReadData(uint8_t *temp,uint8_t *humidity)
{
	uint8_t Data[5],i;
	DHT11_Start();
	if(DHT11_Check()==0)
	{
		for(i=0;i<5;i++)
		{
			Data[i]=DHT11_ReadByte();
		}
		if(Data[0]+Data[1]+Data[2]+Data[3]==Data[4])
		{
			*humidity=Data[0];
			*temp=Data[2];
			return 0;
		}
		else
		{
			return 1;
		}
	}
	else return 1;
}

