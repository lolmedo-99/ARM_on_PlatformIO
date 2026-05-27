#include <stdint.h>

#define SYSCTL_RCGCGPIO_R   (*((volatile uint32_t *)0x400FE608))
#define SYSCTL_RCGCUART_R   (*((volatile uint32_t *)0x400FE618))
#define SYSCTL_PRGPIO_R     (*((volatile uint32_t *)0x400FEA08))

#define GPIO_PORTA_AFSEL_R  (*((volatile uint32_t *)0x40004420))
#define GPIO_PORTA_DEN_R    (*((volatile uint32_t *)0x4000451C))
#define GPIO_PORTA_PCTL_R   (*((volatile uint32_t *)0x4000452C))

#define GPIO_PORTF_DIR_R    (*((volatile uint32_t *)0x40025400))
#define GPIO_PORTF_DEN_R    (*((volatile uint32_t *)0x4002551C))
#define GPIO_PORTF_DATA_R   (*((volatile uint32_t *)0x400253FC))

#define UART0_DR_R          (*((volatile uint32_t *)0x4000C000))
#define UART0_FR_R          (*((volatile uint32_t *)0x4000C018))
#define UART0_IBRD_R        (*((volatile uint32_t *)0x4000C024))
#define UART0_FBRD_R        (*((volatile uint32_t *)0x4000C028))
#define UART0_LCRH_R        (*((volatile uint32_t *)0x4000C02C))
#define UART0_CTL_R         (*((volatile uint32_t *)0x4000C030))

#define RED_LED     0x02
#define BLUE_LED    0x04
#define GREEN_LED   0x08

void delay_ms(uint32_t ms)
{
    volatile uint32_t i, j;

    for(i = 0; i < ms; i++)
    {
        for(j = 0; j < 16000; j++);
    }
}

void uart0_init(void)
{
    SYSCTL_RCGCUART_R |= 0x01;
    SYSCTL_RCGCGPIO_R |= 0x01;

    while((SYSCTL_PRGPIO_R & 0x01) == 0){}

    UART0_CTL_R &= ~(0x01);

    UART0_IBRD_R = 8;
    UART0_FBRD_R = 44;

    UART0_LCRH_R = (0x3 << 5);

    UART0_CTL_R = 0x301;

    GPIO_PORTA_AFSEL_R |= 0x03;
    GPIO_PORTA_DEN_R |= 0x03;

    GPIO_PORTA_PCTL_R &= ~0xFF;
    GPIO_PORTA_PCTL_R |= 0x11;
}

void uart0_send_char(char c)
{
    while(UART0_FR_R & (1 << 5));

    UART0_DR_R = c;
}

void uart0_send_string(char *str)
{
    while(*str)
    {
        uart0_send_char(*str++);
    }
}

void int_to_string(int num, char *str)
{
    int i = 0;
    int temp = num;

    if(temp == 0)
    {
        str[i++] = '0';
    }
    else
    {
        char reverse[10];
        int j = 0;

        while(temp > 0)
        {
            reverse[j++] = (temp % 10) + '0';
            temp /= 10;
        }

        while(j > 0)
        {
            str[i++] = reverse[--j];
        }
    }

    str[i++] = '\r';
    str[i++] = '\n';
    str[i] = '\0';
}

int main(void)
{
    uint8_t led = RED_LED;
    char buffer[10];
    int num;

    SYSCTL_RCGCGPIO_R |= 0x20;

    while((SYSCTL_PRGPIO_R & 0x20) == 0){}

    GPIO_PORTF_DIR_R |= (RED_LED | BLUE_LED | GREEN_LED);
    GPIO_PORTF_DEN_R |= (RED_LED | BLUE_LED | GREEN_LED);

    uart0_init();

    while(1)
    {
        for(num = 1; num <= 100; num++)
        {
            GPIO_PORTF_DATA_R = led;

            int_to_string(num, buffer);

            uart0_send_string(buffer);

            delay_ms(2);
        }

        if(led == RED_LED)
            led = BLUE_LED;
        else if(led == BLUE_LED)
            led = GREEN_LED;
        else
            led = RED_LED;
    }
}