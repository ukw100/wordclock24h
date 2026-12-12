/*---------------------------------------------------------------------------------------------------------------------------------------------------
 * uart.h - UART function prototypes selected by UART_PREFIX (same scheme as the STM32 version)
 *
 * NO include guard (like the original): included once per UART_PREFIX.
 * Implemented in uart.cpp for UART_PREFIX = log, dfplayer (hardware UARTs) and in link.cpp for UART_PREFIX = esp8266 (in-memory loopback).
 *---------------------------------------------------------------------------------------------------------------------------------------------------
 */

#include <stdint.h>

#ifndef UART_CONCAT
#define _UART_CONCAT(a,b)                a##b
#define UART_CONCAT(a,b)                 _UART_CONCAT(a,b)
#endif

#ifdef __cplusplus
extern "C" {
#endif

#ifdef UART_PREFIX
extern void             UART_CONCAT(UART_PREFIX, _uart_init)            (uint32_t);
extern void             UART_CONCAT(UART_PREFIX, _uart_putc)            (uint_fast8_t);
extern void             UART_CONCAT(UART_PREFIX, _uart_puts)            (const char *);
extern uint_fast8_t     UART_CONCAT(UART_PREFIX, _uart_char_available)  (void);
extern uint_fast8_t     UART_CONCAT(UART_PREFIX, _uart_getc)            (void);
extern uint_fast8_t     UART_CONCAT(UART_PREFIX, _uart_poll)            (uint_fast8_t *);
extern uint_fast16_t    UART_CONCAT(UART_PREFIX, _uart_rsize)           (void);
extern void             UART_CONCAT(UART_PREFIX, _uart_flush)           (void);
extern uint_fast16_t    UART_CONCAT(UART_PREFIX, _uart_read)            (char *, uint_fast16_t);
extern uint_fast16_t    UART_CONCAT(UART_PREFIX, _uart_write)           (char *, uint_fast16_t);
#endif

#ifdef __cplusplus
}
#endif
