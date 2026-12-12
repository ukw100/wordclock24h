/*---------------------------------------------------------------------------------------------------------------------------------------------------
 * uart.cpp - log UART (USB CDC console) and DFPlayer UART (UART1) for ESP32-S3
 *---------------------------------------------------------------------------------------------------------------------------------------------------
 */
#include <Arduino.h>
#include "pins.h"

#define IMPLEMENT_UART(prefix, port)                                                                                                    \
extern "C" uint_fast8_t prefix##_uart_char_available (void) { return port.available () > 0; }                                           \
extern "C" uint_fast8_t prefix##_uart_getc (void)  { while (! port.available ()) { delay (1); } return (uint_fast8_t) port.read (); }   \
extern "C" uint_fast8_t prefix##_uart_poll (uint_fast8_t * chp)                                                                         \
{ if (port.available () > 0) { *chp = (uint_fast8_t) port.read (); return 1; } return 0; }                                              \
extern "C" uint_fast16_t prefix##_uart_rsize (void) { return (uint_fast16_t) port.available (); }                                       \
extern "C" void prefix##_uart_putc (uint_fast8_t ch) { port.write ((uint8_t) ch); }                                                     \
extern "C" void prefix##_uart_puts (const char * s)  { port.write ((const uint8_t *) s, strlen (s)); }                                  \
extern "C" uint_fast16_t prefix##_uart_read (char * buf, uint_fast16_t n) { return (uint_fast16_t) port.readBytes (buf, n); }           \
extern "C" uint_fast16_t prefix##_uart_write (char * buf, uint_fast16_t n) { return (uint_fast16_t) port.write ((const uint8_t *) buf, n); }

/*---------------------------------------------------------------------------------------------------------------------------------------------------
 * log: Serial = USB CDC
 *---------------------------------------------------------------------------------------------------------------------------------------------------
 */
IMPLEMENT_UART(log, Serial)

extern "C" void
log_uart_init (uint32_t baud)
{
    Serial.setTxBufferSize (4096);                                          // default 256 bytes: log bursts at start would be truncated
    Serial.begin (baud);
#if ARDUINO_USB_CDC_ON_BOOT
    uint32_t t0 = millis ();

    while (! Serial && millis () - t0 < 3000)                               // the USB port re-appears after each reset: give the terminal
    {                                                                       // a moment to connect, so the start messages are not lost
        delay (10);
    }

    Serial.setTxTimeoutMs (0);                                              // never block if no terminal is connected
#endif
}

extern "C" void
log_uart_flush (void)
{
    // do not call Serial.flush (): with USB CDC and no terminal connected it can block
}

/*---------------------------------------------------------------------------------------------------------------------------------------------------
 * dfplayer: Serial1
 *---------------------------------------------------------------------------------------------------------------------------------------------------
 */
IMPLEMENT_UART(dfplayer, Serial1)

extern "C" void
dfplayer_uart_init (uint32_t baud)
{
    Serial1.begin (baud, SERIAL_8N1, PIN_DFPLAYER_RX, PIN_DFPLAYER_TX);
}

extern "C" void
dfplayer_uart_flush (void)
{
    Serial1.flush ();
}
