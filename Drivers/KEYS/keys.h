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
#define DEBOUNCETIME 30

class key
{
public:
    key(GPIO_TypeDef *GPIOx,uint16_t GPIOpin);
    void init();
    void interrupt();
    void serviceKey();

    bool hasTriggered(slope_t slope);
    bool isOn();

private:
    GPIO_TypeDef *_port;
    uint16_t _pin;

    volatile bool stableState=false;
    volatile bool risingTriggered=false;
    volatile bool fallingTriggered=false;

    uint32_t lastInterruptTime=0;

};
#endif //SW_LTS_STM_KEYS_H