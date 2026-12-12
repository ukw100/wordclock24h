#ifndef EEPROM_H
#define EEPROM_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
extern uint_fast8_t             eeprom_is_up;
extern volatile uint_fast8_t    eeprom_ms_tick;                                     // unused on ESP32, kept for compatibility

extern uint_fast8_t             eeprom_init (uint32_t);
extern uint_fast8_t             eeprom_get_address (void);
extern uint_fast8_t             eeprom_read (uint_fast16_t, uint8_t *, uint_fast16_t);
extern uint_fast8_t             eeprom_write (uint_fast16_t, uint8_t *, uint_fast16_t);
extern void                     eeprom_flush (uint_fast8_t);                        // write cached data to flash if dirty (force=1: now)
#ifdef __cplusplus
}
#endif

#endif
