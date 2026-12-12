#ifndef ONEWIRE_H
#define ONEWIRE_H

#include <stdint.h>
#include <string.h>

#define  ONEWIRE_READ_ROM_CMD       0x33                                 // read ROM code
#define  ONEWIRE_MATCH_ROM_CMD      0x55                                 // select a slave

#ifdef __cplusplus
extern "C" {
#endif
extern uint_fast8_t                 onewire_reset (void);
extern uint_fast8_t                 onewire_read_bit (void);
extern uint8_t                      onewire_read_byte (void);
extern void                         onewire_read (uint8_t *, uint8_t);
extern void                         onewire_write_byte (uint8_t);
extern void                         onewire_write (uint8_t *, uint8_t);
extern uint_fast8_t                 onewire_get_rom_code (uint8_t *);
extern uint_fast8_t                 onewirte_read_rom_code (void);
extern void                         onewire_init (void);
#ifdef __cplusplus
}
#endif

#endif
