#ifndef LCD_H
#define LCD_H

#include <stdint.h>

void lcd_init(uint8_t i2c_address);
void lcd_clear(void);
void lcd_set_cursor(uint8_t col, uint8_t row);
void lcd_putchar(char c);
void lcd_print(const char* str);

#endif // LCD_H