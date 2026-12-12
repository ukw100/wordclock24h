/*---------------------------------------------------------------------------------------------------------------------------------------------------
 * ir-timer.h - 15 kHz timer interrupt for IRMP
 *---------------------------------------------------------------------------------------------------------------------------------------------------
 */
#ifndef IR_TIMER_H
#define IR_TIMER_H

#ifdef __cplusplus
extern "C" {
#endif

extern void     ir_timer_init (void);                   // start the 15 kHz timer, which calls irmp_ISR ()

#ifdef __cplusplus
}
#endif

#endif
