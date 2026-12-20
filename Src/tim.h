#ifndef TIM_H_
#define TIM_H_

#include <stdint.h>

#define TIM2_BASE_ADR 0x40000000U
#define TIM3_BASE_ADR 0x40000400U

#define TIMx_CNT_OFFSET 0x24U
#define TIMx_PSC_OFFSET 0x28U
#define TIMx_ARR_OFFSET 0x2CU
#define TIMx_SR_OFFSET 0x10U
#define TIMx_CR1_OFFSET 0x00U
#define TIMx_CCMR1_OFFSET 0x18U
#define TIMx_CCER_OFFSET 0x20U
#define TIMx_EGR_OFFSET 0x14U
#define TIMx_CCR1_OFFSET 0x34U

#define TIM2_CNT_ADR (TIM2_BASE_ADR + TIMx_CNT_OFFSET)
#define TIM2_PSC_ADR (TIM2_BASE_ADR + TIMx_PSC_OFFSET)
#define TIM2_ARR_ADR (TIM2_BASE_ADR + TIMx_ARR_OFFSET)
#define TIM2_SR_ADR (TIM2_BASE_ADR + TIMx_SR_OFFSET)
#define TIM2_CCMR1_ADR (TIM2_BASE_ADR + TIMx_CCMR1_OFFSET)
#define TIM2_CR1_ADR TIM2_BASE_ADR
#define TIM2_CCER_ADR (TIM2_BASE_ADR + TIMx_CCER_OFFSET)
#define TIM2_EGR_ADR (TIM2_BASE_ADR + TIMx_EGR_OFFSET)
#define TIM2_CCR1_ADR (TIM2_BASE_ADR + TIMx_CCR1_OFFSET)

#define TIM3_CR1_ADR TIM3_BASE_ADR
#define TIM3_CNT_ADR (TIM3_BASE_ADR + TIMx_CNT_OFFSET)
#define TIM3_PSC_ADR (TIM3_BASE_ADR + TIMx_PSC_OFFSET)
#define TIM3_ARR_ADR (TIM3_BASE_ADR + TIMx_ARR_OFFSET)
#define TIM3_SR_ADR (TIM3_BASE_ADR + TIMx_SR_OFFSET)
#define TIM3_EGR_ADR (TIM3_BASE_ADR + TIMx_EGR_OFFSET)

typedef struct {
    uint32_t uif : 1;
    uint32_t cc1if : 1;
    uint32_t rest : 14;
} Timx_Sr;

void start_dht11();
void read_dht11_data();
void get_bits_from_dht11_readings();
void get_temp_humidity_values();
void add_1s_delay();
#endif // TIM_H_
