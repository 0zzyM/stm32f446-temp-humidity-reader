#include "rcc.h"

Rcc_Ahb1enr *rcc_ahb1_enr = (Rcc_Ahb1enr *)RCC_AHB1ENR_ADR;

static void enable_gpioa_rcc_clock() {}

uint8_t get_gpioa_rcc_clock_status() {
    if (rcc_ahb1_enr->gpioa_en) {
        return 1;
    }
    return 0;
}
