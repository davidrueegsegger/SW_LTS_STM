#include "delay.h"
#include "main.h"  // Enthält htim2, falls CubeMX diese Datei erzeugt

extern TIM_HandleTypeDef htim3;

void usDelay(uint32_t waitTime)
{
    uint32_t start = __HAL_TIM_GET_COUNTER(&htim3);
    while ((__HAL_TIM_GET_COUNTER(&htim3) - start) < waitTime)
    {
    }
}