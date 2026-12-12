/*---------------------------------------------------------------------------------------------------------------------------------------------------
 * eep.h - non volatile configuration storage. On ESP32 the former I2C EEPROM is emulated in RAM and persisted in NVS flash (see eeprom.cpp).
 *---------------------------------------------------------------------------------------------------------------------------------------------------
 */
#ifndef EEP_H
#define EEP_H

#include "eeprom.h"

#define eep_init(x)             eeprom_init (x)
#define eep_get_address()       eeprom_get_address ()
#define eep_read(a,b,l)         eeprom_read (a, b, l)
#define eep_write(a,b,l)        eeprom_write (a, b, l)
#define eep_is_up               eeprom_is_up
#define eep_flush(x)            eeprom_flush (x)

#endif
