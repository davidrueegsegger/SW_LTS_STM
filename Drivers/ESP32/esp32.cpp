//
// Created by druee on 22.10.2026.
//

#include "esp32.h"
#include "main.h"

esp32::esp32(UART_HandleTypeDef* huart)
{
    _huart=huart;
    init();
}
void esp32::init()
{

}
