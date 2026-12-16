
#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>
#include <stdio.h>

#include "adc.h"
#include "lcd.h"
#include "keypad.h"
#include "motor.h"
#include "rtc.h"
#include "uart.h"
#include "inputoutput.h"

#define MIN_SETPOINT 1
#define MAX_SETPOINT 60
#define DEADBAND_TENTHS 5 // 0.5 degrees C

int main(void)
{
    uint16_t adc_value;
    uint16_t temperature_tenths; // 253 means 25.3 C
    uint16_t target_tenths;
    uint8_t setpoint = 0;
    uint8_t setpoint_valid = 0;
    uint8_t value;
    uint8_t i;
    uint8_t entry_length = 0;
    uint8_t hours;
    uint8_t minutes;
    uint8_t seconds;
    uint8_t last_second = 60; // 60 means no second was reported yet
    uint8_t time_valid;
    char entry[3] = "";
    char key;
    char text[17];
    char line[17];
    char message[48];

    // Initialize components
    io_init();
    adc_init();
    keypad_init();
    motor_init();
    uart_init();
    lcd_init();
    rtc_init();

    // first message on the lcd
    lcd_clear();
    lcd_gotoxy(0, 0);
    lcd_puts("AC Control Panel");
    lcd_gotoxy(0, 1);
    lcd_puts("System Ready");

    // first message on the serial port
    uart_send_string("AC Control Panel - System Ready\r\n");

    _delay_ms(1500);

    lcd_clear();

    while (1)
    {
        // Reading the temperature
        // LM35 gives 10 mV per degree, so the voltage in mV is the temperature in tenths
        adc_value = adc_read_average(0);
        temperature_tenths = (adc_value * 5000UL) / 1023;

        // Read the keypad
        key = keypad_get_key();

        if (key >= '0' && key <= '9')
        {
            // add the digit (maximum two digits)
            if (entry_length < 2)
            {
                entry[entry_length] = key;
                entry_length++;
                entry[entry_length] = '\0';
            }
        }
        else if (key == '*')
        {
            // clear the number that is being entered
            entry_length = 0;
            entry[0] = '\0';
        }
        else if (key == '#' && entry_length > 0)
        {
            // convert the typed digits into a number
            value = 0;

            for (i = 0; i < entry_length; i++)
                value = value * 10 + (entry[i] - '0');

            // accept the value only if it is in range
            if (value >= MIN_SETPOINT && value <= MAX_SETPOINT)
            {
                setpoint = value;
                setpoint_valid = 1;

                // one short beep = accepted
                buzzer_beep(100);
                uart_send_string("Setpoint accepted\r\n");
            }
            else
            {
                // one long beep = rejected
                buzzer_beep(500);
                uart_send_string("Setpoint rejected\r\n");
            }

            entry_length = 0;
            entry[0] = '\0';
        }

        // Control the motor
        if (!setpoint_valid)
        {
            motor_stop();
        }
        else
        {
            target_tenths = (uint16_t)setpoint * 10;

            // hotter than the setpoint: forward
            if (temperature_tenths > target_tenths + DEADBAND_TENTHS)
                motor_forward();

            // colder than the setpoint: reverse
            else if (temperature_tenths + DEADBAND_TENTHS < target_tenths)
                motor_reverse();

            // inside the deadband: stop
            else
                motor_stop();
        }

        // The status led is ON while the motor is running
        if (motor_get_direction() == MOTOR_STOPPED)
            led_set(0);
        else
            led_set(1);

        // Display temperature (padded with spaces to clear old characters)
        sprintf(text, "Temp:%u.%u C", temperature_tenths / 10, temperature_tenths % 10);
        sprintf(line, "%-16s", text);
        lcd_gotoxy(0, 0);
        lcd_puts(line);

        // Display the entry, the setpoint and the fan state
        if (entry_length > 0)
        {
            sprintf(text, "Enter: %s C", entry);
        }
        else if (!setpoint_valid)
        {
            sprintf(text, "Set temp: --");
        }
        else
        {
            if (motor_get_direction() == MOTOR_FORWARD)
                sprintf(text, "Set:%u Fan:FWD", setpoint);
            else if (motor_get_direction() == MOTOR_REVERSE)
                sprintf(text, "Set:%u Fan:REV", setpoint);
            else
                sprintf(text, "Set:%u Fan:OFF", setpoint);
        }

        sprintf(line, "%-16s", text);
        lcd_gotoxy(0, 1);
        lcd_puts(line);

        // Send a report on the serial port once every second
        time_valid = rtc_get_time(&hours, &minutes, &seconds);

        if (time_valid && seconds != last_second)
        {
            last_second = seconds;

            sprintf(message, "%02u:%02u:%02u ", hours, minutes, seconds);
            uart_send_string(message);

            sprintf(message, "Temp:%u.%u C ", temperature_tenths / 10, temperature_tenths % 10);
            uart_send_string(message);

            if (!setpoint_valid)
                uart_send_string("Set:-- ");
            else
            {
                sprintf(message, "Set:%u ", setpoint);
                uart_send_string(message);
            }

            if (motor_get_direction() == MOTOR_FORWARD)
                uart_send_string("Fan:FWD\r\n");
            else if (motor_get_direction() == MOTOR_REVERSE)
                uart_send_string("Fan:REV\r\n");
            else
                uart_send_string("Fan:OFF\r\n");
        }

        _delay_ms(200);
    }
}
