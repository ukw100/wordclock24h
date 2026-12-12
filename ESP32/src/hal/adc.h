#ifndef ADC_H
#define ADC_H

#include <stdint.h>

typedef struct
{
    uint_fast8_t        is_up;
} ADC_GLOBALS;

#ifdef __cplusplus
extern "C" {
#endif
extern ADC_GLOBALS      gadc;
extern void             adc_init (void);
extern void             adc_start_single_conversion (void);
extern uint_fast8_t     adc_poll_conversion_value (uint16_t *);
#ifdef __cplusplus
}
#endif

#endif
