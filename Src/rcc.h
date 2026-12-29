#ifndef RCC_H_
#define RCC_H_

#include <stdint.h>
typedef struct {
    uint32_t gpioa_en : 1;
    uint32_t gpiob_en : 1;
    uint32_t gpioc_en : 1;
    uint32_t gpiod_en : 1;
    uint32_t gpioe_en : 1;
    uint32_t gpiof_en : 1;
    uint32_t gpiog_en : 1;
    uint32_t gpioh_en : 1;
    uint32_t reserved_1 : 4;
    uint32_t crc_en : 1;
    uint32_t reserved_2 : 5;
    uint32_t bkp_sramen : 1;
    uint32_t reserved_3 : 2;
    uint32_t dma1_en : 1;
    uint32_t dma2_en : 1;
    uint32_t reserved_4 : 6;
    uint32_t otghs_en : 1;
    uint32_t othgsulpi_en : 1;
    uint32_t reserved_5 : 1;
} Rcc_Ahb1enr;

#define AHB1_BASE 0x40020000U
#define RCC_BASE 0x40023800U
#define RCC_AHB1ENR_ADR (RCC_BASE + 0x30U)
#define RCC_APB1ENR_ADR (RCC_BASE + 0x40U)

uint8_t get_gpioa_rcc_clock_status();
uint8_t get_tim2_rcc_clock_status();
void enable_gpiob_rcc_clock();
void disable_gpiob_rcc_clock();

void enable_gpioa_rcc_clock();
void disable_gpioa_rcc_clock();
void enable_tim2_rcc_clock();
void disable_tim2_rcc_clock();
void enable_tim3_rcc_clock();
void disable_tim3_rcc_clock();

#endif // RCC_H_
