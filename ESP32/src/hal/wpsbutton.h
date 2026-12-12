#ifndef WPSBUTTON_H
#define WPSBUTTON_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
extern void         wpsbutton_init (void);
extern uint_fast8_t wpsbutton_pressed (void);
#ifdef __cplusplus
}
#endif

#endif
