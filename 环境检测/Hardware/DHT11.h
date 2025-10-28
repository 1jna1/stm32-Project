#ifndef __DHT11_H__
#define __DHT11_H__

void DHT11_Start(void);
uint8_t DHT11_Check(void);
uint8_t DHT11_ReadBit(void);
uint8_t DHT11_ReadByte(void);
uint8_t DHT11_ReadData(uint8_t *temp,uint8_t *humidity);

#endif
