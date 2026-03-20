#include "display.h"

void lcd_init(void);
void writeChar(char ch, int pos);

void display_init(void) {
	lcd_init();
}

static void write_two_digits(int value, int pos) {
	if (value < 0) value = 0;
	if (value > 99) value = 99;

	writeChar('0' + (value / 10), pos);
	writeChar('0' + (value % 10), pos + 1);
}

void display_status(int northQueue, int southQueue, int bridgeCount) {
	write_two_digits(northQueue, 0);   /* positions 0,1 */
	write_two_digits(southQueue, 2);   /* positions 2,3 */
	write_two_digits(bridgeCount, 4);  /* positions 4,5 */
}