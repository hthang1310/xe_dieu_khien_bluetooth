#ifndef INC_BLUETOOTH_H_
#define INC_BLUETOOTH_H_

#include "main.h"

extern volatile uint8_t g_bt_flag;

void Bluetooth_Init(UART_HandleTypeDef *huart);
uint8_t Bluetooth_GetData(void);

#endif 
