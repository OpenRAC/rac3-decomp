#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start timer_ticks_from_time */
/* timer_ticks_from_time: Return seconds plus microseconds in EE bus clock ticks at 147456000
 * ticks per second. */
u64 timer_ticks_from_time(u32 seconds, u32 microseconds) {
    return (u64)seconds * 147456000 + (u64)microseconds * 147456000 / 1000000;
}
/* localdecomp:end timer_ticks_from_time */
LINKER_REMNANT("asm/mp_core/remnants", func_0012E1F8);
