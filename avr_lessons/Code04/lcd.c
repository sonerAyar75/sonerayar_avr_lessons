/*
 * lcd.c - small HD44780 character LCD driver, 4-bit mode, write only
 *
 * Author : Soner Ayar
 * License: MIT
 */

#include "lcd.h"
#include <util/delay.h>

// HD44780 instructions
#define CMD_CLEAR			0x01
#define CMD_ENTRY_INC		0x06	// cursor moves right, display doesn't shift
#define CMD_DISPLAY_OFF		0x08
#define CMD_DISPLAY_ON		0x0C	// display on, cursor off
#define CMD_4BIT_2LINE		0x28	// 4-bit bus, 2 lines, 5x8 font
#define CMD_SET_ADDRESS		0x80

#define DATA_MASK	(0x0F << LCD_DATA_SHIFT)

static uint8_t current_row;

// Puts 4 bits on D4..D7 and gives one Enable pulse
static void write_nibble(uint8_t nibble)
{
	LCD_DATA_PORT = (LCD_DATA_PORT & ~DATA_MASK) | ((nibble & 0x0F) << LCD_DATA_SHIFT);
	
	LCD_CTRL_PORT |= (1 << LCD_E);
	_delay_us(1);
	LCD_CTRL_PORT &= ~(1 << LCD_E);
	_delay_us(1);
}

// High nibble first, then low nibble
static void write_byte(uint8_t value)
{
	write_nibble(value >> 4);
	write_nibble(value);
	_delay_us(50);		// most instructions need 37 us
}

static void write_command(uint8_t cmd)
{
	LCD_CTRL_PORT &= ~(1 << LCD_RS);
	write_byte(cmd);
}

static void write_data(uint8_t data)
{
	LCD_CTRL_PORT |= (1 << LCD_RS);
	write_byte(data);
}

void lcd_init(void)
{
	LCD_CTRL_PORT &= ~((1 << LCD_RS) | (1 << LCD_E));
	LCD_CTRL_DDR  |= (1 << LCD_RS) | (1 << LCD_E);
	LCD_DATA_DDR  |= DATA_MASK;
	
	_delay_ms(50);		// supply voltage must settle after power-on
	
	// The display may be in 8-bit or 4-bit mode after a reset.
	// Sending 0x3 three times always brings it to 8-bit mode...
	write_nibble(0x03);
	_delay_ms(5);
	write_nibble(0x03);
	_delay_us(150);
	write_nibble(0x03);
	_delay_us(150);
	
	// ...and 0x2 switches it to 4-bit mode.
	write_nibble(0x02);
	_delay_us(150);
	
	write_command(CMD_4BIT_2LINE);
	write_command(CMD_DISPLAY_OFF);
	lcd_clear();
	write_command(CMD_ENTRY_INC);
	write_command(CMD_DISPLAY_ON);
}

void lcd_clear(void)
{
	write_command(CMD_CLEAR);
	_delay_ms(2);		// clear needs 1.52 ms
	current_row = 0;
}

void lcd_set_cursor(uint8_t col, uint8_t row)
{
	// Rows 2 and 3 of a 4-row display continue rows 0 and 1
	static const uint8_t row_start[] = {0x00, 0x40, LCD_COLS, 0x40 + LCD_COLS};
	
	if (row >= LCD_ROWS) row = 0;
	if (col >= LCD_COLS) col = 0;
	
	current_row = row;
	write_command(CMD_SET_ADDRESS | (row_start[row] + col));
}

void lcd_putc(char c)
{
	if (c == '\n')
		lcd_set_cursor(0, current_row + 1);		// after the last row: back to the first
	else
		write_data((uint8_t)c);
}

void lcd_puts(const char *str)
{
	while (*str) lcd_putc(*str++);
}
