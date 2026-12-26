/*
- Odev 5 (ADC_CTL_TS + LCD + UART0)
- Sonuc: Dahili sicaklik sensoru okuma, LCD ve seri port aktarimi
- Platform: CCS + TM4C123 & SharpDevelop
 */

#include <stdint.h>
#include <stdbool.h>
#include "Library.h"

void delay_us(uint32_t us) { SysCtlDelay((SysCtlClockGet() / 3000000) * us); }
void delay_ms(uint32_t ms) { SysCtlDelay((SysCtlClockGet() / 3000) * ms); }

void lcd_nibble(uint8_t n, bool is_data) {
    GPIOPinWrite(LCD_BASE, RS, is_data ? RS : 0);
    GPIOPinWrite(LCD_BASE, DATA_PINS, n & 0xF0);
    GPIOPinWrite(LCD_BASE, EN, EN); delay_us(50);
    GPIOPinWrite(LCD_BASE, EN, 0);  delay_us(100);
}

void lcd_cmd(uint8_t c) {
    lcd_nibble(c & 0xF0, false);
    lcd_nibble(c << 4, false);
    if (c == 0x01 || c == 0x02) delay_ms(2); else delay_us(50);
}

void lcd_data(uint8_t d) {
    lcd_nibble(d & 0xF0, true);
    lcd_nibble(d << 4, true);
    delay_us(50);
}

void lcd_init(void) {
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB));
    GPIOPinTypeGPIOOutput(LCD_BASE, RS | EN | DATA_PINS);
    GPIOPinWrite(LCD_BASE, RS | EN | DATA_PINS, 0);
    delay_ms(20);
    lcd_nibble(0x30, false); delay_ms(5);
    lcd_nibble(0x30, false); delay_us(150);
    lcd_nibble(0x30, false); delay_us(150);
    lcd_nibble(0x20, false); delay_us(150);
    lcd_cmd(0x28); lcd_cmd(0x0C); lcd_cmd(0x06); lcd_cmd(0x01);
}

void lcd_print(const char *s) {
    while (*s) { lcd_data((uint8_t)*s++); }
}

void uart_send_str(const char *s) {
    while (*s) { UARTCharPut(UART0_BASE, *s++); }
}

void uart0_init(void) {
    SysCtlPeripheralEnable(SYSCTL_PERIPH_UART0);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOA);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_UART0) || !SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOA));
    GPIOPinConfigure(GPIO_PA0_U0RX);
    GPIOPinConfigure(GPIO_PA1_U0TX);
    GPIOPinTypeUART(GPIO_PORTA_BASE, GPIO_PIN_0 | GPIO_PIN_1);
    UARTConfigSetExpClk(UART0_BASE, SysCtlClockGet(), 9600,
                        UART_CONFIG_WLEN_8 | UART_CONFIG_STOP_ONE | UART_CONFIG_PAR_NONE);
    UARTEnable(UART0_BASE);
}

void adc_temp_init(void) {
    SysCtlPeripheralEnable(SYSCTL_PERIPH_ADC0);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_ADC0));

    ADCSequenceDisable(ADC0_BASE, 3);
    ADCSequenceConfigure(ADC0_BASE, 3, ADC_TRIGGER_PROCESSOR, 0);
    ADCSequenceStepConfigure(ADC0_BASE, 3, 0, ADC_CTL_TS | ADC_CTL_IE | ADC_CTL_END);
    ADCSequenceEnable(ADC0_BASE, 3);
    ADCIntClear(ADC0_BASE, 3);
}

int main(void) {
    SysCtlClockSet(SYSCTL_SYSDIV_5 | SYSCTL_USE_PLL | SYSCTL_XTAL_16MHZ | SYSCTL_OSC_MAIN);

    lcd_init();
    uart0_init();
    adc_temp_init();

    uint32_t adc_val = 0;
    char adc_str[5];
    char temp_str[6];

    while (1) {
        ADCProcessorTrigger(ADC0_BASE, 3);
        while (!ADCIntStatus(ADC0_BASE, 3, false)) {}
        ADCIntClear(ADC0_BASE, 3);
        ADCSequenceDataGet(ADC0_BASE, 3, &adc_val);

        adc_str[0] = '0' + ((adc_val / 1000) % 10);
        adc_str[1] = '0' + ((adc_val / 100)  % 10);
        adc_str[2] = '0' + ((adc_val / 10)   % 10);
        adc_str[3] = '0' + (adc_val % 10);
        adc_str[4] = '\0';

        float temp_c = 147.5f - ((75.0f * 3.3f * (float)adc_val) / 4096.0f);
        uint32_t temp_x10 = (uint32_t)(temp_c * 10.0f);
        temp_str[0] = '0' + ((temp_x10 / 100) % 10);
        temp_str[1] = '0' + ((temp_x10 / 10)  % 10);
        temp_str[2] = '.';
        temp_str[3] = '0' + (temp_x10 % 10);
        temp_str[4] = 'C';
        temp_str[5] = '\0';

        lcd_cmd(0x80);
        lcd_print("ADC: ");
        lcd_print(adc_str);
        lcd_print("       ");

        lcd_cmd(0xC0);
        lcd_print("Temp: ");
        lcd_print(temp_str);
        lcd_print("     ");

        uart_send_str(temp_str);
        uart_send_str("\r\n");
        delay_ms(500);
    }
}
