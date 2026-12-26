/*
 * Odev 1 (LCD)
 * Sonuc: Isim/Numara gosterimi ve MIKROISLEMCI kayan yazi
 * Platform: CCS + TM4C123
 */

#include <stdint.h>
#include <stdbool.h>
#include "driverlib/sysctl.h"
#include "Library.h"

int main(void)
{
    const char kayan_yazi[] = "MIKROISLEMCI";
    uint8_t i;

    SysCtlClockSet(SYSCTL_SYSDIV_5 |
                   SYSCTL_USE_PLL |
                   SYSCTL_XTAL_16MHZ |
                   SYSCTL_OSC_MAIN);

    LCD_Init();
    LCD_Clear();

    LCD_SetCursor(0, 3);
    LCD_Print("A.Alamoudi");

    LCD_SetCursor(1, 3);
    LCD_Print("G210100558");

    LCD_Cmd(0x0E); /* Imleci ac */
    LCD_DelayMs(500);
    LCD_Cmd(0x0C); /* Imleci kapat */
    LCD_DelayMs(2500);

    LCD_Clear();

    LCD_SetCursor(1, 16);
    LCD_Print(kayan_yazi);

    for (i = 0; i < (sizeof(kayan_yazi) - 1); i++)
    {
        LCD_Cmd(0x18);
        LCD_DelayMs(250);
    }

    LCD_Cmd(0x1C);
    LCD_DelayMs(250);

    for (i = 0; i < 17; i++)
    {
        LCD_Cmd(0x18);
        LCD_DelayMs(250);
    }

    while (1) {}
}
