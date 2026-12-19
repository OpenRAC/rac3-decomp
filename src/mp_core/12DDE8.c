#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct Alarm_12DDE8 {
    struct Alarm_12DDE8 *next;
    u8 pad4[4];
    volatile u32 id;
    u32 flags;
} Alarm_12DDE8;
typedef struct {
    u64 f0;
    s32 id;
    s32 fC;
    s32 count;
    Alarm_12DDE8 *free;
    u8 pad18[4];
    volatile s32 active;
} Timer_12DDE8;
extern Timer_12DDE8 D_0019F398;
extern void func_0012D980(void *);

/* localdecomp:start func_0012DDE8 */
s32 func_0012DDE8(s32 id) {
    Alarm_12DDE8 *t;
    Timer_12DDE8 *st;

    t = (Alarm_12DDE8 *)(((u32)id >> 10) << 6);
    if (id < 0 || (id & 0x3FF) != t->id) {
        return 0x80008002;
    }
    st = &D_0019F398;
    if (st->active == id) {
        return 0x80000010;
    }
    if (t->flags & 2) {
        func_0012D980(t);
    }
    t->id = 0;
    t->flags = 0;
    t->next = st->free;
    st->free = t;
    st->count--;
    return 0;
}
/* localdecomp:end func_0012DDE8 */
