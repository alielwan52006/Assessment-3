AC CONTROL PANEL - ATmega328P (Arduino UNO), native C, no Arduino functions
============================================================================

FILES (one .ino + one .h per module)
main.ino          int main + while(1): control logic and display
adc.ino/.h        ADC, LM35 temperature reading (16 sample average)
keypad.ino/.h     3x4 keypad scan and debounce
lcd.ino/.h        16x2 LCD through the PCF8574 I2C backpack
i2c.ino/.h        I2C (TWI) master driver, used by lcd and rtc
rtc.ino/.h        DS1307 / DS3231 real time clock (uses i2c)
uart.ino/.h       UART0 serial port, 9600 baud 8N1
hbridge.ino/.h    L298N H-bridge pins (IN1, IN2), no delays
motor.ino/.h      motor control on top of hbridge (300 ms pause when changing direction)
inputoutput.ino/.h  status LED and buzzer

PINS
LM35 = PC0 (A0)            Keypad rows = PC1, PC2, PC3, PD7
Keypad columns = PD4, PD5, PD6
LCD + RTC SDA = PC4 (A4)   LCD + RTC SCL = PC5 (A5)
L298N IN1 = PB2 (D10)      L298N IN2 = PB3 (D11)   (keep the ENA jumper)
Buzzer = PB4 (D12)         Status LED = PB5 (D13)
UART TX = PD1, RX = PD0    (serial monitor at 9600 baud)

CONTROL
Type the setpoint (1 to 60) on the keypad, press # to accept, * to clear.
Temperature > setpoint + 0.5 C : motor forward
Temperature < setpoint - 0.5 C : motor reverse
Inside +/- 0.5 C               : motor stopped
