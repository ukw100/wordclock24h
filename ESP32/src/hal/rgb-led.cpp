/*---------------------------------------------------------------------------------------------------------------------------------------------------
 * rgb-led.cpp - onboard RGB LED (WS2812 on GPIO21) shows the WLAN status and flashes white on received IR telegrams
 *
 *      WLAN connected          green, steady
 *      access point mode       blue, blinking slowly (1 Hz)
 *      connecting / lost       orange, blinking fast (5 Hz)
 *      IR telegram received    white flash (150 ms), overrides the WLAN color
 *
 * The colors are dim on purpose (the LED is very bright). The LED is only written when its color changes.
 *---------------------------------------------------------------------------------------------------------------------------------------------------
 */
#include <Arduino.h>
#include "pins.h"
#include "rgb-led.h"

#define IR_FLASH_MS         150

static volatile uint32_t    ir_flash_until = 0;
static volatile uint8_t     ir_flash_flag  = 0;

extern "C" void
rgb_led_ir_flash (void)
{
    ir_flash_until = millis () + IR_FLASH_MS;
    ir_flash_flag  = 1;
}

extern "C" void
rgb_led_update (int wlan_state)
{
    static uint32_t last_color = 0xFFFFFFFF;
    uint32_t        now = millis ();
    uint8_t         r = 0, g = 0, b = 0;

    if (ir_flash_flag && (int32_t) (ir_flash_until - now) > 0)
    {
        r = g = b = 24;
    }
    else
    {
        ir_flash_flag = 0;

        switch (wlan_state)
        {
            case RGB_LED_WLAN_CONNECTED:
                g = 16;
                break;
            case RGB_LED_WLAN_AP:
                if ((now / 500) & 1)
                {
                    b = 24;
                }
                break;
            default:
                if ((now / 100) & 1)
                {
                    r = 24;
                    g = 8;
                }
                break;
        }
    }

    uint32_t color = ((uint32_t) r << 16) | ((uint32_t) g << 8) | b;

    if (color != last_color)
    {
        last_color = color;
        neopixelWrite (PIN_RGB_LED, r, g, b);
    }
}
