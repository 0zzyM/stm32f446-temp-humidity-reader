#include "gpio.h"
#include <stdint.h>

static volatile Gpiox_Moder *gpioa_moder =
    (volatile Gpiox_Moder *)GPIOA_MODER_ADR;

static volatile Gpiox_Idr *gpioa_idr = (volatile Gpiox_Idr *)GPIOA_IDR_ADR;
static volatile Gpiox_Odr *gpioa_odr = (volatile Gpiox_Odr *)GPIOA_ODR_ADR;

static volatile uint32_t *gpioa_moder_2 = (volatile uint32_t *)GPIOA_MODER_ADR;
static volatile uint32_t *gpiob_moder = (volatile uint32_t *)GPIOB_MODER_ADR;

static volatile uint32_t *gpioa_idr_2 = (volatile uint32_t *)GPIOA_IDR_ADR;
static volatile uint32_t *gpioa_odr_2 = (volatile uint32_t *)GPIOA_ODR_ADR;

static volatile uint32_t *gpiob_idr = (volatile uint32_t *)GPIOB_IDR_ADR;
static volatile uint32_t *gpiob_odr = (volatile uint32_t *)GPIOB_ODR_ADR;

static volatile uint32_t *gpioa_aflh = (volatile uint32_t *)GPIOA_AFLH_ADR;

char *get_gpioa_mode(void) {
    if (gpioa_moder->moder0 == 0) {
        return "GpioA mode is input";
    } else if (gpioa_moder->moder0 == 1) {
        return "GpioA mode is output";
    } else {
        return "Mode is either alternate function or analog!";
    }
}
void set_gpioa_mode_input() { gpioa_moder->moder0 = 0; }
void set_gpioa_mode_output() { gpioa_moder->moder0 = 1; }

void set_gpioa_mode_alternate_fn() { gpioa_moder->moder0 = 2; }

void set_gpioa_alternate_fn_af1() { *gpioa_aflh |= (1 << 0); }

void set_gpioa_odr_high() { gpioa_odr->odr0 = 1; }
void set_gpioa_odr_low() { gpioa_odr->odr0 = 0; }
uint32_t get_gpioa_idr_value() { return gpioa_idr->idr0; }

void set_gpioa_moder(uint8_t pin, uint8_t value) {
    *gpioa_moder_2 &= ~(3 << (pin * 2));
    *gpioa_moder_2 |= (value << (pin * 2));
}

void set_gpiob_moder(uint8_t pin, uint8_t value) {
    *gpiob_moder &= ~(3 << (pin * 2));
    *gpiob_moder |= (value << (pin * 2));
}

void set_gpioa_odr(uint8_t pin, uint8_t value) {
    *gpioa_odr_2 &= ~(1 << pin);
    *gpioa_odr_2 |= (value << pin);
}
void set_gpiob_odr(uint8_t pin, uint8_t value) {
    *gpiob_odr &= ~(1 << pin);
    *gpiob_odr |= (value << pin);
}

void set_gpioa_idr(uint8_t pin, uint8_t value) {
    *gpioa_idr_2 &= ~(1 << pin);
    *gpioa_idr_2 |= (value << pin);
}
void set_gpiob_idr(uint8_t pin, uint8_t value) {
    *gpiob_idr &= ~(1 << pin);
    *gpiob_idr |= (value << pin);
}
