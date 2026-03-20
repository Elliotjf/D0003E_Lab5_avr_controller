#include "serial.h"
#include <avr/io.h>

void serial_init(void) {
	UBRR0H = 0;
	UBRR0L = 51; // 9600 baud @ 8MHz

	UCSR0B = (1 << RXEN0) | (1 << TXEN0) | (1 << RXCIE0);
	UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

void serial_send(uint8_t data) {
	while (!(UCSR0A & (1 << UDRE0)));
	UDR0 = data;
}