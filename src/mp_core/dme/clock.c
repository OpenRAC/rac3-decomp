#include "common.h"
#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 dme_get_milliseconds(u32 *time);
extern s32 dme_timer_start(DmeTime *timer);
extern s32 dme_timer_elapsed(DmeTime *timer, u32 *elapsed);
/* --- end of declarations from other files --- */

/* localdecomp:start dme_get_milliseconds */
extern s32 dme_read_milliseconds(u32 *);
/* dme_get_milliseconds: Write runtime milliseconds to out and return the timer status. */
s32 dme_get_milliseconds(u32 *out)
{
    return dme_read_milliseconds(out);
}
/* localdecomp:end dme_get_milliseconds */

extern s32 dme_clock_elapsed(DmeTime *);
extern s32 dme_to_milliseconds(DmeTime *, u32 *);

/* localdecomp:start dme_read_milliseconds */
/* dme_read_milliseconds: Convert time since initialization to milliseconds in out. Return zero
 * or a clock or conversion error. */
s32 dme_read_milliseconds(u32 *out) {
    DmeTime now;
    s32 status;

    if (!out) {
        return 2;
    }
    status = dme_clock_elapsed(&now);
    if (status) {
        return status;
    }
    return dme_to_milliseconds(&now, out);
}
/* localdecomp:end dme_read_milliseconds */

/* localdecomp:start dme_timer_start */
extern s32 dme_timer_reset(DmeTime *);
/* dme_timer_start: Capture the current time in timer for elapsed-time calls. Return the clock
 * status. */
s32 dme_timer_start(DmeTime *timer)
{
    return dme_timer_reset(timer);
}
/* localdecomp:end dme_timer_start */

/* localdecomp:start dme_timer_reset */
extern s32 dme_read_timestamp(DmeTime *);
/* dme_timer_reset: Replace timer with a fresh platform timestamp and return status. */
s32 dme_timer_reset(DmeTime *timer)
{
    return dme_read_timestamp(timer);
}
/* localdecomp:end dme_timer_reset */

/* localdecomp:start dme_timer_elapsed */
extern s32 dme_elapsed_milliseconds(DmeTime *, u32 *);
/* dme_timer_elapsed: Store milliseconds since start in out and return the timer status. */
s32 dme_timer_elapsed(DmeTime *start, u32 *out)
{
    return dme_elapsed_milliseconds(start, out);
}
/* localdecomp:end dme_timer_elapsed */

extern DmeTime dme_clock_origin;

extern DmeClockState dme_cycle_clock;
extern u8 dme_clock_started;
extern u8 dme_cycle_clock_ready;
extern s32 dme_timer_start(DmeTime *);
extern s32 dme_timer_reset(DmeTime *);
extern s32 dme_timer_elapsed(DmeTime *, u32 *);
extern s32 dme_start_clock(void);
extern s32 dme_time_difference(DmeTime *, DmeTime *, DmeTime *);
extern s32 dme_to_milliseconds(DmeTime *, u32 *);
extern s32 dme_clock_elapsed(DmeTime *);
extern s32 dme_time_since(DmeTime *, DmeTime *);
extern s32 dme_advance_cycle_clock(void);

LINKER_REMNANT("asm/mp_core/remnants", func_001532F8);

/* localdecomp:start dme_elapsed_milliseconds */
/* dme_elapsed_milliseconds: Measure time since start and convert to milliseconds in out. Return
 * zero or a timing error. */
s32 dme_elapsed_milliseconds(DmeTime *start, u32 *out) {
    DmeTime elapsed;
    s32 status;

    if (!start) {
        return 2;
    }
    if (!out) {
        return 2;
    }
    status = dme_time_since(start, &elapsed);
    if (status) {
        return status;
    }
    return dme_to_milliseconds(&elapsed, out);
}
/* localdecomp:end dme_elapsed_milliseconds */

LINKER_REMNANT("asm/mp_core/remnants", func_00153350);
/* localdecomp:start dme_busy_wait */
/* dme_busy_wait: Poll the timer until duration milliseconds pass. Return zero or the first
 * clock error. */
s32 dme_busy_wait(u32 duration) {
    DmeTime start;
    u32 elapsed = 0;
    s32 status;

    status = dme_timer_start(&start);
    if (status) {
        return status;
    }
    while (elapsed < duration) {
        status = dme_timer_elapsed(&start, &elapsed);
        if (status) {
            return status;
        }
    }
    return 0;
}
/* localdecomp:end dme_busy_wait */

/* localdecomp:start dme_start_clock */
/* dme_start_clock: Save the time origin once. Return 1 if already initialized or the timer
 * status. */
s32 dme_start_clock(void) {
    s32 status;

    if (dme_clock_started == 1) {
        return 1;
    }
    status = dme_timer_reset(&dme_clock_origin);
    if (status) {
        return status;
    }
    dme_clock_started = 1;
    return 0;
}
/* localdecomp:end dme_start_clock */

/* localdecomp:start dme_time_difference */
/* dme_time_difference: Set elapsed to end minus start, borrowing a second when needed and
 * clamping negative intervals to zero. Return zero or 2 for null. */
s32 dme_time_difference(DmeTime *start, DmeTime *end, DmeTime *elapsed) {
    if (!start) {
        return 2;
    }
    if (!end) {
        return 2;
    }
    if (!elapsed) {
        return 2;
    }
    if (start->seconds == end->seconds) {
        if (start->microseconds > end->microseconds) {
            elapsed->seconds = 0;
            elapsed->microseconds = 0;
            return 0;
        } else {
            elapsed->seconds = 0;
            elapsed->microseconds = end->microseconds - start->microseconds;
        }
    } else {
        if (start->seconds < end->seconds) {
            if (end->microseconds < start->microseconds) {
                elapsed->seconds = end->seconds - start->seconds - 1;
                elapsed->microseconds = 1000000 - (start->microseconds - end->microseconds);
            } else {
                elapsed->seconds = end->seconds - start->seconds;
                elapsed->microseconds = end->microseconds - start->microseconds;
            }
        } else {
            elapsed->seconds = 0;
            elapsed->microseconds = 0;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end dme_time_difference */
TEXT_PADDING(2);

/* localdecomp:start dme_to_milliseconds */
/* dme_to_milliseconds: Convert time to millis, dropping fractional milliseconds. Return 2 for
 * null, 3 above the seconds limit or zero. */
s32 dme_to_milliseconds(DmeTime *time, u32 *millis) {
    if (!time) {
        return 2;
    }
    if (!millis) {
        return 2;
    }
    if (time->seconds > 4294965) {
        return 3;
    }
    *millis = time->seconds * 1000 + time->microseconds / 1000;
    return 0;
}
/* localdecomp:end dme_to_milliseconds */
TEXT_PADDING(2);
/* localdecomp:start dme_clock_elapsed */
/* dme_clock_elapsed: Start the clock on first use and set out to the time since its origin.
 * Return zero or a timer error. */
s32 dme_clock_elapsed(DmeTime *out) {
    s32 status;

    if (!out) {
        return 2;
    }
    if (!dme_clock_started) {
        status = dme_start_clock();
        if (status) {
            return status;
        }
    }
    status = dme_time_since(&dme_clock_origin, out);
    if (status) {
        return status;
    }
    return 0;
}
/* localdecomp:end dme_clock_elapsed */

/* localdecomp:start dme_time_since */
/* dme_time_since: Read the clock and store elapsed time since start. Return zero or an argument
 * or timer error. */
s32 dme_time_since(DmeTime *start, DmeTime *elapsed) {
    DmeTime now;
    s32 status;

    if (!start) {
        return 2;
    }
    if (!elapsed) {
        return 2;
    }
    status = dme_timer_reset(&now);
    if (status) {
        return status;
    }
    return dme_time_difference(start, &now, elapsed);
}
/* localdecomp:end dme_time_since */

LINKER_REMNANT("asm/mp_core/remnants", func_00153618);

/* localdecomp:start dme_read_timestamp */
/* dme_read_timestamp: Advance the cycle clock and copy seconds and microseconds to out. Return
 * zero, 1 on failure or 2 for null. */
s32 dme_read_timestamp(DmeTime *out) {
    if (!out) {
        return 2;
    }
    if (dme_advance_cycle_clock()) {
        return 1;
    }
    out->seconds = dme_cycle_clock.seconds;
    out->microseconds = dme_cycle_clock.microseconds;
    return 0;
}
/* localdecomp:end dme_read_timestamp */

LINKER_REMNANT("asm/mp_core/remnants", func_00153690);

#include "cpu.h"

/* localdecomp:start dme_cpu_count */
/* dme_cpu_count: Read the CPU cycle counter and synchronize the pipeline before returning the
 * sample. */
u32 dme_cpu_count(void) {
    u32 count = CpuGetCount();
    CpuSyncP();
    return count;
}
/* localdecomp:end dme_cpu_count */

extern DmeClockState dme_cycle_clock;
extern u8 dme_cycle_clock_ready;
extern u32 dme_cpu_count(void);

/* localdecomp:start dme_init_cycle_clock */
/* dme_init_cycle_clock: Clear elapsed time and seed the previous CPU count once. Return zero. */
s32 dme_init_cycle_clock(void) {
    if (!dme_cycle_clock_ready) {
        dme_cycle_clock.seconds = 0;
        dme_cycle_clock.cycles = 0;
        dme_cycle_clock.microseconds = 0;
        dme_cycle_clock.previous = dme_cpu_count();
        dme_cycle_clock_ready = 1;
    }
    return 0;
}
/* localdecomp:end dme_init_cycle_clock */
