#ifndef GPIO_H_
#define GPIO_H_

#include <stdint.h>
typedef struct {
    uint32_t moder0 : 2;
    uint32_t moder1 : 2;
    uint32_t moder2 : 2;
    uint32_t moder3 : 2;
    uint32_t moder4 : 2;
    uint32_t moder5 : 2;
    uint32_t moder6 : 2;
    uint32_t moder7 : 2;
    uint32_t moder8 : 2;
    uint32_t moder9 : 2;
    uint32_t moder10 : 2;
    uint32_t moder11 : 2;
    uint32_t moder12 : 2;
    uint32_t moder13 : 2;
    uint32_t moder14 : 2;
    uint32_t moder15 : 2;
    uint32_t reserved : 16;
} Gpiox_Moder;

typedef struct {
    uint32_t odr0 : 2;
    uint32_t odr1 : 2;
    uint32_t odr2 : 2;
    uint32_t odr3 : 2;
    uint32_t odr4 : 2;
    uint32_t odr5 : 2;
    uint32_t odr6 : 2;
    uint32_t odr7 : 2;
    uint32_t odr8 : 2;
    uint32_t odr9 : 2;
    uint32_t odr10 : 2;
    uint32_t odr11 : 2;
    uint32_t odr12 : 2;
    uint32_t odr13 : 2;
    uint32_t odr14 : 2;
    uint32_t odr15 : 2;
    uint32_t reserved : 16;
} Gpiox_Odr;

typedef struct {
    uint32_t idr0 : 2;
    uint32_t idr1 : 2;
    uint32_t idr2 : 2;
    uint32_t idr3 : 2;
    uint32_t idr4 : 2;
    uint32_t idr5 : 2;
    uint32_t idr6 : 2;
    uint32_t idr7 : 2;
    uint32_t idr8 : 2;
    uint32_t idr9 : 2;
    uint32_t idr10 : 2;
    uint32_t idr11 : 2;
    uint32_t idr12 : 2;
    uint32_t idr13 : 2;
    uint32_t idr14 : 2;
    uint32_t idr15 : 2;
    uint32_t reserved : 16;
} Gpiox_Idr;

#define GPIO_BASE 0x40020000U
#define GPIOA_BASE GPIO_BASE
#define GPIOX_MODER_ADR GPIO_BASE
#define GPIOx_AFRH_OFFSET 0x20U

#define GPIOA_IDR_BASE (GPIOA_BASE + 0x10U)
#define GPIOA_ODR_BASE (GPIOA_BASE + 0x14U)
#define GPIOA_AFLH_ADR (GPIOA_BASE + GPIOx_AFRH_OFFSET)

char *get_gpioa_mode(void);
void set_gpioa_mode_input();
void set_gpioa_mode_output();
void set_gpioa_mode_alternate_fn();
void set_gpioa_odr_high();
void set_gpioa_odr_low();
void set_gpioa_alternate_fn_af1();

uint32_t get_gpioa_idr_value();

#endif // GPIO_H_
