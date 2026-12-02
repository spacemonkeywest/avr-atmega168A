#ifndef I2C_H
#define I2C_H

#include <stdint.h>

void i2c_init(void);
void i2c_start(uint8_t address);    // lcd address (usually 0x27 or 0x3F)
void i2c_write(uint8_t data);       // Byte to be written
void i2c_stop(void);

#endif // I2C_H