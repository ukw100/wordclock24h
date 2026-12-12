/*---------------------------------------------------------------------------------------------------------------------------------------------------
 * unsupported.h - stubs for hardware that is not supported by the ESP32-S3 port: DCF77 (radio clock).
 *
 * main.c still contains the calls; they compile to no-ops. The EEPROM layout is unchanged, so a configuration stays compatible with the
 * STM32 firmware.
 *---------------------------------------------------------------------------------------------------------------------------------------------------
 */
#ifndef UNSUPPORTED_H
#define UNSUPPORTED_H

#include <stdint.h>
#include <time.h>

/*---------------------------------------------------------------------------------------------------------------------------------------------------
 * DCF77
 *---------------------------------------------------------------------------------------------------------------------------------------------------
 */
static inline void          dcf77_init (void)                   { }
static inline void          dcf77_tick (void)                   { }
static inline uint_fast8_t  dcf77_time (struct tm * tm)         { (void) tm; return 0; }

#endif
