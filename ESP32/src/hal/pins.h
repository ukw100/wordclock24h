/*---------------------------------------------------------------------------------------------------------------------------------------------------
 * pins.h - pin assignment for ESP32-S3 (target: Waveshare ESP32-S3-Zero / compatible "Zero" or "SuperMini" boards)
 *
 * Rules used for the assignment:
 *   - no strapping pins (GPIO0, GPIO3, GPIO45, GPIO46), no USB pins (GPIO19, GPIO20), no flash/PSRAM pins (GPIO26..GPIO37)
 *   - analog input only on ADC1 (ADC2 cannot be used while WiFi is active)
 *
 * All pins can be overridden in platformio.ini with -DPIN_xxx=n
 *---------------------------------------------------------------------------------------------------------------------------------------------------
 */
#ifndef PINS_H
#define PINS_H

#ifndef PIN_LED_DATA
#  define PIN_LED_DATA          5                       // WS2812/SK6812 data (through 74AHCT125 level shifter, 3.3V -> 5V)
                                                        // -DLED_DATA_INVERT=1: inverted output, for a level shifter with one N-MOSFET (e.g. 2N7002:
                                                        // gate via 100R to this pin and 10k to 3.3V, source GND, drain via 470R to 5V and via 330R to DIN)
#endif
#ifndef PIN_I2C_SDA
#  define PIN_I2C_SDA           8                       // DS3231 RTC
#endif
#ifndef PIN_I2C_SCL
#  define PIN_I2C_SCL           9
#endif
#ifndef PIN_LDR
#  define PIN_LDR               1                       // LDR voltage divider, ADC1_CH0
#endif
#ifndef PIN_BUTTON
#  define PIN_BUTTON            2                       // user button, active low, internal pullup (hold 5 sec: start access point)
#endif
#ifndef PIN_WPS_BUTTON
#  define PIN_WPS_BUTTON        6                       // WPS button, active low, internal pullup
#endif
#ifndef PIN_POWER
#  define PIN_POWER             7                       // power switch of LED supply (MOSFET), active high
#endif
#ifndef PIN_ONEWIRE
#  define PIN_ONEWIRE           10                      // DS18B20, 4k7 pullup to 3.3V
#endif
#ifndef PIN_DFPLAYER_TX
#  define PIN_DFPLAYER_TX       11                      // ESP32 TX -> DFPlayer RX (through 1k resistor)
#endif
#ifndef PIN_DFPLAYER_RX
#  define PIN_DFPLAYER_RX       12                      // ESP32 RX <- DFPlayer TX
#endif
#ifndef PIN_IR
#  define PIN_IR                4                       // TSOP4838 or TSOP31238 IR receiver output (IRMP), active low, 3.3V supply
#endif
#ifndef PIN_RGB_LED
#  define PIN_RGB_LED           21                      // onboard WS2812 RGB LED of the Waveshare ESP32-S3-Zero (WLAN status, IR hits)
#endif

#endif // PINS_H
