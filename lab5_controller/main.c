#include "TinyTimber.h"
#include "bridge_controller.h"
#include "serial.h"
#include "display.h"
#include <avr/io.h>

BridgeController controller = { initObject() };

int uart_receive(BridgeController *self, int arg) {
	unsigned char data = UDR0;
	ASYNC(self, handle_sensor, data);
	return 0;
}

int start(BridgeController *self, int arg) {
	serial_init();
	display_init();
	init_bridge(self, 0);
	INSTALL(self, uart_receive, IRQ_USART0_RX);
	return 0;
}

int main(void) {
	return TINYTIMBER(&controller, start, 0);
}