#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>
#include "motor.h"
#include "hbridge.h"

// time the motor stays stopped before it changes direction
#define MOTOR_PAUSE_MS 300

void motor_init(void)
{
    hbridge_init();
}

void motor_stop(void)
{
    hbridge_stop();
}

void motor_forward(void)
{
    if (hbridge_get_direction() != HBRIDGE_FORWARD)
    {
        // stop for 300 ms before changing the direction
        hbridge_stop();
        _delay_ms(MOTOR_PAUSE_MS);

        hbridge_forward();
    }
}

void motor_reverse(void)
{
    if (hbridge_get_direction() != HBRIDGE_REVERSE)
    {
        // stop for 300 ms before changing the direction
        hbridge_stop();
        _delay_ms(MOTOR_PAUSE_MS);

        hbridge_reverse();
    }
}

uint8_t motor_get_direction(void)
{
    return hbridge_get_direction();
}
