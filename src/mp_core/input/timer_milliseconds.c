#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern long input_timer_milliseconds(void);
/* --- end of declarations from other files --- */

extern u64 input_timer_wraps;
extern long func_00130760(long, long);

/* localdecomp:start input_timer_milliseconds */
/* input_timer_milliseconds: Return the default key repeat clock. Combine the timer overflow count
 * with the low 16 bits and divide by 576 ticks per millisecond. */
long input_timer_milliseconds(void) {
    return func_00130760((input_timer_wraps << 16) | (*(volatile u32 *)0x10000000 & 0xFFFF), 576);
}
/* localdecomp:end input_timer_milliseconds */
