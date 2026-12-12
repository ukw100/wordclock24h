#ifndef DELAY_H
#define DELAY_H

#include <stdint.h>

#define DELAY_RESOLUTION_1_US             1
#define DELAY_RESOLUTION_5_US             5
#define DELAY_RESOLUTION_10_US           10
#define DELAY_RESOLUTION_100_US         100
#define DELAY_DEFAULT_RESOLUTION        DELAY_RESOLUTION_100_US

#ifdef __cplusplus
extern "C" {
#endif
extern void delay_usec (uint32_t);                                  // delay of n usec
extern void delay_msec (uint32_t);                                  // delay of n msec, other tasks run meanwhile
extern void delay_sec  (uint32_t);                                  // delay of n sec
extern uint32_t millis_now (void);                                  // msec since start (for diagnostics/timeouts)
extern void delay_init (uint_fast8_t);                            // nothing to do on ESP32, kept for compatibility
#ifdef __cplusplus
}
#endif

#endif
