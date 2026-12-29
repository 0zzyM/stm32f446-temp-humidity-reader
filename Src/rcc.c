#include "rcc.h"

static volatile Rcc_Ahb1enr *rcc_ahb1_enr =
    (volatile Rcc_Ahb1enr *)RCC_AHB1ENR_ADR;

static volatile uint32_t *rcc_apb1_enr = (volatile uint32_t *)RCC_APB1ENR_ADR;

uint8_t get_gpioa_rcc_clock_status() {
    if (rcc_ahb1_enr->gpioa_en) {
        return 1;
    }
    return 0;
}

void enable_gpioa_rcc_clock() { rcc_ahb1_enr->gpioa_en = 1; }
void disable_gpioa_rcc_clock() { rcc_ahb1_enr->gpioa_en = 0; }
void enable_gpiob_rcc_clock() { rcc_ahb1_enr->gpiob_en = 1; }
void disable_gpiob_rcc_clock() { rcc_ahb1_enr->gpiob_en = 0; }

uint8_t get_tim2_rcc_clock_status() {
    if (*rcc_apb1_enr & 1) {
        return 1;
    }
    return 0;
}

void enable_tim2_rcc_clock() { *rcc_apb1_enr |= (1U << 0); }
void disable_tim2_rcc_clock() { *rcc_apb1_enr &= ~(1U << 0); }

void enable_tim3_rcc_clock() { *rcc_apb1_enr |= (1U << 1); }
void disable_tim3_rcc_clock() { *rcc_apb1_enr &= ~(1U << 1); }
