#include <stdint.h>
#include <stdio.h>
#include "main.h"
#include "de5d_logic_analyzer_fns.h"

static uint32_t mask_Pin0 = 0x0001U;            // 1U << 0
static uint32_t mask_Pin8 = 0x0100U;            // 1U << 8
static uint32_t mask_Pin10 = 0x0400U;           // 1U << 10

static uint32_t Pin0_pos = 0;
static uint32_t Pin8_pos = 8;
static uint32_t Pin10_pos = 10;

static uint8_t logic_samples[SAMPLES];
static uint32_t sample_delay = 100; // ms

// Initialization functions for GPIO pins:
void mp_Fnc6_init(void) {
    // MODER: PA0 = input, value = 0b00:
    GPIOA->MODER &= ~(3U << 0 * 2);

    // OTYPER: N/A
    // OSPEEDR: N/A

    // PUPDR: PA0 = pull-down, value = 0b10
    GPIOA->PUPDR &= ~(3U << 0 * 2);
    GPIOA->PUPDR |= (2U << 0 * 2);
}

void mp_LED1_init(void) {
    // MODER: PA10 = output, value = 0b01:
    GPIOA->MODER &= ~(3U << 10 * 2);
    GPIOA->MODER |= (1U << 10 * 2);

    // OTYPER: PA10 = push-pull, value = 0b0, which is default. Use default.

    // OSPEEDR: Use default
    // PUPDR: Use default
}

void mp_init_set_LED1_reset_LED4(void) {
    GPIOA->BSRR = mask_Pin10;
    GPIOB->BRR = mask_Pin8;
}


// Other functions:

void mp_toggle_LEDs(void) {
    GPIOA->ODR ^= mask_Pin10;
    GPIOB->ODR ^= mask_Pin8;
}

void mp_read_logic_samples(void) {
    uint32_t temp1;
    uint32_t temp2;
    uint32_t temp3;

    for (uint32_t i = 0; i < SAMPLES; i++) {
        temp1 = GPIOA->IDR;
        temp2 = GPIOA->ODR;
        temp3 = GPIOB->ODR;

        uint8_t bit0 = (temp1 >> Pin0_pos) & 1;
        uint8_t bit1 = (temp2 >> Pin10_pos) & 1;
        uint8_t bit2 = (temp3 >> Pin8_pos) & 1;

        logic_samples[i] = (bit2 << 2) | (bit1 << 1) | bit0;

        HAL_Delay(sample_delay);
    }
}

void mp_print_logic_samples(void) {
    printf("CH1: ");

    for (uint32_t i = 0; i < SAMPLES; i++) {
        printf("%d", logic_samples[i] & 1U);
    }

    printf("\r\nCH2: ");

    for (uint32_t i = 0; i < SAMPLES; i++) {
        printf("%d", (logic_samples[i] >> 1) & 1U);
    }

    printf("\r\nCH3: ");

    for (uint32_t i = 0; i < SAMPLES; i++) {
        printf("%d", (logic_samples[i] >> 2) & 1U);
    }

    printf("\r\n");
}
