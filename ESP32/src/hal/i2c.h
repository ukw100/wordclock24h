#ifndef I2C_H
#define I2C_H

#include <stdint.h>

#define I2C_OK                  (0)
#define I2C_ERROR_NO_FLAG_SB    (-1)
#define I2C_ERROR_NO_FLAG_ADDR  (-2)
#define I2C_ERROR_NO_FLAG_TXE   (-3)
#define I2C_ERROR_NO_TXE_OR_BTF (-4)
#define I2C_ERROR_NO_FLAG_SB2   (-5)
#define I2C_ERROR_NO_FLAG_ADDR2 (-6)
#define I2C_ERROR_NO_FLAG_RXNE  (-7)

#ifdef __cplusplus
extern "C" {
#endif
extern void             i2c_init  (uint32_t);
extern int_fast16_t     i2c_read  (uint_fast8_t, uint_fast16_t, uint_fast8_t, uint8_t *, uint_fast16_t);    // slave_addr is 8 bit (7 bit << 1)
extern int_fast16_t     i2c_write (uint_fast8_t, uint_fast16_t, uint_fast8_t, uint8_t *, uint_fast16_t);
#ifdef __cplusplus
}
#endif

#endif
