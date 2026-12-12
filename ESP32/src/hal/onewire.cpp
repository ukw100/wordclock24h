/*---------------------------------------------------------------------------------------------------------------------------------------------------
 * onewire.cpp - 1-Wire master (bit banging) for DS18B20 / DS18S20
 *
 * The bus pin is configured as open drain with external 4k7 pullup. Bit slots are timing critical (some microseconds), so every slot is done
 * with interrupts disabled on the current core (max. ~85 us). The reset/presence sequence is not that critical and runs with interrupts enabled.
 *---------------------------------------------------------------------------------------------------------------------------------------------------
 */
#include <Arduino.h>
#include "pins.h"
#include "onewire.h"

static portMUX_TYPE     ow_mux = portMUX_INITIALIZER_UNLOCKED;

#define DATA_LOW        digitalWrite (PIN_ONEWIRE, LOW)
#define DATA_HIGH       digitalWrite (PIN_ONEWIRE, HIGH)
#define DATA_READ       digitalRead  (PIN_ONEWIRE)

extern "C" uint_fast8_t
onewire_reset (void)
{
    uint_fast8_t    rtc = 0;
    uint32_t        t0;
    uint32_t        low_time = 0;
    bool            was_low  = false;

    delayMicroseconds (100);
    DATA_LOW;
    delayMicroseconds (560);
    DATA_HIGH;
    delayMicroseconds (20);

    t0 = micros ();

    while (micros () - t0 < 300)                                            // measure duration of presence pulse
    {
        if (DATA_READ == LOW)
        {
            if (! was_low)
            {
                was_low  = true;
                low_time = micros ();
            }
        }
        else if (was_low)
        {
            low_time = micros () - low_time;
            break;
        }
    }

    if (was_low && low_time > 1000)                                         // window ended while the presence pulse was still low
    {
        low_time = micros () - low_time;
    }

    if (! was_low || low_time > 1000)
    {
        low_time = 0;
    }

    delayMicroseconds (50);

    if (low_time > 30 && DATA_READ == HIGH)
    {
        rtc = 1;
    }

    delayMicroseconds (120);
    return rtc;
}

extern "C" uint_fast8_t
onewire_read_bit (void)
{
    uint_fast8_t rtc;

    portENTER_CRITICAL (&ow_mux);
    DATA_LOW;
    delayMicroseconds (3);
    DATA_HIGH;
    delayMicroseconds (8);                                                  // sample well inside the 15 us window of the slave
    rtc = (DATA_READ == HIGH) ? 1 : 0;
    delayMicroseconds (50);
    portEXIT_CRITICAL (&ow_mux);
    return rtc;
}

extern "C" uint8_t
onewire_read_byte (void)
{
    uint8_t rtc  = 0;
    uint8_t mask = 0x01;

    for (int idx = 0; idx < 8; idx++)
    {
        if (onewire_read_bit ())
        {
            rtc |= mask;
        }
        mask <<= 1;
    }

    return rtc;
}

extern "C" void
onewire_read (uint8_t * value, uint8_t len)
{
    while (len--)
    {
        *value++ = onewire_read_byte ();
    }
}

extern "C" void
onewire_write_byte (uint8_t value)
{
    uint8_t mask = 0x01;

    for (int idx = 0; idx < 8; idx++)
    {
        portENTER_CRITICAL (&ow_mux);

        if (value & mask)
        {
            DATA_LOW;                                                       // write 1
            delayMicroseconds (5);
            DATA_HIGH;
            delayMicroseconds (80);
        }
        else
        {
            DATA_LOW;                                                       // write 0
            delayMicroseconds (80);
            DATA_HIGH;
            delayMicroseconds (5);
        }

        portEXIT_CRITICAL (&ow_mux);
        mask <<= 1;
    }
}

extern "C" void
onewire_write (uint8_t * value, uint8_t len)
{
    while (len--)
    {
        onewire_write_byte (*value++);
    }
}

extern "C" uint_fast8_t
onewire_get_rom_code (uint8_t * rom_code)
{
    uint_fast8_t rtc = 0;

    if (onewire_reset ())
    {
        onewire_write_byte (ONEWIRE_READ_ROM_CMD);
        onewire_read (rom_code, 8);
        onewire_reset ();
        rtc = 1;
    }
    else
    {
        memset (rom_code, 0, 8);
    }

    return rtc;
}

extern "C" void
onewire_init (void)
{
    static bool already_called;

    if (! already_called)
    {
        already_called = true;
        pinMode (PIN_ONEWIRE, OUTPUT_OPEN_DRAIN);
        DATA_HIGH;
    }
}
