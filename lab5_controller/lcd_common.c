#include <avr/io.h>
#include <stdint.h>
#include "lcd_common.h"

static volatile uint8_t* lcd_reg_ptr(uint8_t reg_index)
{
	switch (reg_index)
	{
		case 0:  return &LCDDR0;
		case 1:  return &LCDDR1;
		case 2:  return &LCDDR2;
		case 3:  return &LCDDR3;

		case 5:  return &LCDDR5;
		case 6:  return &LCDDR6;
		case 7:  return &LCDDR7;
		case 8:  return &LCDDR8;

		case 10: return &LCDDR10;
		case 11: return &LCDDR11;
		case 12: return &LCDDR12;
		case 13: return &LCDDR13;

		case 15: return &LCDDR15;
		case 16: return &LCDDR16;
		case 17: return &LCDDR17;
		case 18: return &LCDDR18;

		default: return 0;
	}
}

void lcd_init(void)
{
	LCDCRB = (1 << LCDCS) |
	(1 << LCDMUX1) |
	(1 << LCDMUX0) |
	(1 << LCDPM2) |
	(1 << LCDPM1) |
	(1 << LCDPM0);

	LCDFRR = (1 << LCDCD2) |
	(1 << LCDCD1) |
	(1 << LCDCD0);

	LCDCCR = (1 << LCDCC3) |
	(1 << LCDCC2) |
	(1 << LCDCC1) |
	(1 << LCDCC0);

	LCDCRA = (1 << LCDEN) |
	(1 << LCDAB);
}

void lcd_clear_all(void)
{
	LCDDR0  = 0;
	LCDDR1  = 0;
	LCDDR2  = 0;
	LCDDR3  = 0;

	LCDDR5  = 0;
	LCDDR6  = 0;
	LCDDR7  = 0;
	LCDDR8  = 0;

	LCDDR10 = 0;
	LCDDR11 = 0;
	LCDDR12 = 0;
	LCDDR13 = 0;

	LCDDR15 = 0;
	LCDDR16 = 0;
	LCDDR17 = 0;
	LCDDR18 = 0;
}

void lcd_set_bit(uint8_t reg_index, uint8_t bit_index, uint8_t value)
{
	volatile uint8_t *reg = lcd_reg_ptr(reg_index);

	if (reg == 0)
	return;

	if (value)
	*reg |= (1 << bit_index);
	else
	*reg &= ~(1 << bit_index);
}

void lcd_toggle_bit(uint8_t reg_index, uint8_t bit_index)
{
	volatile uint8_t *reg = lcd_reg_ptr(reg_index);

	if (reg == 0)
	return;

	*reg ^= (1 << bit_index);
}

static const uint16_t digit_font[10] =
{
	/* 0 */ 0x1551,
	/* 1 */ 0x0110,
	/* 2 */ 0x1E11,
	/* 3 */ 0x1B11,
	/* 4 */ 0x0B50,
	/* 5 */ 0x1B41,
	/* 6 */ 0x1F41,
	/* 7 */ 0x0111,
	/* 8 */ 0x1F51,
	/* 9 */ 0x1B51
};


void lcd_write_scc(uint16_t scc, int pos)
{
	volatile uint8_t *r0;
	volatile uint8_t *r1;
	volatile uint8_t *r2;
	volatile uint8_t *r3;

	uint8_t nib0 =  scc        & 0x0F;   // LCDDRx
	uint8_t nib1 = (scc >> 4)  & 0x0F;   // LCDDRx+5
	uint8_t nib2 = (scc >> 8)  & 0x0F;   // LCDDRx+10
	uint8_t nib3 = (scc >> 12) & 0x0F;   // LCDDRx+15

	if (pos < 0 || pos > 5)
	return;


	uint8_t x = pos / 2;
	uint8_t shift = (pos % 2) ? 4 : 0;

	r0 = lcd_reg_ptr(x);
	r1 = lcd_reg_ptr(x + 5);
	r2 = lcd_reg_ptr(x + 10);
	r3 = lcd_reg_ptr(x + 15);

	if (!r0 || !r1 || !r2 || !r3)
	return;

	*r0 &= ~(0x0F << shift);
	*r1 &= ~(0x0F << shift);
	*r2 &= ~(0x0F << shift);
	*r3 &= ~(0x0F << shift);

	*r0 |= (nib0 << shift);
	*r1 |= (nib1 << shift);
	*r2 |= (nib2 << shift);
	*r3 |= (nib3 << shift);
}

void writeChar(char ch, int pos)
{
	if (pos < 0 || pos > 5)
	return;
	
	if (ch >= '0' && ch <= '9')
	{
		lcd_write_scc(digit_font[ch - '0'], pos);
	}
	else
	{
		lcd_write_scc(0x0000, pos);
	}
}