#ifndef __SERIAL_H__
#define __SERIAL_H__

extern char  Serial_RxPacket[100];
extern uint8_t Serial_RxFlag;
extern uint8_t RxBit;

void Serial_Init(void);
void Serial_SendByte(uint8_t Byte);
void Serial_SendArray(uint8_t *Array,uint16_t Length);
void Serial_SendString(char *String);
void Serial_SendPacket(char *String);

#endif
