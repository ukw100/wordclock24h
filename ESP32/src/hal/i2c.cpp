/*---------------------------------------------------------------------------------------------------------------------------------------------------
 * i2c.cpp - I2C master (for the DS3231 RTC), based on Arduino Wire
 *
 * Same interface as the STM32 driver: slave_addr is the 8 bit address (7 bit address << 1, as used in rtc.c), the register address can be
 * 8 or 16 bit. All functions return I2C_OK (0) or a negative error code.
 *---------------------------------------------------------------------------------------------------------------------------------------------------
 */
#include <Arduino.h>
#include <Wire.h>
#include "pins.h"
#include "i2c.h"

static bool     i2c_started;

extern "C" void
i2c_init (uint32_t clockspeed)
{
    if (! i2c_started)
    {
        Wire.begin (PIN_I2C_SDA, PIN_I2C_SCL, clockspeed);
        i2c_started = true;
    }
    else
    {
        Wire.setClock (clockspeed);
    }
}

static int_fast16_t
i2c_set_address (uint_fast8_t slave_addr, uint_fast16_t addr, uint_fast8_t is_16_bit_addr, bool stop)
{
    Wire.beginTransmission ((uint8_t) (slave_addr >> 1));

    if (is_16_bit_addr)
    {
        Wire.write ((uint8_t) (addr >> 8));
    }

    Wire.write ((uint8_t) (addr & 0xFF));

    return Wire.endTransmission (stop) == 0 ? I2C_OK : I2C_ERROR_NO_FLAG_ADDR;
}

extern "C" int_fast16_t
i2c_read (uint_fast8_t slave_addr, uint_fast16_t addr, uint_fast8_t is_16_bit_addr, uint8_t * data, uint_fast16_t cnt)
{
    int_fast16_t rtc = i2c_set_address (slave_addr, addr, is_16_bit_addr, false);   // repeated start

    if (rtc != I2C_OK)
    {
        return rtc;
    }

    if (Wire.requestFrom ((uint8_t) (slave_addr >> 1), (size_t) cnt) != cnt)
    {
        return I2C_ERROR_NO_FLAG_RXNE;
    }

    for (uint_fast16_t i = 0; i < cnt; i++)
    {
        data[i] = (uint8_t) Wire.read ();
    }

    return I2C_OK;
}

extern "C" int_fast16_t
i2c_write (uint_fast8_t slave_addr, uint_fast16_t addr, uint_fast8_t is_16_bit_addr, uint8_t * data, uint_fast16_t cnt)
{
    Wire.beginTransmission ((uint8_t) (slave_addr >> 1));

    if (is_16_bit_addr)
    {
        Wire.write ((uint8_t) (addr >> 8));
    }

    Wire.write ((uint8_t) (addr & 0xFF));
    Wire.write (data, cnt);

    return Wire.endTransmission (true) == 0 ? I2C_OK : I2C_ERROR_NO_FLAG_TXE;
}
