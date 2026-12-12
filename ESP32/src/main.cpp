/*---------------------------------------------------------------------------------------------------------------------------------------------------
 * main.cpp - WordClock 24h / 12h for ESP32-S3
 *
 * The firmware consists of two parts which formerly ran on two different chips:
 *
 *      app/    clock logic, display, animations, alarm, ...      (STM32F4xx)    -> task "wc"  (wc_main ()), core 1
 *      net/    WiFi, web interface, NTP, weather, LittleFS       (ESP8266)      -> task "net" (net_setup (), net_loop ()), core 0
 *
 * They communicate over the same text protocol as before, carried by in-memory stream buffers (net/link.cpp) instead of a UART.
 *---------------------------------------------------------------------------------------------------------------------------------------------------
 */
#include <Arduino.h>
#include "net/link.h"

extern "C" int  wc_main (void);                                             // app/main.c: never returns
extern void     net_setup (void);                                           // net/net.cpp
extern void     net_loop (void);

static void
wc_task (void * arg)
{
    (void) arg;
    wc_main ();
    vTaskDelete (NULL);
}

static void
net_task (void * arg)
{
    (void) arg;
    net_setup ();

    while (1)
    {
        net_loop ();
        vTaskDelay (1);
    }
}

void
setup (void)
{
    link_init ();
    xTaskCreatePinnedToCore (net_task, "net", 16384, NULL, 2, NULL, 0);
    xTaskCreatePinnedToCore (wc_task,  "wc",  24576, NULL, 3, NULL, 1);
}

void
loop (void)
{
    vTaskDelete (NULL);                                                     // Arduino loop task is not needed
}
