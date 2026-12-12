#ifndef WS2812_H
#define WS2812_H

#include <stdint.h>

typedef struct
{
  uint8_t red;
  uint8_t green;
  uint8_t blue;
} WS2812_RGB;

#ifdef __cplusplus
extern "C" {
#endif
extern void ws2812_init (void);
extern void ws2812_refresh (uint_fast16_t);
extern void ws2812_set_led (uint_fast16_t, WS2812_RGB *);
extern void ws2812_set_all_leds (WS2812_RGB *, uint_fast16_t, uint_fast8_t);
#ifdef __cplusplus
}
#endif

#endif
