#include <avr/io.h>
#include <stdint.h>
#include "rtc.h"
#include "i2c.h"

// DS1307 (or DS3231) real time clock on the I2C bus
// 7 bit address of the clock chip
#define RTC_ADDRESS 0x68

// registers of the clock chip
#define RTC_REG_SECONDS 0x00

// bit 7 of the seconds register stops the clock when it is 1
#define RTC_CLOCK_HALT 0x80

// time that is loaded when the clock was not running
#define RTC_DEFAULT_HOURS 12
#define RTC_DEFAULT_MINUTES 0
#define RTC_DEFAULT_SECONDS 0

// the clock chip stores the numbers as BCD (for example 25 is 0x25)
uint8_t rtc_dec_to_bcd(uint8_t value)
{
    return ((value / 10) << 4) | (value % 10);
}

uint8_t rtc_bcd_to_dec(uint8_t value)
{
    return ((value >> 4) * 10) + (value & 0x0F);
}

// read the seconds, minutes and hours registers (still in BCD)
void rtc_read_registers(uint8_t *seconds, uint8_t *minutes, uint8_t *hours)
{
    // Tell the chip which register we want to read
    i2c_start();
    i2c_write(RTC_ADDRESS << 1);
    i2c_write(RTC_REG_SECONDS);

    // Repeated START, then the address with the read bit (bit 0 = 1)
    i2c_start();
    i2c_write((RTC_ADDRESS << 1) | 1);

    *seconds = i2c_read_ack();
    *minutes = i2c_read_ack();
    *hours = i2c_read_nack();

    i2c_stop();
}

// initializes the clock, returns 1 if the time had to be reset
uint8_t rtc_init(void)
{
    uint8_t seconds;
    uint8_t minutes;
    uint8_t hours;

    i2c_init();

    rtc_read_registers(&seconds, &minutes, &hours);

    // if the clock is halted (first power up or empty battery) start it
    if (seconds & RTC_CLOCK_HALT)
    {
        rtc_set_time(RTC_DEFAULT_HOURS, RTC_DEFAULT_MINUTES, RTC_DEFAULT_SECONDS);
        return 1;
    }

    return 0;
}

// set the time (24 hour format), this also starts the clock
void rtc_set_time(uint8_t hours, uint8_t minutes, uint8_t seconds)
{
    i2c_start();
    i2c_write(RTC_ADDRESS << 1);
    i2c_write(RTC_REG_SECONDS);

    // bit 7 of seconds = 0 so the clock runs
    i2c_write(rtc_dec_to_bcd(seconds) & 0x7F);
    i2c_write(rtc_dec_to_bcd(minutes));

    // bit 6 of hours = 0 means 24 hour format
    i2c_write(rtc_dec_to_bcd(hours) & 0x3F);

    i2c_stop();
}

// read the time, returns 1 if the time is valid and 0 if it is not
uint8_t rtc_get_time(uint8_t *hours, uint8_t *minutes, uint8_t *seconds)
{
    uint8_t raw_seconds;
    uint8_t raw_minutes;
    uint8_t raw_hours;

    rtc_read_registers(&raw_seconds, &raw_minutes, &raw_hours);

    *seconds = rtc_bcd_to_dec(raw_seconds & 0x7F);
    *minutes = rtc_bcd_to_dec(raw_minutes & 0x7F);
    *hours = rtc_bcd_to_dec(raw_hours & 0x3F);

    // a missing clock chip gives values that are out of range
    if (*seconds > 59 || *minutes > 59 || *hours > 23)
        return 0;

    return 1;
}
