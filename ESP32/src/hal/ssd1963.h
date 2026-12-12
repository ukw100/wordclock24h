/* TFT/SSD1963 is not supported on ESP32, only the flags variable is needed by vars.c */
#ifndef SSD1963_H
#define SSD1963_H
#include <stdint.h>
static const struct { uint8_t flags; } ssd1963 = { 0 };
#endif
