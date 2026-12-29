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
} Gpiox_Moder;

typedef struct {
    uint32_t odr0 : 1;
    uint32_t odr1 : 1;
    uint32_t odr2 : 1;
    uint32_t odr3 : 1;
    uint32_t odr4 : 1;
    uint32_t odr5 : 1;
    uint32_t odr6 : 1;
    uint32_t odr7 : 1;
    uint32_t odr8 : 1;
    uint32_t odr9 : 1;
    uint32_t odr10 : 1;
    uint32_t odr11 : 1;
    uint32_t odr12 : 1;
    uint32_t odr13 : 1;
    uint32_t odr14 : 1;
    uint32_t odr15 : 1;
    uint32_t reserved : 16;
} Gpiox_Odr;

typedef struct {
    uint32_t idr0 : 1;
    uint32_t idr1 : 1;
    uint32_t idr2 : 1;
    uint32_t idr3 : 1;
    uint32_t idr4 : 1;
    uint32_t idr5 : 1;
    uint32_t idr6 : 1;
    uint32_t idr7 : 1;
    uint32_t idr8 : 1;
    uint32_t idr9 : 1;
    uint32_t idr10 : 1;
    uint32_t idr11 : 1;
    uint32_t idr12 : 1;
    uint32_t idr13 : 1;
    uint32_t idr14 : 1;
    uint32_t idr15 : 1;
    uint32_t reserved : 16;
} Gpiox_Idr;

#define GPIO_BASE 0x40020000U

#define GPIOx_IDR_OFFSET 0x10U
#define GPIOx_ODR_OFFSET 0x14U
#define GPIOx_AFLH_OFFSET 0x20U

#define GPIOA_BASE GPIO_BASE
#define GPIOA_MODER_ADR GPIO_BASE
#define GPIOA_IDR_ADR (GPIOA_BASE + GPIOx_IDR_OFFSET)
#define GPIOA_ODR_ADR (GPIOA_BASE + GPIOx_ODR_OFFSET)
#define GPIOA_AFLH_ADR (GPIOA_BASE + GPIOx_AFLH_OFFSET)

#define GPIOB_BASE 0x40020400
#define GPIOB_MODER_ADR (GPIOB_BASE)
#define GPIOB_IDR_ADR (GPIOB_BASE + GPIOx_IDR_OFFSET)
#define GPIOB_ODR_ADR (GPIOB_BASE + GPIOx_ODR_OFFSET)

char *get_gpioa_mode(void);
void set_gpioa_mode_input();
void set_gpioa_mode_output();
void set_gpioa_mode_alternate_fn();
void set_gpioa_odr_high();
void set_gpioa_odr_low();
void set_gpioa_alternate_fn_af1();

uint32_t get_gpioa_idr_value();

void set_gpioa_moder(uint8_t pin, uint8_t value);
void set_gpiob_moder(uint8_t pin, uint8_t value);
void set_gpioa_odr(uint8_t pin, uint8_t value);
void set_gpiob_odr(uint8_t pin, uint8_t value);

#endif // GPIO_H_
