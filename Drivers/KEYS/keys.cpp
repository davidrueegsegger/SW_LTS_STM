//
// Created by druee on 23.10.2026.
//

#include "keys.h"
#include "stm32f4xx_hal.h"
#include <stdio.h>

key::key(GPIO_TypeDef* GPIOx, uint16_t GPIOpin)
{
    _port=GPIOx;
    _pin=GPIOpin;

}
void key::init()
{
    stableState=(HAL_GPIO_ReadPin(_port,_pin)==GPIO_PIN_RESET);

    lastInterruptTime=HAL_GetTick()-DEBOUNCETIME;
}
void key::interrupt()
{
    uint32_t now =HAL_GetTick();
    if ((now-lastInterruptTime)<DEBOUNCETIME)
    {
        return;
    }
    bool state=(HAL_GPIO_ReadPin(_port,_pin)==GPIO_PIN_RESET);
    lastInterruptTime=now;

    if (state!=stableState)
    {
        stableState=state;
        if (state)
        {
            risingTriggered=true;
        }
        else
        {
            fallingTriggered=true;
        }
    }
}

void key::serviceKey()
{

}
bool key::hasTriggered(slope_t slope)
{
    uint32_t primask=__get_PRIMASK();
    __disable_irq();

    bool result=false;

    if (slope==RISING&&risingTriggered)
    {
        risingTriggered=false;
        result=true;
    }
    if (slope==FALLING&&fallingTriggered)
    {
        fallingTriggered=false;
        result=true;

    }
    if (!primask)
    {
        __enable_irq();
    }
    return result;
}
bool key::isOn()
{
   return stableState;
}



