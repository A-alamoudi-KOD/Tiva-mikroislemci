#ifndef LIBRARY_H_
#define LIBRARY_H_

#include <stdint.h>
#include <stdbool.h>
#include "inc/hw_memmap.h"
#include "inc/hw_types.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "driverlib/pin_map.h"
#include "driverlib/adc.h"
#include "driverlib/uart.h"

#define LCD_BASE  GPIO_PORTB_BASE
#define RS        GPIO_PIN_0
#define EN        GPIO_PIN_1
#define DATA_PINS (GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7)

void delay_us(uint32_t us);
void delay_ms(uint32_t ms);
void lcd_nibble(uint8_t n, bool is_data);
void lcd_cmd(uint8_t c);
void lcd_data(uint8_t d);
void lcd_init(void);
void lcd_print(const char *s);
void uart_send_str(const char *s);
void uart0_init(void);
void adc_temp_init(void);

#endif
