#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#include <avr/io.h>
#include <stdint.h>
#include "uart.h"

// baud rate of the serial port
#define UART_BAUD 9600

// UBRR = F_CPU / (16 * baud) - 1 = 103 for 9600 baud at 16 MHz
#define UART_UBRR ((F_CPU / (16UL * UART_BAUD)) - 1)

void uart_init(void) // initializes the UART (TX = PD1, RX = PD0)
{
    // Set the baud rate
    UBRR0H = (uint8_t)(UART_UBRR >> 8);
    UBRR0L = (uint8_t)UART_UBRR;

    // Enable the receiver and the transmitter
    UCSR0B = (1 << RXEN0) | (1 << TXEN0);

    // 8 data bits, no parity, 1 stop bit
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

// send one character
void uart_send_char(char data)
{
    // Wait till the transmit buffer is empty
    while (!(UCSR0A & (1 << UDRE0)))
    {
    }

    UDR0 = data;
}

// send a text (it must end with the null character)
void uart_send_string(const char *text)
{
    while (*text)
    {
        uart_send_char(*text);
        text++;
    }
}

// returns 1 if a character was received and not read yet
uint8_t uart_data_available(void)
{
    if (UCSR0A & (1 << RXC0))
        return 1;

    return 0;
}

// wait for a character and return it
char uart_receive_char(void)
{
    // Wait till a character is received
    while (!(UCSR0A & (1 << RXC0)))
    {
    }

    return UDR0;
}
