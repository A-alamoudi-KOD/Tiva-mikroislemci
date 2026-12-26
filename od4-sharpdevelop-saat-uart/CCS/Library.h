#ifndef LIBRARY_H_
#define LIBRARY_H_

#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "inc/hw_memmap.h"
#include "inc/hw_ints.h"
#include "inc/hw_types.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "driverlib/pin_map.h"
#include "driverlib/uart.h"
#include "driverlib/timer.h"
#include "driverlib/interrupt.h"

#define LCD_BASE        GPIO_PORTB_BASE
#define RS              GPIO_PIN_0
#define EN              GPIO_PIN_1
#define LCD_DATA_PINS   (GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7)

extern volatile uint8_t saat;
extern volatile uint8_t dakika;
extern volatile uint8_t saniye;
extern volatile bool clock_dirty;

extern char bottom_msg[17];
extern volatile bool bottom_dirty;

void delay_us(uint32_t us);
void delay_ms(uint32_t ms);
void LCD_PulseEnable(void);
void LCD_WriteNibble(uint8_t nibble, bool is_data);
void LCD_Command(uint8_t cmd);
void LCD_Data(uint8_t data);
void LCD_Init(void);
void LCD_Goto(uint8_t row, uint8_t col);
void LCD_Print2Digits(uint8_t num);
void LCD_UpdateTopClock(void);
void LCD_UpdateBottomLine(const char *str);
void Timer0A_Handler(void);
void Timer0_Init_1Hz(void);
void UART0_Init_9600(void);
void Process_UART_Byte(char c);

#endif
