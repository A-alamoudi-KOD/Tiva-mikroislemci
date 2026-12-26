#ifndef LIBRARY_H_
#define LIBRARY_H_

#include <stdint.h>
#include <stdbool.h>

#include "inc/hw_memmap.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"

#define LCD_PORT_BASE GPIO_PORTB_BASE
#define LCD_RS        GPIO_PIN_0
#define LCD_E         GPIO_PIN_1
#define LCD_D4        GPIO_PIN_4
#define LCD_D5        GPIO_PIN_5
#define LCD_D6        GPIO_PIN_6
#define LCD_D7        GPIO_PIN_7
#define LCD_DATA_PINS (LCD_D4 | LCD_D5 | LCD_D6 | LCD_D7)

static void LCD_DelayMs(uint32_t ms)
{
    SysCtlDelay((SysCtlClockGet() / 3000) * ms);
}

static void LCD_Pulse_Enable(void)
{
    GPIOPinWrite(LCD_PORT_BASE, LCD_E, LCD_E);
    SysCtlDelay(20);
    GPIOPinWrite(LCD_PORT_BASE, LCD_E, 0);
}

static void LCD_Write_4Bit(uint8_t nibble)
{
    GPIOPinWrite(LCD_PORT_BASE, LCD_DATA_PINS, (nibble & 0x0F) << 4);
    LCD_Pulse_Enable();
}

static void LCD_Cmd(uint8_t cmd)
{
    GPIOPinWrite(LCD_PORT_BASE, LCD_RS, 0);
    LCD_Write_4Bit(cmd >> 4);
    LCD_Write_4Bit(cmd & 0x0F);
    LCD_DelayMs((cmd == 0x01 || cmd == 0x02) ? 2 : 1);
}

static void LCD_Data(uint8_t data)
{
    GPIOPinWrite(LCD_PORT_BASE, LCD_RS, LCD_RS);
    LCD_Write_4Bit(data >> 4);
    LCD_Write_4Bit(data & 0x0F);
    SysCtlDelay(4000);
}

static void LCD_Init(void)
{
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB)) {}

    GPIOPinTypeGPIOOutput(LCD_PORT_BASE, LCD_RS | LCD_E | LCD_DATA_PINS);
    GPIOPinWrite(LCD_PORT_BASE, LCD_RS | LCD_E | LCD_DATA_PINS, 0);

    LCD_DelayMs(20);

    LCD_Write_4Bit(0x03);
    LCD_DelayMs(5);
    LCD_Write_4Bit(0x03);
    SysCtlDelay(15000);
    LCD_Write_4Bit(0x03);
    SysCtlDelay(15000);

    LCD_Write_4Bit(0x02);
    SysCtlDelay(15000);

    LCD_Cmd(0x28); /* 4-bit, 2 lines, 5x8 */
    LCD_Cmd(0x0C); /* Display ON, Cursor OFF */
    LCD_Cmd(0x06); /* Entry mode */
    LCD_Cmd(0x01); /* Clear */
}

static void LCD_Print(const char *str)
{
    while (*str != '\0')
    {
        LCD_Data((uint8_t)*str++);
    }
}

static void LCD_SetCursor(uint8_t row, uint8_t col)
{
    uint8_t address = (row == 0) ? col : (0x40 + col);
    LCD_Cmd(0x80 | address);
}

static void LCD_Clear(void)
{
    LCD_Cmd(0x01);
}

#endif
