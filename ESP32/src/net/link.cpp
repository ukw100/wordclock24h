/*---------------------------------------------------------------------------------------------------------------------------------------------------
 * link.cpp - in-memory UART between the clock task (app) and the network task (net), see link.h
 *
 * Both directions use FreeRTOS stream buffers (single writer, single reader). If a buffer is full, the writer waits (flow control like a
 * UART with handshake). The app side never waits longer than 200 ms, so a stuck network task can't freeze the display.
 *---------------------------------------------------------------------------------------------------------------------------------------------------
 */
#include <Arduino.h>
#include "freertos/stream_buffer.h"
#include "link.h"

#define LINK_TO_NET_SIZE        4096                                        // app -> net: commands
#define LINK_TO_APP_SIZE        16384                                       // net -> app: messages, file data, HTTP answers

static StreamBufferHandle_t     to_net;
static StreamBufferHandle_t     to_app;

HostStream                      HostSerial;

void
link_init (void)
{
    if (! to_net)
    {
        to_net = xStreamBufferCreate (LINK_TO_NET_SIZE, 1);
        to_app = xStreamBufferCreate (LINK_TO_APP_SIZE, 1);
    }
}

/*---------------------------------------------------------------------------------------------------------------------------------------------------
 * net side: class HostStream
 *---------------------------------------------------------------------------------------------------------------------------------------------------
 */
int
HostStream::available (void)
{
    if (pushback >= 0)
    {
        return 1 + (int) xStreamBufferBytesAvailable (to_net);
    }

    return (int) xStreamBufferBytesAvailable (to_net);
}

int
HostStream::read (void)
{
    uint8_t ch;

    if (pushback >= 0)
    {
        ch = (uint8_t) pushback;
        pushback = -1;
        return ch;
    }

    if (xStreamBufferReceive (to_net, &ch, 1, 0) == 1)
    {
        return ch;
    }

    return -1;
}

int
HostStream::peek (void)
{
    if (pushback < 0)
    {
        uint8_t ch;

        if (xStreamBufferReceive (to_net, &ch, 1, 0) == 1)
        {
            pushback = ch;
        }
    }

    return pushback;
}

size_t
HostStream::write (uint8_t ch)
{
    return write (&ch, 1);
}

size_t
HostStream::write (const uint8_t * buf, size_t len)
{
    size_t  done = 0;

    while (done < len)
    {
        size_t n = xStreamBufferSend (to_app, buf + done, len - done, pdMS_TO_TICKS (1000));

        if (n == 0)                                                         // app does not read: drop data after 1 sec
        {
            break;
        }

        done += n;
    }

    return done;
}

/*---------------------------------------------------------------------------------------------------------------------------------------------------
 * app side: functions called by esp8266.c (UART_PREFIX = esp8266)
 *---------------------------------------------------------------------------------------------------------------------------------------------------
 */
extern "C" void
esp8266_uart_init (uint32_t baud)
{
    (void) baud;
    link_init ();
}

extern "C" void
esp8266_uart_putc (uint_fast8_t ch)
{
    uint8_t c = (uint8_t) ch;

    xStreamBufferSend (to_net, &c, 1, pdMS_TO_TICKS (200));
}

extern "C" void
esp8266_uart_puts (const char * s)
{
    xStreamBufferSend (to_net, s, strlen (s), pdMS_TO_TICKS (200));
}

extern "C" uint_fast16_t
esp8266_uart_write (char * buf, uint_fast16_t len)
{
    return (uint_fast16_t) xStreamBufferSend (to_net, buf, len, pdMS_TO_TICKS (200));
}

extern "C" uint_fast16_t
esp8266_uart_read (char * buf, uint_fast16_t len)
{
    return (uint_fast16_t) xStreamBufferReceive (to_app, buf, len, 0);
}

extern "C" uint_fast16_t
esp8266_uart_rsize (void)
{
    return (uint_fast16_t) xStreamBufferBytesAvailable (to_app);
}

extern "C" uint_fast8_t
esp8266_uart_char_available (void)
{
    return xStreamBufferBytesAvailable (to_app) > 0;
}

extern "C" uint_fast8_t
esp8266_uart_poll (uint_fast8_t * chp)
{
    uint8_t ch;

    if (xStreamBufferReceive (to_app, &ch, 1, 0) == 1)
    {
        *chp = ch;
        return 1;
    }

    return 0;
}

extern "C" uint_fast8_t
esp8266_uart_getc (void)
{
    uint8_t ch;

    xStreamBufferReceive (to_app, &ch, 1, portMAX_DELAY);
    return ch;
}

extern "C" void
esp8266_uart_flush (void)
{
}
