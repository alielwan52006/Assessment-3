#ifndef INPUTOUTPUT_H
#define INPUTOUTPUT_H

#include <stdint.h>

void io_init(void);
void led_set(uint8_t state);
void buzzer_set(uint8_t state);
void buzzer_beep(uint16_t time_ms);

#endif
