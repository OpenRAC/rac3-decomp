#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00125F40();
extern void input_start_timer(void);
/* --- end of declarations from other files --- */

extern s32 input_timer_handler_id;
extern s32 input_timer_overflow(void);
extern s32 func_00125F40(s32 cause, s32 (*handler)(void), s32 next);
extern s32 func_00126D68(s32 cause);

/* localdecomp:start input_start_timer */
/* input_start_timer: Install the interrupt handler for timer 0 and start counting for the default
 * keyboard repeat clock. */
void input_start_timer(void) {
    input_timer_handler_id = func_00125F40(9, input_timer_overflow, 0);
    *(volatile u32 *)0x10000000 = 0;
    *(volatile u32 *)0x10000010 = 0x282;
    func_00126D68(9);
}
/* localdecomp:end input_start_timer */

#include "cpu.h"
extern u64 input_timer_wraps;

/* localdecomp:start input_timer_overflow */
/* input_timer_overflow: Count a timer wrap and acknowledge it by writing the mode register back.
 * Reenable interrupts and return 0. */
s32 input_timer_overflow(void) {
    volatile u32 *timerMode = (volatile u32 *)0x10000010;

    input_timer_wraps++;
    *timerMode = *timerMode;
    CpuSync();
    CpuEnableInt();
    return 0;
}
/* localdecomp:end input_timer_overflow */
TEXT_FILL(1);
