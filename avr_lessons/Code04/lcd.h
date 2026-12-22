/*
 * lcd.h - small HD44780 character LCD driver, 4-bit mode, write only
 *
 * Author : Soner Ayar
 * License: MIT
 *
 * RW must be tied to GND: the driver never reads from the display,
 * it waits for the execution times given in the HD44780 datasheet.
 */

#ifndef LCD_H_
#define LCD_H_

#include <stdint.h>
#include <avr/io.h>

#ifndef F_CPU
#define F_CPU 16000000UL
#endif

// Display size
#define LCD_COLS	16
#define LCD_ROWS	2

// Control lines (both on the same port)
#define LCD_CTRL_PORT	PORTB
#define LCD_CTRL_DDR	DDRB
#define LCD_RS			PB0		// Arduino D8
#define LCD_E			PB2		// Arduino D10

// Data lines D4..D7: four consecutive pins of one port
#define LCD_DATA_PORT	PORTD
#define LCD_DATA_DDR	DDRD
#define LCD_DATA_SHIFT	4		// D4 = PD4 ... D7 = PD7

void lcd_init(void);
void lcd_clear(void);
void lcd_set_cursor(uint8_t col, uint8_t row);	// both start from 0
void lcd_putc(char c);							// '\n' goes to the next row
void lcd_puts(const char *str);

#endif /* LCD_H_ */
