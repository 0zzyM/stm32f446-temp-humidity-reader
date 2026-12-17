#include "tim.h"
#include "gpio.h"
#include "rcc.h"
#include <stdint.h>

static volatile uint16_t *tim2_cnt = (volatile uint16_t *)TIM2_CNT_ADR;
static volatile uint16_t *tim2_psc = (volatile uint16_t *)TIM2_PSC_ADR;
static volatile uint16_t *tim2_cr1 = (volatile uint16_t *)TIM2_CR1_ADR;
static volatile uint16_t *tim2_arr = (volatile uint16_t *)TIM2_ARR_ADR;
volatile Timx_Sr *tim2_sr = (volatile Timx_Sr *)TIM2_SR_ADR;

void set_tim2_psc_value(uint16_t value) { *tim2_psc = value - 1; }

void reset_tim2_cnt() { *tim2_cnt = 0x00U; }
void enable_tim2_cr1_counter() {
    *tim2_cr1 = 0x01U; // Enable bit 0 only to activate CEN: Counter enable
}

uint16_t get_tim2_cnt_value() { return *tim2_cnt; }

void init_tim2(uint16_t psc_val) {
    enable_tim2_rcc_clock();
    set_tim2_psc_value(psc_val);
    reset_tim2_cnt();
}

void start_dht11() {

    enable_gpioa_rcc_clock();
    set_gpioa_mode_output();
    init_tim2(15);

    *tim2_arr = 18001; // For start pulse  need to send low for min 18ms.
    enable_tim2_cr1_counter();
    set_gpioa_odr_low();

    while (!(tim2_sr->uif))
        ; // Wait until flag is raised

    tim2_sr->uif = 0;
    *tim2_arr = 0xFFFFU;
    reset_tim2_cnt();
}
