#include "gpio.h"

static volatile Gpiox_Moder *gpioa_moder =
    (volatile Gpiox_Moder *)GPIOX_MODER_ADR;

static volatile uint32_t *gpioa_aflh = (volatile uint32_t *)GPIOA_AFLH_ADR;
/*These bits are written by software to configure the I/O direction mode.
00: Input (reset state)
01: General purpose output mode
10: Alternate function mode
11: Analog mode
*/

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

void set_gpioa_mode_alternate_fn() {
    gpioa_moder->moder0 = 0;
    gpioa_moder->moder1 = 1;
}

void set_gpioa_alternate_fn_af1() { *gpioa_aflh |= (1 << 0); }

static volatile Gpiox_Idr *gpioa_idr = (volatile Gpiox_Idr *)GPIOA_IDR_BASE;
static volatile Gpiox_Odr *gpioa_odr = (volatile Gpiox_Odr *)GPIOA_ODR_BASE;

void set_gpioa_odr_high() { gpioa_odr->odr0 = 1; }
void set_gpioa_odr_low() { gpioa_odr->odr0 = 0; }

uint32_t get_gpioa_idr_value() { return gpioa_idr->idr0; }
