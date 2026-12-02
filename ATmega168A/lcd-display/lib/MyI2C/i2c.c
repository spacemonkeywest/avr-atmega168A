#include "i2c.h"
#include <avr/io.h>

/*
    Registers used in this implementation:

    TWCR stands for TWI Control Register (used for controlling the I2C communication)
    TWSR stands for TWI Status Register (used for checking the status of the I2C communication)
    TWBR stands for TWI Bit Rate Register (used for setting the clock frequency of the I2C communication)
    TWDR stands for TWI Data Register (used for sending and receiving data over I2C)
    TWINT stands for TWI Interrupt Flag (set when the I2C operation is complete)
    TWSTA stands for TWI START Condition Bit (set to send a START condition)
    TWSTO stands for TWI STOP Condition Bit (set to send a STOP condition)
    TWEN stands for TWI Enable Bit (set to enable the TWI interface)
*/

// I2C (TWI) implementation for AVR microcontrollers
void i2c_init(void)
{
    TWSR = 0x00;   // Prescaler value = 1
    TWBR = 0x0A;   // SCL frequency = CPU frequency / (16 + 2 * TWBR * prescaler)
}

// Start i2c
// TWCR stands for TWI Control Register (used for controlling the I2C communication)
// TWINT stands for TWI Interrupt Flag (set when the I2C operation is complete)
// TWSTA stands for TWI START Condition Bit (set to send a START condition)
// TWEN stands for TWI Enable Bit (set to enable the TWI interface)
// TWDR stands for TWI Data Register (used for sending and receiving data over I2C)
void i2c_start(uint8_t address)
{
    // Send START condition
    TWCR = (1 << TWINT) | (1 << TWSTA) | (1 << TWEN);   // Clear TWINT (interrupt flag), set TWSTA (start condition) and enable TWI (I2C)
    while (!(TWCR & (1 << TWINT)));     // interrupt flag is set when the START condition has been transmitted

    // Send the address with the write bit (0)
    TWDR = address << 1;                // Ensure the least significant bit is 0 for write
    TWCR = (1 << TWINT) | (1 << TWEN);  // Clear TWINT to start transmission of the address and enable TWI
    while (!(TWCR & (1 << TWINT)));     // Wait for the address to be transmitted
}

void i2c_write(uint8_t data)
{
    TWDR = data;                        // Load the data byte into the TWI Data Register
    TWCR = (1 << TWINT) | (1 << TWEN);  // Clear TWINT to start transmission of the data and enable TWI
    while (!(TWCR & (1 << TWINT)));     // Wait for the data byte to be transmitted
}

void i2c_stop(void)
{
    TWCR = (1 << TWINT) | (1 << TWSTO) | (1 << TWEN);  // Clear TWINT, set TWSTO (stop condition) and enable TWI
    // No need to wait for TWINT here, as the stop condition is sent immediately
}