#ifndef MOTOR_H
#define MOTOR_H

#include <stdint.h>
#include "hbridge.h"

#define MOTOR_STOPPED HBRIDGE_STOPPED
#define MOTOR_FORWARD HBRIDGE_FORWARD
#define MOTOR_REVERSE HBRIDGE_REVERSE

void motor_init(void);
void motor_stop(void);
void motor_forward(void);
void motor_reverse(void);
uint8_t motor_get_direction(void);

#endif
