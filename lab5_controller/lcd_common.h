#ifndef LCD_COMMON_H
#define LCD_COMMON_H

#include <stdint.h>

void lcd_init(void);
void lcd_clear_all(void);

void lcd_set_bit(uint8_t reg_index, uint8_t bit_index, uint8_t value);
void lcd_toggle_bit(uint8_t reg_index, uint8_t bit_index);

#endif