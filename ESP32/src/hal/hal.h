/*---------------------------------------------------------------------------------------------------------------------------------------------------
 * hal.h - common definitions for the ESP32-S3 port, force-included in every translation unit (see platformio.ini: -include)
 *
 * Replaces the STM32 CMSIS/SPL headers (stm32f4xx.h, ...) that the original wclock24h sources used to include.
 *---------------------------------------------------------------------------------------------------------------------------------------------------
 */
#ifndef HAL_H
#define HAL_H

#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifndef TRUE
#  define TRUE      1
#endif
#ifndef FALSE
#  define FALSE     0
#endif

#define PROGMEM_UNUSED                                                  // original code has no PROGMEM on ARM

/*---------------------------------------------------------------------------------------------------------------------------------------------------
 * the soft clock (see main.c) is driven by a 1 kHz periodic timer (WC_TICK_HZ). IRMP has its own 15 kHz timer (hal/ir-timer.cpp,
 * F_INTERRUPTS in irmpconfig.h).
 *---------------------------------------------------------------------------------------------------------------------------------------------------
 */
#ifndef WC_TICK_HZ
#  define WC_TICK_HZ        1000
#endif

#ifdef __cplusplus
#  define HAL_EXTERN_C_BEGIN    extern "C" {
#  define HAL_EXTERN_C_END      }
#else
#  define HAL_EXTERN_C_BEGIN
#  define HAL_EXTERN_C_END
#endif

#endif // HAL_H
