#ifndef POWER_H
#define POWER_H

#include <stdint.h>

typedef struct
{
    uint_fast8_t        is_on;
} POWER_GLOBALS;

#ifdef __cplusplus
extern "C" {
#endif
extern POWER_GLOBALS    power;
extern void             power_init (void);
extern void             power_on (void);
extern void             power_off (void);
#ifdef __cplusplus
}
#endif

#endif
