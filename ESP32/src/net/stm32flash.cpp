#include <Arduino.h>
#include <WiFi.h>
#include "stm32flash.h"

void stm32_flash_from_server (const char * host, const char * path, const char * file)  { (void) host; (void) path; (void) file; }
void stm32_flash_from_local (void)                                                     { }
extern "C" void eeprom_flush (uint_fast8_t);                                                                    // hal/eeprom.cpp

void
stm32_reset (void)
{
    eeprom_flush (1);                                                       // save pending settings first
    WiFi.disconnect (true);                                                 // leave the access point cleanly, otherwise it rejects the first login attempts after the restart
    delay (300);
    ESP.restart ();
}
void stm32_flash_init (void)                                                           { }
