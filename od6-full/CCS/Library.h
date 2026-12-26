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

static void LCD_Pulse_Enable(void)
{
    GPIOPinWrite(LCD_PORT_BASE, LCD_E, LCD_E);
    SysCtlDelay(40000);
    GPIOPinWrite(LCD_PORT_BASE, LCD_E, 0);
    SysCtlDelay(40000);
}

static void LCD_Write_4Bit(uint8_t data)
{
    GPIOPinWrite(LCD_PORT_BASE, LCD_DATA_PINS, (data & 0x0F) << 4);
    LCD_Pulse_Enable();
}

static void LCD_Cmd(uint8_t cmd)
{
    GPIOPinWrite(LCD_PORT_BASE, LCD_RS, 0);
    LCD_Write_4Bit(cmd >> 4);
    LCD_Write_4Bit(cmd & 0x0F);
    SysCtlDelay(80000);
}

static void LCD_Data(uint8_t data)
{
    GPIOPinWrite(LCD_PORT_BASE, LCD_RS, LCD_RS);
    LCD_Write_4Bit(data >> 4);
    LCD_Write_4Bit(data & 0x0F);
    SysCtlDelay(80000);
}

static void LCD_Init(void)
{
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB)) {}

    GPIOPinTypeGPIOOutput(LCD_PORT_BASE,
                          LCD_RS | LCD_E | LCD_DATA_PINS);

    GPIOPinWrite(LCD_PORT_BASE,
                 LCD_RS | LCD_E | LCD_DATA_PINS, 0);

    SysCtlDelay(1000000);

    LCD_Write_4Bit(0x03); SysCtlDelay(100000);
    LCD_Write_4Bit(0x03); SysCtlDelay(100000);
    LCD_Write_4Bit(0x03); SysCtlDelay(100000);
    LCD_Write_4Bit(0x02);

    LCD_Cmd(0x28);
    LCD_Cmd(0x0C);
    LCD_Cmd(0x06);
    LCD_Cmd(0x01);
}

static void LCD_Print(const char *str)
{
    while(*str)
        LCD_Data((uint8_t)*str++);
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


#include "inc/hw_gpio.h"
#include "inc/hw_ints.h"
#include "driverlib/pin_map.h"
#include "driverlib/uart.h"
#include "driverlib/timer.h"
#include "driverlib/interrupt.h"
#include "driverlib/adc.h"

static void UART0_Init(void)
{
    SysCtlPeripheralEnable(SYSCTL_PERIPH_UART0);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOA);

    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_UART0)) {}
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOA)) {}

    GPIOPinConfigure(GPIO_PA0_U0RX);
    GPIOPinConfigure(GPIO_PA1_U0TX);
    GPIOPinTypeUART(GPIO_PORTA_BASE, GPIO_PIN_0 | GPIO_PIN_1);

    UARTConfigSetExpClk(UART0_BASE,
                       SysCtlClockGet(),
                       9600,
                       UART_CONFIG_WLEN_8 |
                       UART_CONFIG_STOP_ONE |
                       UART_CONFIG_PAR_NONE);
}

static void ADC0_AIN0_Init(void)
{
    SysCtlPeripheralEnable(SYSCTL_PERIPH_ADC0);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOE);

    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_ADC0)) {}
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOE)) {}

    GPIOPinTypeADC(GPIO_PORTE_BASE, GPIO_PIN_3);

    ADCSequenceConfigure(ADC0_BASE, 3, ADC_TRIGGER_PROCESSOR, 0);
    ADCSequenceStepConfigure(ADC0_BASE, 3, 0,
                             ADC_CTL_CH0 | ADC_CTL_IE | ADC_CTL_END);
    ADCSequenceEnable(ADC0_BASE, 3);
    ADCIntClear(ADC0_BASE, 3);
}

static uint32_t ADC0_Read(void)
{
    uint32_t value;

    ADCProcessorTrigger(ADC0_BASE, 3);
    while(!ADCIntStatus(ADC0_BASE, 3, false)) {}

    ADCIntClear(ADC0_BASE, 3);
    ADCSequenceDataGet(ADC0_BASE, 3, &value);

    return value;
}

static void Button_Init(void)
{
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOF);
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOF)) {}

    GPIOPinTypeGPIOInput(GPIO_PORTF_BASE, GPIO_PIN_4);
    GPIOPadConfigSet(GPIO_PORTF_BASE,
                     GPIO_PIN_4,
                     GPIO_STRENGTH_2MA,
                     GPIO_PIN_TYPE_STD_WPU);
}

static void Timer0_Init(void (*handler)(void))
{
    SysCtlPeripheralEnable(SYSCTL_PERIPH_TIMER0);
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_TIMER0)) {}

    TimerConfigure(TIMER0_BASE, TIMER_CFG_PERIODIC);
    TimerLoadSet(TIMER0_BASE, TIMER_A, SysCtlClockGet());

    TimerIntRegister(TIMER0_BASE, TIMER_A, handler);
    TimerIntEnable(TIMER0_BASE, TIMER_TIMA_TIMEOUT);

    IntEnable(INT_TIMER0A);
    IntMasterEnable();

    TimerEnable(TIMER0_BASE, TIMER_A);
}

#endif
