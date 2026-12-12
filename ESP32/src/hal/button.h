#ifndef BUTTON_H
#define BUTTON_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
extern void         button_init (void);
extern uint_fast8_t button_pressed (void);
#ifdef __cplusplus
}
#endif

#endif
