#ifndef I2C_H
#define I2C_H

// RM0454 Table 5: I2C1 0x4000 5400, I2C2 0x4000 5800
// @todo g070: hal not implemented yet, see src/i2c.c (mocked)
enum { I2c1Base = 0x40005400, I2c2Base = 0x40005800 };

void i2c_init(void);
void i2c_write(char*, char, char);
char i2c_read_single(char, char, char);

#endif
