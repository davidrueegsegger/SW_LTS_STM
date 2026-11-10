//
// Created by druee on 22.10.2026.
//

#ifndef SW_LTS_STM_ESP32_H
#define SW_LTS_STM_ESP32_H
#include "main.h"
class esp32
{
public:
    esp32(UART_HandleTypeDef *huart);
    void sendDouble(double value, uint8_t state);
private:

    UART_HandleTypeDef *_huart;
};
#endif //SW_LTS_STM_ESP32_H