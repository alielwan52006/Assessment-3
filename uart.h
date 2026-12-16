#ifndef UART_H
#define UART_H

#include <stdint.h>

void uart_init(void);
void uart_send_char(char data);
void uart_send_string(const char *text);
uint8_t uart_data_available(void);
char uart_receive_char(void);

#endif
