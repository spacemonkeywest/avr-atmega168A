#include "lcd.h"
#include "i2c.h"
#include <util/delay.h>

static uint8_t lcd_addr;     // I2C address of the backpack (e.g., 0x27 or 0x3F)

static void lcd_send_nibble(uint8_t nibble, uint8_t rs_mode)
{
    // Combine the data nibble (placed in high bits) with the RS bit (bit 0)
    uint8_t data = (nibble & 0xF0) | (rs_mode ? 0x01 : 0x00);
    
    i2c_start(lcd_addr);
    
    // Pulse the Enable pin (bit 2 = E)
    i2c_write(data | 0x04);   // Set E high
    _delay_us(2);             // Short delay for enable pulse width
    i2c_write(data & 0xFB);   // Set E low (0xFB = 11111011, clears bit 2)
    
    i2c_stop();
    
    _delay_us(50);            // Small delay between nibbles
}

static void lcd_send_byte(uint8_t data, uint8_t rs_mode)
{
    // Send high nibble (bits 4-7) first
    lcd_send_nibble(data & 0xF0, rs_mode);
    
    // Send low nibble (bits 0-3) second
    lcd_send_nibble((data << 4) & 0xF0, rs_mode);
}

void lcd_init(uint8_t i2c_address)
{
    // Step 1: Wait for LCD to power up (required >15ms)
    _delay_ms(50);
    
    // Step 2: Send 0x30 three times (8-bit mode initialization)
    lcd_send_nibble(0x30, 0);
    _delay_ms(5);
    lcd_send_nibble(0x30, 0);
    _delay_ms(1);
    lcd_send_nibble(0x30, 0);
    _delay_ms(1);
    
    // Step 3: Switch to 4-bit mode
    lcd_send_nibble(0x20, 0);
    _delay_ms(1);
    
    // Step 4: Function set (4-bit, 2 lines, 5x8 font)
    lcd_send_byte(0x28, 0);
    _delay_ms(1);
    
    // Step 5: Display off (while we configure)
    lcd_send_byte(0x08, 0);
    _delay_ms(1);
    
    // Step 6: Clear display
    lcd_send_byte(0x01, 0);
    _delay_ms(2);
    
    // Step 7: Entry mode set (increment cursor, no shift)
    lcd_send_byte(0x06, 0);
    _delay_ms(1);
    
    // Step 8: Display on (display on, cursor off, blink off)
    lcd_send_byte(0x0C, 0);
    _delay_ms(1);

}

void lcd_clear(void)
{
    lcd_send_byte(0x01, 0);  // Clear display command
    _delay_ms(2);            // Clear takes >1.5ms
}

void lcd_set_cursor(uint8_t col, uint8_t row)
{
    // DDRAM addresses: row 0 = 0x00-0x0F, row 1 = 0x40-0x4F
    uint8_t address = col + (row * 0x40);
    lcd_send_byte(0x80 | address, 0);  // Set DDRAM address command
}

void lcd_putchar(char c)
{
    lcd_send_byte((uint8_t)c, 1);  // 1 = data mode
}

void lcd_print(const char* str)
{
    while (*str) {
        lcd_putchar(*str++);
    }
}