#include <Arduino.h>
#include "delay.h"

extern "C" void delay_usec (uint32_t us)    { delayMicroseconds (us); }
extern "C" void delay_msec (uint32_t ms)    { delay (ms); }
extern "C" void delay_sec  (uint32_t s)     { delay (s * 1000); }
extern "C" uint32_t millis_now (void)       { return millis (); }
extern "C" void delay_init (uint_fast8_t r) { (void) r; }
