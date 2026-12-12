/*---------------------------------------------------------------------------------------------------------------------------------------------------
 * ir-timer.cpp - 15 kHz hardware timer interrupt for IRMP (infrared remote control decoder)
 *
 * IRMP needs irmp_ISR () to be called F_INTERRUPTS times per second (15000, see irmpconfig.h).
 *
 * The callback is deliberately NOT placed in IRAM: irmp_ISR () uses constant tables in flash. While the flash is written (NVS, LittleFS, OTA)
 * non-IRAM interrupts are postponed by the system, so an IR frame that is received exactly during such a write may be lost - the next
 * repetition frame of the remote control is decoded again. Nothing can crash because of this.
 *---------------------------------------------------------------------------------------------------------------------------------------------------
 */
#include <Arduino.h>
#include "driver/timer.h"
#include "ir-timer.h"

extern "C" uint_fast8_t irmp_ISR (void);

#define IR_TIMER_GROUP          TIMER_GROUP_1
#define IR_TIMER_IDX            TIMER_0
#define IR_TIMER_DIVIDER        2                                   // APB clock 80 MHz / 2 = 40 MHz
#define IR_TIMER_CLOCK          40000000UL
#define IR_F_INTERRUPTS         15000UL                             // must be the same as F_INTERRUPTS in irmpconfig.h

static bool
ir_timer_isr (void * arg)
{
    (void) arg;
    (void) irmp_ISR ();
    return false;                                                   // no high priority task woken
}

extern "C" void
ir_timer_init (void)
{
    timer_config_t  cfg;

    memset (&cfg, 0, sizeof (cfg));
    cfg.divider     = IR_TIMER_DIVIDER;
    cfg.counter_dir = TIMER_COUNT_UP;
    cfg.counter_en  = TIMER_PAUSE;
    cfg.alarm_en    = TIMER_ALARM_EN;
    cfg.intr_type   = TIMER_INTR_LEVEL;
    cfg.auto_reload = TIMER_AUTORELOAD_EN;

    timer_init (IR_TIMER_GROUP, IR_TIMER_IDX, &cfg);
    timer_set_counter_value (IR_TIMER_GROUP, IR_TIMER_IDX, 0);
    timer_set_alarm_value (IR_TIMER_GROUP, IR_TIMER_IDX, (IR_TIMER_CLOCK + IR_F_INTERRUPTS / 2) / IR_F_INTERRUPTS);    // 2667 -> 14998 Hz
    timer_enable_intr (IR_TIMER_GROUP, IR_TIMER_IDX);
    timer_isr_callback_add (IR_TIMER_GROUP, IR_TIMER_IDX, ir_timer_isr, NULL, 0);
    timer_start (IR_TIMER_GROUP, IR_TIMER_IDX);
}
