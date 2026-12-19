#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00153638(DmeTime *);
extern s32 func_00153300(DmeTime *, u32 *);
/* --- end of declarations from other files --- */

extern DmeTime D_001D2210;

extern DmeClockState D_001D2218;
extern u8 D_001A27DC;
extern u8 D_001A27DD;
extern s32 func_001532B0(DmeTime *);
extern s32 func_001532C8(DmeTime *);
extern s32 func_001532E0(DmeTime *, u32 *);
extern s32 func_001533B8(void);
extern s32 func_00153408(DmeTime *, DmeTime *, DmeTime *);
extern s32 func_001534E8(DmeTime *, u32 *);
extern s32 func_00153560(DmeTime *);
extern s32 func_001535B8(DmeTime *, DmeTime *);
extern s32 func_00153728(void);

LINKER_REMNANT("asm/mp_core/remnants", func_001532F8);

/* localdecomp:start func_00153300 */
s32 func_00153300(DmeTime *start, u32 *out) {
    DmeTime elapsed;
    s32 status;

    if (!start) {
        return 2;
    }
    if (!out) {
        return 2;
    }
    status = func_001535B8(start, &elapsed);
    if (status) {
        return status;
    }
    return func_001534E8(&elapsed, out);
}
/* localdecomp:end func_00153300 */

LINKER_REMNANT("asm/mp_core/remnants", func_00153350);
/* localdecomp:start func_00153358 */
s32 func_00153358(u32 duration) {
    DmeTime start;
    u32 elapsed = 0;
    s32 status;

    status = func_001532B0(&start);
    if (status) {
        return status;
    }
    while (elapsed < duration) {
        status = func_001532E0(&start, &elapsed);
        if (status) {
            return status;
        }
    }
    return 0;
}
/* localdecomp:end func_00153358 */

/* localdecomp:start func_001533B8 */
s32 func_001533B8(void) {
    s32 status;

    if (D_001A27DC == 1) {
        return 1;
    }
    status = func_001532C8(&D_001D2210);
    if (status) {
        return status;
    }
    D_001A27DC = 1;
    return 0;
}
/* localdecomp:end func_001533B8 */

/* localdecomp:start func_00153408 */
s32 func_00153408(DmeTime *start, DmeTime *end, DmeTime *elapsed) {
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
/* localdecomp:end func_00153408 */
TEXT_PADDING(2);

/* localdecomp:start func_001534E8 */
s32 func_001534E8(DmeTime *time, u32 *millis) {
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
/* localdecomp:end func_001534E8 */
TEXT_PADDING(2);
/* localdecomp:start func_00153560 */
s32 func_00153560(DmeTime *out) {
    s32 status;

    if (!out) {
        return 2;
    }
    if (!D_001A27DC) {
        status = func_001533B8();
        if (status) {
            return status;
        }
    }
    status = func_001535B8(&D_001D2210, out);
    if (status) {
        return status;
    }
    return 0;
}
/* localdecomp:end func_00153560 */

/* localdecomp:start func_001535B8 */
s32 func_001535B8(DmeTime *start, DmeTime *elapsed) {
    DmeTime now;
    s32 status;

    if (!start) {
        return 2;
    }
    if (!elapsed) {
        return 2;
    }
    status = func_001532C8(&now);
    if (status) {
        return status;
    }
    return func_00153408(start, &now, elapsed);
}
/* localdecomp:end func_001535B8 */

LINKER_REMNANT("asm/mp_core/remnants", func_00153618);

/* localdecomp:start func_00153638 */
s32 func_00153638(DmeTime *out) {
    if (!out) {
        return 2;
    }
    if (func_00153728()) {
        return 1;
    }
    out->seconds = D_001D2218.seconds;
    out->microseconds = D_001D2218.microseconds;
    return 0;
}
/* localdecomp:end func_00153638 */

LINKER_REMNANT("asm/mp_core/remnants", func_00153690);
