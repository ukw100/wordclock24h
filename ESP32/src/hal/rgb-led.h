/*---------------------------------------------------------------------------------------------------------------------------------------------------
 * rgb-led.h - onboard RGB LED (WS2812 on GPIO21 of the Waveshare ESP32-S3-Zero)
 *---------------------------------------------------------------------------------------------------------------------------------------------------
 */
#ifndef RGB_LED_H
#define RGB_LED_H

#ifdef __cplusplus
extern "C" {
#endif

#define RGB_LED_WLAN_CONNECTING     0                   // orange, blinking fast
#define RGB_LED_WLAN_CONNECTED      1                   // green, steady
#define RGB_LED_WLAN_AP             2                   // blue, blinking slowly

extern void     rgb_led_update (int wlan_state);        // call regularly from the net task
extern void     rgb_led_ir_flash (void);                // white flash: an IR telegram has been received (call from any task)

#ifdef __cplusplus
}
#endif

#endif
