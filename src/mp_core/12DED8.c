#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct Alarm_12DEE0 {
    struct Alarm_12DEE0 *next;
    u8 pad4[4];
    volatile u32 id;
    u32 flags;
    u64 start;
} Alarm_12DEE0;
typedef struct {
    u64 f0;
    s32 id;
    s32 fC;
    s32 count;
    Alarm_12DEE0 *free;
    u8 pad18[4];
    volatile s32 active;
} Timer_12DEE0;
extern Timer_12DEE0 D_0019F398;
extern u64 func_0012DC60(void);
extern void *func_0012D8F8();
extern void func_0012D768(u64);

LINKER_REMNANT("asm/mp_core/remnants", func_0012DED8);
/* localdecomp:start func_0012DEE0 */
s32 func_0012DEE0(s32 id) {
    Alarm_12DEE0 *t;
    Timer_12DEE0 *st;
    u64 now;

    t = (Alarm_12DEE0 *)(((u32)id >> 10) << 6);
    if (id < 0 || (id & 0x3FF) != t->id) {
        return 0x80008002;
    }
    st = &D_0019F398;
    if (st->active == id) {
        return 0x80000010;
    }
    if (t->flags & 1) {
        return 1;
    }
    now = func_0012DC60();
    t->start = now;
    t->flags |= 1;
    if (t->flags & 2) {
        func_0012D8F8(t);
        func_0012D768(now);
    }
    return 0;
}
/* localdecomp:end func_0012DEE0 */
