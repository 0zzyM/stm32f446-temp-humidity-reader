#include "lcd.h"
#include "gpio.h"
#include "rcc.h"

/*
  PINS CONNECTED SYMETRICALLY TO MAKE CABLING EASIER
  ESPECIALLY DUE TO NOT HAVING/USING I2C MODULE.
  I'M USING DIRECT MEMORY REGISTERS SO ARDUINO PIN NOs WON'T WORK
  PORT AND PIN NAMES ARE NOT IN EXACT ORDER AS ST MORPHO NAMING USED
*/

/*
  CONVINIENT CONNECTIONS IN MY STM32F446RE WAS:
  PA2 -> RS , PA3 -> E
  PB3 -> D0 , PB5 -> D1 , PB4 -> D2, PB10 -> 3
  PA9 -> D4 , PA7 -> D5 , PA6 -> D6, PA5 -> D7
*/

void set_all_lcd_moder_output() {
    // TODO: This needs to be done by RCC later in the very beginning of the
    // program.
    enable_gpioa_rcc_clock();
    enable_gpiob_rcc_clock();

    set_gpioa_moder(4, 1);
    set_gpioa_moder(1, 1);
    set_gpiob_moder(3, 1);
    set_gpiob_moder(5, 1);
    set_gpiob_moder(4, 1);
    set_gpiob_moder(10, 1);
    set_gpioa_moder(9, 1);
    set_gpioa_moder(7, 1);
    set_gpioa_moder(6, 1);
    set_gpioa_moder(5, 1);
}

void clear_display() {

    set_all_lcd_moder_output();

    set_gpioa_odr(4, 0);
    set_gpioa_odr(1, 0);
    set_gpiob_odr(3, 1);
    set_gpiob_odr(5, 0);
    set_gpiob_odr(4, 0);
    set_gpiob_odr(10, 0);
    set_gpioa_odr(9, 0);
    set_gpioa_odr(7, 0);
    set_gpioa_odr(6, 0);
    set_gpioa_odr(5, 0);

    set_gpioa_odr(1, 1);
    for (volatile uint32_t j = 0; j < 10000; j++)
        ;
    set_gpioa_odr(1, 0);
    for (volatile uint32_t j = 0; j < 10000; j++)
        ;

    set_gpioa_odr(4, 0);
    set_gpioa_odr(1, 0);
    set_gpiob_odr(3, 0);
    set_gpiob_odr(5, 0);
    set_gpiob_odr(4, 0);
    set_gpiob_odr(10, 1);
    set_gpioa_odr(9, 1);
    set_gpioa_odr(7, 1);
    set_gpioa_odr(6, 0);
    set_gpioa_odr(5, 0);

    set_gpioa_odr(1, 1);
    for (volatile uint32_t j = 0; j < 10000; j++)
        ;
    set_gpioa_odr(1, 0);
    for (volatile uint32_t j = 0; j < 10000; j++)
        ;
}
