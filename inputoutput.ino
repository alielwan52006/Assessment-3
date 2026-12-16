#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>
#include "inputoutput.h"

// defining the pins
#define BUZZER PB4
#define STATUS_LED PB5

void io_init(void)
{
    // set pb4 and pb5 as outputs
    DDRB |= (1 << BUZZER) | (1 << STATUS_LED);

    // making them start off (LOW)
    PORTB &= ~((1 << BUZZER) | (1 << STATUS_LED));
}

void led_set(uint8_t state)
{
    // control the status led
    if (state)
        PORTB |= (1 << STATUS_LED);
    else
        PORTB &= ~(1 << STATUS_LED);
}

void buzzer_set(uint8_t state)
{
    // control the buzzer
    if (state)
        PORTB |= (1 << BUZZER);
    else
        PORTB &= ~(1 << BUZZER);
}

// turn the buzzer on for a time in milliseconds, then off
void buzzer_beep(uint16_t time_ms)
{
    buzzer_set(1);

    while (time_ms > 0)
    {
        _delay_ms(1);
        time_ms--;
    }

    buzzer_set(0);
}
