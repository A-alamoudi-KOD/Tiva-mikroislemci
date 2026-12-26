/*
- Odev 3 (Timer0 + LCD)
- Sonuc: 1Hz kesme ile SAAT ve HH:MM:SS gosterimi
- Platform: CCS + TM4C123
 */

#include <stdint.h>
#include <stdbool.h>
#include "driverlib/sysctl.h"
#include "Library.h"

volatile uint8_t saat = 0;
volatile uint8_t dakika = 0;
volatile uint8_t saniye = 0;
volatile bool time_updated = true;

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

    time_updated = true;
}

int main(void)
{
    SysCtlClockSet(SYSCTL_SYSDIV_5 | SYSCTL_USE_PLL | SYSCTL_XTAL_16MHZ | SYSCTL_OSC_MAIN);

    LCD_Init();
    LCD_Goto(0, 0);
    LCD_Print("SAAT:");

    Timer0_Init_1Hz(Timer0A_Handler);

    while (1)
    {
        if (time_updated)
        {
            time_updated = false;
            LCD_Goto(1, 0);
            LCD_Print2Digits(saat);
            LCD_Data(':');
            LCD_Print2Digits(dakika);
            LCD_Data(':');
            LCD_Print2Digits(saniye);
        }
    }
}
