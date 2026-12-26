/*
7. ÖDEV - CCS TARAFI
Sonuç:
- SharpDevelop'dan saat ve 3 karakter mesaj alınır.
- LCD'de saat + ADC + mesaj gösterilir.
- ADC ve PF4 buton bilgisi her saniye PC'ye gönderilir.
*/

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>

#include "inc/hw_memmap.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "driverlib/uart.h"
#include "driverlib/timer.h"

#include "Library.h"

volatile int hours = 0;
volatile int minutes = 0;
volatile int seconds = 0;

char lcd_custom_msg[4] = "---";
volatile bool send_report_flag = false;
bool button_latch = false;

void Timer0_Handler(void)
{
    TimerIntClear(TIMER0_BASE, TIMER_TIMA_TIMEOUT);

    if(++seconds >= 60)
    {
        seconds = 0;
        if(++minutes >= 60)
        {
            minutes = 0;
            if(++hours >= 24)
                hours = 0;
        }
    }

    send_report_flag = true;
}

int main(void)
{
    char buffer[9];
    char line1[17];
    char line2[17];
    char txBuf[64];

    SysCtlClockSet(SYSCTL_SYSDIV_2_5 |
                   SYSCTL_USE_PLL |
                   SYSCTL_OSC_MAIN |
                   SYSCTL_XTAL_16MHZ);

    LCD_Init();
    UART0_Init();
    ADC0_AIN0_Init();
    Button_Init();
    Timer0_Init(Timer0_Handler);

    while(1)
    {
        if(GPIOPinRead(GPIO_PORTF_BASE, GPIO_PIN_4) == 0)
            button_latch = true;

        if(UARTCharsAvail(UART0_BASE))
        {
            char cmd = UARTCharGet(UART0_BASE);

            if(cmd == 'S')
            {
                int i;
                for(i = 0; i < 8; i++)
                {
                    while(!UARTCharsAvail(UART0_BASE)) {}
                    buffer[i] = UARTCharGet(UART0_BASE);
                }

                buffer[8] = '\0';

                hours   = atoi(buffer);
                minutes = atoi(buffer + 3);
                seconds = atoi(buffer + 6);
            }
            else if(cmd == 'M')
            {
                int i;
                for(i = 0; i < 3; i++)
                {
                    while(!UARTCharsAvail(UART0_BASE)) {}
                    lcd_custom_msg[i] = UARTCharGet(UART0_BASE);
                }

                lcd_custom_msg[3] = '\0';
            }
        }

        if(send_report_flag)
        {
            uint32_t adc;
            int btn;
            char *p;

            send_report_flag = false;

            adc = ADC0_Read();

            btn = button_latch ? 1 : 0;
            button_latch = false;

            snprintf(txBuf, sizeof(txBuf),
                     "%02d:%02d:%02d;%u;%d\r\n",
                     hours, minutes, seconds,
                     (unsigned int)adc, btn);

            p = txBuf;
            while(*p)
                UARTCharPut(UART0_BASE, *p++);

            snprintf(line1, sizeof(line1),
                     "Time:%02d:%02d:%02d",
                     hours, minutes, seconds);

            snprintf(line2, sizeof(line2),
                     "ADC:%4u M:%s",
                     (unsigned int)adc,
                     lcd_custom_msg);

            LCD_SetCursor(0, 0);
            LCD_Print("                ");
            LCD_SetCursor(0, 0);
            LCD_Print(line1);

            LCD_SetCursor(1, 0);
            LCD_Print("                ");
            LCD_SetCursor(1, 0);
            LCD_Print(line2);
        }
    }
}
