/*
- Odev 4 (UART0 + Timer0 + LCD)
- Sonuc: # ile saat senkronizasyonu ve * ile alt satir metni
- Platform: CCS + TM4C123 & SharpDevelop
 */

#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "driverlib/pin_map.h"
#include "driverlib/uart.h"
#include "driverlib/timer.h"
#include "driverlib/interrupt.h"
#include "Library.h"

volatile uint8_t saat = 0;
volatile uint8_t dakika = 0;
volatile uint8_t saniye = 0;
volatile bool clock_dirty = true;

char bottom_msg[17] = "";
volatile bool bottom_dirty = false;

static uint8_t rx_mode = 0;
static char rx_buf[17];
static uint8_t rx_idx = 0;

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
    GPIOPinWrite(LCD_BASE, RS, is_data ? RS : 0);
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

void LCD_Print2Digits(uint8_t num)
{
    LCD_Data('0' + (num / 10));
    LCD_Data('0' + (num % 10));
}

void LCD_UpdateTopClock(void)
{
    LCD_Goto(0, 0);
    LCD_Print2Digits(saat);
    LCD_Data(':');
    LCD_Print2Digits(dakika);
    LCD_Data(':');
    LCD_Print2Digits(saniye);
}

void LCD_UpdateBottomLine(const char *str)
{
    uint8_t i = 0;
    LCD_Goto(1, 0);

    while (str[i] != '\0' && i < 16)
    {
        LCD_Data((uint8_t)str[i]);
        i++;
    }
    while (i < 16)
    {
        LCD_Data(' ');
        i++;
    }
}

void Timer0A_Handler(void)
{
    TimerIntClear(TIMER0_BASE, TIMER_TIMA_TIMEOUT);

    saniye++;
    if (saniye >= 60)
    {
        saniye = 0;
        dakika++;
        if (dakika >= 60)
        {
            dakika = 0;
            saat++;
            if (saat >= 24)
            {
                saat = 0;
            }
        }
    }

    clock_dirty = true;
}

void Timer0_Init_1Hz(void)
{
    SysCtlPeripheralEnable(SYSCTL_PERIPH_TIMER0);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_TIMER0));

    TimerConfigure(TIMER0_BASE, TIMER_CFG_PERIODIC);
    TimerLoadSet(TIMER0_BASE, TIMER_A, SysCtlClockGet() - 1);

    TimerIntRegister(TIMER0_BASE, TIMER_A, Timer0A_Handler);
    TimerIntEnable(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
    IntEnable(INT_TIMER0A);
    IntMasterEnable();

    TimerEnable(TIMER0_BASE, TIMER_A);
}

void UART0_Init_9600(void)
{
    SysCtlPeripheralEnable(SYSCTL_PERIPH_UART0);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOA);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_UART0));
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOA));

    GPIOPinConfigure(GPIO_PA0_U0RX);
    GPIOPinConfigure(GPIO_PA1_U0TX);
    GPIOPinTypeUART(GPIO_PORTA_BASE, GPIO_PIN_0 | GPIO_PIN_1);

    UARTConfigSetExpClk(UART0_BASE, SysCtlClockGet(), 9600,
                        UART_CONFIG_WLEN_8 | UART_CONFIG_STOP_ONE | UART_CONFIG_PAR_NONE);

    UARTEnable(UART0_BASE);
}

void Process_UART_Byte(char c)
{
    if (rx_mode == 0)
    {
        if (c == '#')
        {
            rx_mode = 1;
            rx_idx = 0;
        }
        else if (c == '*')
        {
            rx_mode = 2;
            rx_idx = 0;
        }
    }
    else if (rx_mode == 1)
    {
        if (c == '\r' || c == '\n')
        {
            rx_mode = 0;
            rx_idx = 0;
            return;
        }

        rx_buf[rx_idx++] = c;

        if (rx_idx == 8)
        {
            rx_buf[8] = '\0';

            uint8_t h = (uint8_t)((rx_buf[0] - '0') * 10 + (rx_buf[1] - '0'));
            uint8_t m = (uint8_t)((rx_buf[3] - '0') * 10 + (rx_buf[4] - '0'));
            uint8_t s = (uint8_t)((rx_buf[6] - '0') * 10 + (rx_buf[7] - '0'));

            if (h < 24 && m < 60 && s < 60)
            {
                IntMasterDisable();
                saat = h;
                dakika = m;
                saniye = s;
                clock_dirty = true;
                IntMasterEnable();
            }

            rx_mode = 0;
            rx_idx = 0;
        }
    }
    else if (rx_mode == 2)
    {
        if (c == '\n' || c == '\r')
        {
            rx_buf[rx_idx] = '\0';
            strncpy(bottom_msg, rx_buf, 16);
            bottom_msg[16] = '\0';
            bottom_dirty = true;

            rx_mode = 0;
            rx_idx = 0;
        }
        else if (rx_idx < 16)
        {
            rx_buf[rx_idx++] = c;
        }
    }
}

int main(void)
{
    SysCtlClockSet(SYSCTL_SYSDIV_5 | SYSCTL_USE_PLL | SYSCTL_XTAL_16MHZ | SYSCTL_OSC_MAIN);

    LCD_Init();
    UART0_Init_9600();
    Timer0_Init_1Hz();

    while (1)
    {
        while (UARTCharsAvail(UART0_BASE))
        {
            char incoming = (char)UARTCharGet(UART0_BASE);
            Process_UART_Byte(incoming);
        }

        if (clock_dirty)
        {
            IntMasterDisable();
            clock_dirty = false;
            IntMasterEnable();

            LCD_UpdateTopClock();
        }

        if (bottom_dirty)
        {
            IntMasterDisable();
            bottom_dirty = false;
            IntMasterEnable();

            LCD_UpdateBottomLine(bottom_msg);
        }
    }
}
