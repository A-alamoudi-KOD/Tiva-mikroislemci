#ifndef LIBRARY_H_
#define LIBRARY_H_

#include <stdint.h>
#include <stdbool.h>
#include "inc/hw_memmap.h"
#include "inc/hw_ints.h"
#include "inc/hw_types.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "driverlib/timer.h"
#include "driverlib/interrupt.h"

#define LCD_BASE        GPIO_PORTB_BASE
#define RS              GPIO_PIN_0
#define EN              GPIO_PIN_1
#define LCD_DATA_PINS   (GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7)

void delay_us(uint32_t us)
{
    SysCtlDelay((SysCtlClockGet() / 3000000) * us);
}

void delay_ms(uint32_t ms)
{
    SysCtlDelay((SysCtlClockGet() / 3000) * ms);
}

void LCD_PulseEnable(void)
{
    GPIOPinWrite(LCD_BASE, EN, EN);
    delay_us(50);
    GPIOPinWrite(LCD_BASE, EN, 0);
    delay_us(100);
}

void LCD_WriteNibble(uint8_t nibble, bool is_data)
{
    if (is_data)
        GPIOPinWrite(LCD_BASE, RS, RS);
    else
        GPIOPinWrite(LCD_BASE, RS, 0);

    GPIOPinWrite(LCD_BASE, LCD_DATA_PINS, nibble & 0xF0);
    LCD_PulseEnable();
}

void LCD_Command(uint8_t cmd)
{
    LCD_WriteNibble(cmd & 0xF0, false);
    LCD_WriteNibble((cmd << 4) & 0xF0, false);

    if (cmd == 0x01 || cmd == 0x02)
        delay_ms(2);
    else
        delay_us(50);
}

void LCD_Data(uint8_t data)
{
    LCD_WriteNibble(data & 0xF0, true);
    LCD_WriteNibble((data << 4) & 0xF0, true);
    delay_us(50);
}

void LCD_Init(void)
{
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB));

    GPIOPinTypeGPIOOutput(LCD_BASE, RS | EN | LCD_DATA_PINS);
    GPIOPinWrite(LCD_BASE, RS | EN | LCD_DATA_PINS, 0);

    delay_ms(20);

    LCD_WriteNibble(0x30, false);
    delay_ms(5);
    LCD_WriteNibble(0x30, false);
    delay_us(150);
    LCD_WriteNibble(0x30, false);
    delay_us(150);

    LCD_WriteNibble(0x20, false);
    delay_us(150);

    LCD_Command(0x28);
    LCD_Command(0x0C);
    LCD_Command(0x06);
    LCD_Command(0x01);
}

void LCD_Goto(uint8_t row, uint8_t col)
{
    uint8_t addr = (row == 0) ? (0x80 + col) : (0xC0 + col);
    LCD_Command(addr);
}

void LCD_Print(const char *str)
{
    while (*str != '\0')
    {
        LCD_Data((uint8_t)(*str));
        str++;
    }
}

void LCD_Print2Digits(uint8_t num)
{
    LCD_Data('0' + (num / 10));
    LCD_Data('0' + (num % 10));
}

void Timer0_Init_1Hz(void (*handler)(void))
{
    SysCtlPeripheralEnable(SYSCTL_PERIPH_TIMER0);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_TIMER0));

    TimerConfigure(TIMER0_BASE, TIMER_CFG_PERIODIC);
    TimerLoadSet(TIMER0_BASE, TIMER_A, SysCtlClockGet() - 1);

    TimerIntRegister(TIMER0_BASE, TIMER_A, handler);
    TimerIntEnable(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
    IntEnable(INT_TIMER0A);
    IntMasterEnable();

    TimerEnable(TIMER0_BASE, TIMER_A);
}

#endif
