#ifndef SK6812_H
#define SK6812_H

#include <stdint.h>
#include "display-config.h"

typedef struct
{
  uint8_t red;
  uint8_t green;
  uint8_t blue;
#if DSP_USE_SK6812_RGBW == 1
  uint8_t white;
#endif
} SK6812_RGBW;

#ifdef __cplusplus
extern "C" {
#endif
extern void sk6812_init (void);
extern void sk6812_refresh (uint_fast16_t);
extern void sk6812_set_led (uint_fast16_t, SK6812_RGBW *);
extern void sk6812_set_all_leds (SK6812_RGBW *, uint_fast16_t, uint_fast8_t);
#ifdef __cplusplus
}
#endif

#endif
