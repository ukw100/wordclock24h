/*---------------------------------------------------------------------------------------------------------------------------------------------------
 * link.h - in-memory replacement of the UART between STM32 and ESP8266
 *
 * On the original hardware the STM32 (clock logic) and the ESP8266 (WiFi, web interface, NTP, weather) talk over a UART with a line based text
 * protocol (see header of net.cpp). On the ESP32 both parts run as separate FreeRTOS tasks and the same protocol is carried over two
 * stream buffers:
 *
 *      app task  ---- esp8266_uart_putc() ---->  stream buffer  ---->  HostSerial.read()   ----  net task
 *      app task  <--- esp8266_uart_getc() -----  stream buffer  <----  HostSerial.write()  ----  net task
 *
 * "HostSerial" is used in the network code where "Serial" has been used on the ESP8266.
 *---------------------------------------------------------------------------------------------------------------------------------------------------
 */
#ifndef LINK_H
#define LINK_H

#include <Arduino.h>

class HostStream : public Stream
{
    public:
        void    begin (unsigned long baud) { (void) baud; }
        int     available (void);
        int     read (void);
        int     peek (void);
        void    flush (void) { }
        size_t  write (uint8_t);
        size_t  write (const uint8_t *, size_t);
        using Print::write;

    private:
        int     pushback = -1;
};

extern HostStream   HostSerial;

extern void         link_init (void);

#endif
