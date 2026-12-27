#include "structs/mp_dme.h"
#include "structs/globals_gameplay.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 dme_advance_cycle_clock(void);
/* --- end of declarations from other files --- */

extern struct DmeCycleClock dme_cycle_clock;
extern u8 dme_cycle_clock_ready;
extern u32 dme_cpu_count(void);
extern s32 dme_init_cycle_clock(void);

/* localdecomp:start dme_advance_cycle_clock */
/*
 * Accumulate the counter delta at 294912000 cycles per second. Convert remaining cycles to
 * microseconds and return zero or 1 on initialization failure.
 */
s32 dme_advance_cycle_clock(void) {
    u32 now;
    u32 delta;

    if (!dme_cycle_clock_ready) {
        if (dme_init_cycle_clock()) {
            return 1;
        }
    }
    now = dme_cpu_count();
    delta = now - dme_cycle_clock.previous;
    dme_cycle_clock.previous = now;
    if (delta) {
        dme_cycle_clock.cycles += delta;
        while (dme_cycle_clock.cycles > 294912000) {
            dme_cycle_clock.seconds++;
            dme_cycle_clock.cycles -= 294912000;
        }
        dme_cycle_clock.microseconds = dme_cycle_clock.cycles * (1000000.0f / 294912000.0f);
    }
    return 0;
}
/* localdecomp:end dme_advance_cycle_clock */
