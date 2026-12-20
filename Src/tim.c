#include "tim.h"
#include "gpio.h"
#include "rcc.h"
#include <math.h>
#include <stdint.h>
#include <stdio.h>

uint8_t i = 0;
uint32_t volatile dht11_readings[40];

static volatile uint16_t *tim2_cnt = (volatile uint16_t *)TIM2_CNT_ADR;
static volatile uint16_t *tim2_psc = (volatile uint16_t *)TIM2_PSC_ADR;
static volatile uint16_t *tim2_arr = (volatile uint16_t *)TIM2_ARR_ADR;
static volatile uint32_t *tim2_ccr1 = (volatile uint32_t *)TIM2_CCR1_ADR;
static volatile uint16_t *tim2_ccmr1 = (volatile uint16_t *)TIM2_CCMR1_ADR;
static volatile uint16_t *tim2_egr = (volatile uint16_t *)TIM2_EGR_ADR;
static volatile Timx_Sr *tim2_sr = (volatile Timx_Sr *)TIM2_SR_ADR;
static volatile uint16_t *tim2_cr1 = (volatile uint16_t *)TIM2_CR1_ADR;
static volatile uint16_t *tim2_ccer = (volatile uint16_t *)TIM2_CCER_ADR;

static void reset_counter() { *tim2_cnt = 0; }
static void set_tim2_prescaller(uint8_t psc_val) { *tim2_psc = psc_val - 1; }

static void enable_tim2_counter() { *tim2_cr1 = (1U << 0); }
static void disable_tim2_counter() { *tim2_cr1 = (0U << 0); }

static void set_tim2_arr_to_max() { *tim2_arr = 0xFFFFU; }

static void set_ccmr1_output() { *tim2_ccmr1 = (0U << 0); }
static void set_ccmr1_input() { *tim2_ccmr1 = 1; }

static uint32_t get_counter_value_in_ccr1() {
    if ((*tim2_ccmr1) == 1) {
        return *tim2_ccr1;
    } else {
        return 0;
        printf("Capture compare register mode is set to output, can't read "
               "cc1 interrupt flag \n");
    }
}

static void wait_for_uif() {
    while (!tim2_sr->uif)
        ;
}
static void wait_for_cc1if() {
    while (!tim2_sr->cc1if)
        ;
}

static void enable_cc1() { *tim2_ccer = (1U << 0); }
static void disable_cc1() { *tim2_ccer = (0U << 0); }

// This decides what OC1 signal to send
static void set_ocm1_high() { *tim2_ccmr1 = (001U << 4); }
static void set_ocm1_low() { *tim2_ccmr1 = (010U << 4); }

static void set_ccr1_value(uint32_t cc1_val) {

    *tim2_ccr1 = cc1_val; // Only to be used on the output with DHT11
}

void start_dht11() {

    enable_gpioa_rcc_clock();
    enable_tim2_rcc_clock();

    set_gpioa_mode_alternate_fn();
    set_gpioa_alternate_fn_af1();

    set_tim2_prescaller(16);
    set_tim2_arr_to_max();
    set_ccmr1_output();
    set_ocm1_high();
    set_ccr1_value(18000);
    enable_cc1();
    *tim2_egr = (1U << 0);
    enable_tim2_counter();
    wait_for_cc1if();
    disable_cc1();
}

void read_dht11_data() {

    reset_counter();
    set_ccmr1_input();
    set_ccr1_value(0);
    tim2_sr->cc1if = 0;
    *tim2_egr = (1U << 0);
    enable_cc1();

    while (i < 42) {

        *tim2_cnt = 0;
        wait_for_cc1if();
        if (i >= 2)
            dht11_readings[i - 2] = *tim2_ccr1;
        i++;
    }
}

void get_bits_from_dht11_readings() {

    i = 0;
    while (i < 40) {
        if (dht11_readings[i] >= 72 && dht11_readings[i] <= 86) {
            dht11_readings[i] = 0;
        }

        else if (dht11_readings[i] >= 117 && dht11_readings[i] <= 132) {
            dht11_readings[i] = 1;
        }

        else {
            dht11_readings[i] = 2;
        }
        i++;
    }
}

void get_temp_humidity_values() {

    i = 0;
    uint8_t volatile humidity_int = 0;
    uint8_t volatile humidity_dec = 0;
    uint8_t volatile temp_int = 0;
    uint8_t volatile temp_dec = 0;

    while (i <= 15) {
        if (i < 8)
            humidity_int += (uint8_t)pow(2, -1 * (i - 7)) * dht11_readings[i];
        else
            humidity_dec += (uint8_t)pow(2, i - 15) * dht11_readings[i];
        i++;
    }
    while (i >= 16 && i < 32) {
        if (i < 24)
            temp_int += (uint8_t)pow(2, -1 * (i - 23)) * dht11_readings[i];
        else
            temp_dec += (uint8_t)pow(2, -1 * (i - 31)) * dht11_readings[i];
        i++;
    }

    if (temp_dec >= 10) {
        temp_int += temp_dec / 10;
        temp_dec %= 10;
    }
    printf("Current humidity is: %d,%d \n", humidity_int, humidity_dec);
    printf("Current temprature is: %d,%d \n", temp_int, temp_dec);
}
