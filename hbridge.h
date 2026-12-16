#ifndef HBRIDGE_H
#define HBRIDGE_H

#include <stdint.h>

#define HBRIDGE_STOPPED 0
#define HBRIDGE_FORWARD 1
#define HBRIDGE_REVERSE 2

void hbridge_init(void);
void hbridge_stop(void);
void hbridge_forward(void);
void hbridge_reverse(void);
uint8_t hbridge_get_direction(void);

#endif
