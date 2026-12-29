#include "lcd.h"
#include "gpio.h"
#include "rcc.h"
#include <math.h>
#include <stdint.h>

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

static const volatile uint8_t data_pin_registers[8] = {3, 5, 4, 10, 9, 7, 6, 5};

static void set_rs_instruction_mode() { set_gpioa_odr(4, 0); }
static void set_rs_data_mode() { set_gpioa_odr(4, 1); };
static void set_e_high() { set_gpioa_odr(1, 1); }
static void set_e_low() { set_gpioa_odr(1, 0); }

static void init_data_pins(volatile uint8_t data_pin_values[8]) {

    for (uint8_t pin = 0; pin <= 7; pin++) {

        if (pin <= 3) {
            set_gpiob_odr(data_pin_registers[pin], data_pin_values[pin]);
        } else {
            set_gpioa_odr(data_pin_registers[pin], data_pin_values[pin]);
        }
    }
}

static void send_instruction_to_lcd(uint8_t data_pin_values[8]) {

    set_e_low();
    set_rs_instruction_mode();
    init_data_pins(data_pin_values);
    set_e_high();
    for (volatile uint32_t j = 0; j < 10000; j++)
        ;
    set_e_low();
    for (volatile uint32_t j = 0; j < 10000; j++)
        ;
}

static void send_data_to_lcd(uint8_t value) {
    uint8_t data_pin_values[8];

    for (volatile uint8_t j = 0; j <= 7; j++) {
        uint8_t buffer = value;
        buffer &= (1 << j);
        if (buffer == (uint8_t)pow(2, j)) {
            data_pin_values[j] = 1;
        } else {
            data_pin_values[j] = 0;
        }
    }

    set_e_low();
    set_rs_data_mode();
    init_data_pins(data_pin_values);
    set_e_high();
    for (volatile uint32_t j = 0; j < 10000; j++)
        ;
    set_e_low();
    for (volatile uint32_t j = 0; j < 10000; j++)
        ;
}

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

static void display_temp() {
    send_data_to_lcd(CHAR_T);
    send_data_to_lcd(CHAR_M);
    send_data_to_lcd(CHAR_P);
    send_data_to_lcd(CHAR_COLON);
    send_data_to_lcd(CHAR_SPACE);

    send_data_to_lcd(CHAR_1);
}

static void display_humidity() {
    send_data_to_lcd(CHAR_H);
    send_data_to_lcd(CHAR_U);
    send_data_to_lcd(CHAR_M);
    send_data_to_lcd(CHAR_COLON);
    send_data_to_lcd(CHAR_SPACE);

    send_data_to_lcd(CHAR_1);
}

void clear_display() {

    set_all_lcd_moder_output();
    uint8_t clear_instruction[8] = {1, 0, 0, 0, 0, 0, 0, 0};
    uint8_t fn_set[8] = {0, 0, 0, 1, 1, 1, 0, 0};
    uint8_t jump_second_row[8] = {0, 0, 0, 0, 0, 0, 1, 1};
    send_instruction_to_lcd(clear_instruction);
    send_instruction_to_lcd(fn_set);
    display_temp();
    send_instruction_to_lcd(jump_second_row);
    display_humidity();
}
