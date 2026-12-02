#include "lcd.h"

int main(void)
{
    // Use 0x3F (not 0x27)
    lcd_init(0x3F);
    
    // Clear any garbage
    lcd_clear();
    
    // Display something simple
    lcd_print("OK");
    
    while (1);
}