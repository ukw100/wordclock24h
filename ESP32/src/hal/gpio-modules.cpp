/*---------------------------------------------------------------------------------------------------------------------------------------------------
 * gpio-modules.cpp - small GPIO based modules of the STM32 version in one file:
 *
 *      power       switch for LED supply (MOSFET)
 *      button      user button (hold: start access point)
 *      wpsbutton   WPS button
 *      adc         ADC for LDR (brightness sensor)
 *---------------------------------------------------------------------------------------------------------------------------------------------------
 */
#include <Arduino.h>
#include "pins.h"
extern "C" void log_uart_puts (const char *);
#define log_message(s)  do { log_uart_puts (s); log_uart_puts ("\r\n"); } while (0)
#include "power.h"
#include "button.h"
#include "wpsbutton.h"
#include "adc.h"

POWER_GLOBALS       power;
ADC_GLOBALS         gadc;

/*---------------------------------------------------------------------------------------------------------------------------------------------------
 * power
 *---------------------------------------------------------------------------------------------------------------------------------------------------
 */
extern "C" void
power_init (void)
{
    pinMode (PIN_POWER, OUTPUT);
    digitalWrite (PIN_POWER, LOW);
    power.is_on = 0;
}

extern "C" void
power_on (void)
{
    if (power.is_on != 1)
    {
        digitalWrite (PIN_POWER, HIGH);
        log_message ("switching power on");
        power.is_on = 1;
    }
}

extern "C" void
power_off (void)
{
    if (power.is_on != 0)
    {
        digitalWrite (PIN_POWER, LOW);
        log_message ("switching power off");
        power.is_on = 0;
    }
}

/*---------------------------------------------------------------------------------------------------------------------------------------------------
 * buttons (active low)
 *---------------------------------------------------------------------------------------------------------------------------------------------------
 */
extern "C" void
button_init (void)
{
    pinMode (PIN_BUTTON, INPUT_PULLUP);
}

extern "C" uint_fast8_t
button_pressed (void)
{
    return digitalRead (PIN_BUTTON) == LOW ? 1 : 0;
}

extern "C" void
wpsbutton_init (void)
{
    pinMode (PIN_WPS_BUTTON, INPUT_PULLUP);
}

extern "C" uint_fast8_t
wpsbutton_pressed (void)
{
    return digitalRead (PIN_WPS_BUTTON) == LOW ? 1 : 0;
}

/*---------------------------------------------------------------------------------------------------------------------------------------------------
 * ADC for LDR: 12 bit, ADC1 only (ADC2 is not usable together with WiFi). The STM32 version starts a conversion and polls for the result,
 * here a conversion needs only a few microseconds, so we do it synchronously (average of 8 samples) when the result is polled.
 *---------------------------------------------------------------------------------------------------------------------------------------------------
 */
static uint_fast8_t     conversion_started;

extern "C" void
adc_init (void)
{
    analogReadResolution (12);
    analogSetPinAttenuation (PIN_LDR, ADC_11db);
    pinMode (PIN_LDR, INPUT);
    gadc.is_up = 1;
}

extern "C" void
adc_start_single_conversion (void)
{
    if (gadc.is_up)
    {
        conversion_started = 1;
    }
}

extern "C" uint_fast8_t
adc_poll_conversion_value (uint16_t * value_p)
{
    if (conversion_started)
    {
        uint32_t sum = 0;

        for (int i = 0; i < 8; i++)
        {
            sum += analogRead (PIN_LDR);
        }

        *value_p = (uint16_t) (sum / 8);
        conversion_started = 0;
        return 1;
    }

    return 0;
}
