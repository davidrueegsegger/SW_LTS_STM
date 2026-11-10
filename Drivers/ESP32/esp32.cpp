//
// Created by druee on 22.10.2026.
//

#include "esp32.h"
#include "main.h"
#include <cstdio>


esp32::esp32(UART_HandleTypeDef* huart)
{
    _huart=huart;

}
void esp32::sendDouble(double value,uint8_t state)
{
    char buffer[40];
    unsigned int len=std::snprintf(buffer,sizeof(buffer),"%i %.2f\r\n",state,value);
    if (len>0&&len<sizeof(buffer))
    {
        HAL_UART_Transmit(_huart,reinterpret_cast<uint8_t*>(buffer),static_cast<uint16_t>(len),HAL_MAX_DELAY);
    }
}
