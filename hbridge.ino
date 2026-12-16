#include <avr/io.h>
#include <stdint.h>
#include "hbridge.h"

// define the pins of the L298N H-bridge (keep the ENA jumper installed)
#define HBRIDGE_IN1 PB2
#define HBRIDGE_IN2 PB3

// remember the direction of the H-bridge outputs
uint8_t hbridge_direction = HBRIDGE_STOPPED;

void hbridge_init(void)
{
    // set pb2 and pb3 as outputs
    DDRB |= (1 << HBRIDGE_IN1) | (1 << HBRIDGE_IN2);

    // making the outputs start stopped
    hbridge_stop();
}

void hbridge_stop(void)
{
    // both inputs LOW = motor stopped
    PORTB &= ~((1 << HBRIDGE_IN1) | (1 << HBRIDGE_IN2));
    hbridge_direction = HBRIDGE_STOPPED;
}

void hbridge_forward(void)
{
    // IN1 HIGH and IN2 LOW = forward
    PORTB |= (1 << HBRIDGE_IN1);
    PORTB &= ~(1 << HBRIDGE_IN2);
    hbridge_direction = HBRIDGE_FORWARD;
}

void hbridge_reverse(void)
{
    // IN1 LOW and IN2 HIGH = reverse
    PORTB &= ~(1 << HBRIDGE_IN1);
    PORTB |= (1 << HBRIDGE_IN2);
    hbridge_direction = HBRIDGE_REVERSE;
}

uint8_t hbridge_get_direction(void)
{
    return hbridge_direction;
}
