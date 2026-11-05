//
// Created by druee on 05.11.2026.
//

#ifndef SW_LTS_STM_NEOPIXEL_H
#define SW_LTS_STM_NEOPIXEL_H
#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f4xx_hal.h"
#include <stdbool.h>

    typedef union {
        struct __attribute__((packed)) {
            uint8_t green;
            uint8_t red;
            uint8_t blue;
        };
        uint8_t data[3];
    } neopixel_color_t;

    typedef struct {
        uint16_t logic_zero;
        uint16_t logic_one;
        uint16_t reset_pulse_length;
    } neopixel_timing_t;

    typedef struct {
        TIM_HandleTypeDef *htim;
        uint8_t channel;
        uint16_t num_leds;
        uint32_t *dma_buffer;
        uint16_t dma_buffer_length;
        neopixel_timing_t timing;
        volatile bool dma_active;
    } neopixel_t;

    extern uint8_t neopixel_init(neopixel_t* neopixel, TIM_HandleTypeDef *htim, uint8_t channel, uint16_t num_leds);
    extern uint8_t neopixel_deinit(neopixel_t* neopixel);
    extern void neopixel_update(neopixel_t* neopixel);
    extern void neopixel_dma_finished(neopixel_t* neopixel, const TIM_HandleTypeDef *htim);
    extern uint8_t neopixel_set_color(neopixel_t* neopixel, uint16_t index, neopixel_color_t color, bool update);
    extern uint8_t neopixel_fill(neopixel_t* neopixel, neopixel_color_t color, bool update);
    extern uint8_t neopixel_off(neopixel_t* neopixel, bool update);



#ifdef __cplusplus
}
#endif
#endif //SW_LTS_STM_NEOPIXEL_H