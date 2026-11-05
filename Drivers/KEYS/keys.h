//
// Created by druee on 23.10.2026.
//

#ifndef SW_LTS_STM_KEYS_H
#define SW_LTS_STM_KEYS_H
#include "stm32f4xx_hal.h"
typedef enum
{
    RISING,
    FALLING
}slope_t;
#define DEBOUNCETIME 5

class key
{
public:
    key(GPIO_TypeDef *GPIOx,uint16_t GPIOpin);
    void serviceKey();
    bool hasTriggered(slope_t slope);
    bool isOn();

private:
    GPIO_TypeDef *_port;
    uint16_t _pin;
    bool rawState=false;
    bool lastRawState=false;
    bool stableState=false;
    bool lastStableState=false;
    uint8_t debounceCounter=0;
    uint8_t triggered=2;

};
#endif //SW_LTS_STM_KEYS_H