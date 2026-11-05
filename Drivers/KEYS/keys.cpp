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
    printf("Key initialized\n\r");
}
void key::serviceKey()
{
    if (HAL_GPIO_ReadPin(_port,_pin)==GPIO_PIN_SET)
    {
        rawState=false;
    }
    else
    {
        rawState=true;
    }

    if (rawState!=lastRawState)
    {
        lastRawState=rawState;
        debounceCounter=0;
    }
    else if (debounceCounter<DEBOUNCETIME)
    {
        debounceCounter++;
        if (debounceCounter==DEBOUNCETIME&&stableState!=rawState)
        {
            stableState=rawState;
        }
    }
    if (lastStableState!=stableState)
    {
        if (stableState==0)
        {
            triggered=0;//fallende Flanke
        }
        else
        {
            triggered=1;//steigende flanke
        }
    }
    else
    {
        triggered=2;//keine flanke
    }
    lastStableState=stableState;

}
bool key::hasTriggered(slope_t slope)
{
    if (((triggered==1)&&(slope==RISING))||((triggered==0)&&(slope==FALLING)))
    {
        return true;
    }
    return false;
}
bool key::isOn()
{
   return stableState;
}



