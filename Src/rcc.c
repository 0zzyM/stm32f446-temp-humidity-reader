#include "rcc.h"

static volatile Rcc_Ahb1enr *rcc_ahb1_enr =
    (volatile Rcc_Ahb1enr *)RCC_AHB1ENR_ADR;

uint8_t get_gpioa_rcc_clock_status() {
    if (rcc_ahb1_enr->gpioa_en) {
        return 1;
    }
    return 0;
}

void enable_gpioa_rcc_clock() { rcc_ahb1_enr->gpioa_en = 1; }
void disable_gpioa_rcc_clock() {rcc_ahb1_enr->gpioa_en = 0; }
