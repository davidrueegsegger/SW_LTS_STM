//
// Created by lssch on 11.09.2025.
//

#include "neopixel.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>



uint8_t neopixel_init(neopixel_t* neopixel, TIM_HandleTypeDef *htim, uint8_t channel, uint16_t num_leds) {
    if (num_leds == 0) {
        //printf("num_leds must be greater than 0");
        return EXIT_FAILURE;
    }
    neopixel->htim = htim;
    neopixel->channel = channel;
    neopixel->dma_active = false;
    neopixel->num_leds = num_leds;

    // Calculate timing
    float tick_period_s = (float)(neopixel->htim->Init.Prescaler + 1) / HAL_RCC_GetPCLK2Freq();
    float bit_period_s  = tick_period_s * (neopixel->htim->Init.Period + 1);
    neopixel->timing.logic_zero = (uint16_t)((0.35e-6f / bit_period_s) * (neopixel->htim->Init.Period + 1));
    neopixel->timing.logic_one = (uint16_t)((0.70e-6f / bit_period_s) * (neopixel->htim->Init.Period + 1));
    neopixel->timing.reset_pulse_length = (uint16_t)(ceilf(50e-6f / bit_period_s) + 1);

    /*printf("Timer=%.1f MHz, bit=%.2f us, logic0=%.2f us (%u bits), logic1=%.2f us (%u bits), reset=%.2f us (%u bits)",
         HAL_RCC_GetPCLK2Freq() / 1e6f, bit_period_s * 1e6f,
         bit_period_s * 1e6f * neopixel->timing.logic_zero, neopixel->timing.logic_zero,
         bit_period_s * 1e6f * neopixel->timing.logic_one, neopixel->timing.logic_one,
         bit_period_s * 1e6f * neopixel->timing.reset_pulse_length, neopixel->timing.reset_pulse_length);*/

    // Allocate memory for the DMA buffer
    neopixel->dma_buffer_length = num_leds * 24 + neopixel->timing.reset_pulse_length;
    neopixel->dma_buffer = (uint32_t*)malloc(sizeof(uint32_t) * neopixel->dma_buffer_length);
    if (neopixel->dma_buffer == NULL) {
        //printf("Unable to reserve memory for %u LEDs!", num_leds);
        return EXIT_FAILURE;
    }

    // Clear entire buffer -> LEDS all off
    memset(neopixel->dma_buffer, 0, sizeof(uint32_t) * neopixel->dma_buffer_length);
    neopixel_update(neopixel);

    return EXIT_SUCCESS;
}


uint8_t neopixel_deinit(neopixel_t* neopixel) {
    neopixel_off(neopixel, true);

    // Free the reserved memory for the leds
    if (neopixel->dma_buffer != NULL) {
        free(neopixel->dma_buffer);
        neopixel->dma_buffer = NULL;
        neopixel->dma_buffer_length = 0;
    }
    neopixel->num_leds = 0;

    return EXIT_SUCCESS;
}


static inline void wait_dma_idle(const neopixel_t* neopixel) {
    while (neopixel->dma_active) {}
}


void neopixel_update(neopixel_t* neopixel) {
    if (neopixel->dma_active) return;

    //printf("DMA transfer started");
    HAL_TIM_PWM_Start_DMA(neopixel->htim, neopixel->channel, neopixel->dma_buffer, neopixel->dma_buffer_length);
    neopixel->dma_active = true;
}


void neopixel_dma_finished(neopixel_t* neopixel, const TIM_HandleTypeDef *htim) {
    if (neopixel->htim != htim) return;

    //printf("DMA finished");
    HAL_TIM_PWM_Stop_DMA(neopixel->htim, neopixel->channel);
    HAL_TIM_PWM_Stop(neopixel->htim, neopixel->channel);
    neopixel->dma_active = false;
}


void neopixel_write_color_to_buffer(const neopixel_t* neopixel, const uint16_t index, const neopixel_color_t* color) {
    uint32_t base = index * 24;
    for (int byte = 0; byte < 3; byte++) {
        for (int bit = 7; bit >= 0; bit--) {
            neopixel->dma_buffer[base++] = (color->data[byte] & (1 << bit)) ? neopixel->timing.logic_one : neopixel->timing.logic_zero;
        }
    }
}


uint8_t neopixel_set_color(neopixel_t* neopixel, const uint16_t index, const neopixel_color_t color, const bool update) {
    if (index >= neopixel->num_leds) {
        //printf("Index %u must be smaller than num_leds %u", index, neopixel->num_leds);
        return EXIT_FAILURE;
    }

    // Check if the buffer is allocated
    if (neopixel->dma_buffer == NULL) {
        //printf("Unable to execute operation. Neopixels must be initialised first!");
        return EXIT_FAILURE;
    }

    // Wait for last DMA transfer to finish
    wait_dma_idle(neopixel);
    neopixel_write_color_to_buffer(neopixel, index, &color);


    if (update) neopixel_update(neopixel);
    return EXIT_SUCCESS;
}


uint8_t neopixel_fill(neopixel_t* neopixel, const neopixel_color_t color, const bool update) {
    if (neopixel->dma_buffer == NULL) {
        //printf("Unable to execute operation. Neopixels must be initialised first!");
        return EXIT_FAILURE;
    }

    wait_dma_idle(neopixel);
    for (uint16_t i = 0; i < neopixel->num_leds; i++) {
        neopixel_write_color_to_buffer(neopixel, i, &color);
    }

    if (update) neopixel_update(neopixel);
    return EXIT_SUCCESS;
}


uint8_t neopixel_off(neopixel_t* neopixel, const bool update) {
    return neopixel_fill(neopixel, (neopixel_color_t){.red=0, .green=0, .blue=0}, update);
}