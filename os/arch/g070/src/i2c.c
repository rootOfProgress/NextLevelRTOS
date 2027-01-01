/*
 * STM32G070 i2c - MOCK
 * @todo g070: implement (RM0454 25)
 */
#include "i2c.h"
#include "lang.h"

void i2c_init(void) {}
void i2c_write(UNUSED char* buffer, UNUSED char address, UNUSED char length) {}
char i2c_read_single(UNUSED char address, UNUSED char reg, UNUSED char flags) { return 0; }
