#include "common.h"
#include "cpu.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0012E010 */
typedef struct Alarm_125130 {
    struct Alarm_125130 *next;
    u8 pad4[0x40 - 4];
} Alarm_125130;
typedef struct {
    u64 f0;
    int id;
    int fC;
    int f10;
    Alarm_125130 *free;
} Timer_125130;
extern Timer_125130 D_0019F398;
extern u64 func_0012DC60(void);
extern void func_0012D768(u64);
typedef struct {
    u8 pad0[0x1C];
    volatile s32 active;
} Tm_125940;
typedef struct {
    u8 pad0[8];
    u32 id;
    u32 flags;
    u64 start;
    u64 elapsed;
    u64 time;
    s32 handler;
    void *gp;
    s32 arg;
} Alarm_125A70;
extern void func_0012D980(void *);
extern void *func_0012D8F8();

s32 func_0012E010(s32 id, u64 time, s32 handler, s32 arg) {
    Alarm_125A70 *t;
    Tm_125940 *st;

    t = (Alarm_125A70 *)(((u32)id >> 10) << 6);
    if (id < 0 || (id & 0x3FF) != t->id) {
        return 0x80008002;
    }
    st = (Tm_125940 *)&D_0019F398;
    if (st->active == id) {
        return 0x80000010;
    }
    if (t->flags & 2) {
        func_0012D980(t);
    }
    t->handler = handler;
    if (handler == 0) {
        t->flags &= ~2;
    } else {
        t->time = time;
        t->flags |= 2;
        CpuStoreGp(&t->gp);
        t->arg = arg;
        if (t->flags & 1) {
            func_0012D8F8(t);
        }
    }
    func_0012D768(func_0012DC60());
    return 0;
}
/* localdecomp:end func_0012E010 */
