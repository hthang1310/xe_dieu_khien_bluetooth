#include "bluetooth.h"

static UART_HandleTypeDef *g_bt_huart;
static volatile uint8_t g_rx_data;

volatile uint8_t g_bt_flag = 0;

void Bluetooth_Init(UART_HandleTypeDef *huart)
{
    g_bt_huart = huart;
    HAL_UART_Receive_IT(g_bt_huart, (uint8_t*)&g_rx_data, 1);
}

uint8_t Bluetooth_GetData(void)
{
    g_bt_flag = 0;
    return g_rx_data;
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if(huart->Instance == g_bt_huart->Instance)
    {
        g_bt_flag = 1;
        HAL_UART_Receive_IT(g_bt_huart, (uint8_t*)&g_rx_data, 1);
    }
}