#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0012D8F8 */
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
typedef struct Blk_1254B8 {
    struct Blk_1254B8 *next;
    struct Blk_1254B8 *prev;
    u8 pad8[8];
    unsigned long f10;
    unsigned long f18;
    unsigned long f20;
} Blk_1254B8;

void *func_0012D8F8(Blk_1254B8 *h)
{
    Blk_1254B8 *cur;
    Blk_1254B8 *prev;
    unsigned long want;
    void *ret;

    prev = 0;
    want = h->f20 + h->f10 - h->f18;
    {
        u8 *q = (u8 *)&D_0019F398;
        cur = *(Blk_1254B8 **)(q + 0x18);
    }
    for (;;) {
        if (cur == 0) {
            break;
        }
        if (want < cur->f20 + cur->f10 - cur->f18) {
            break;
        }
        prev = cur;
        cur = prev->next;
    }
    h->prev = prev;
    h->next = cur;
    if (cur != 0) {
        cur->prev = h;
    }
    ret = &D_0019F398;
    if (prev != 0) {
        prev->next = h;
    } else {
        {
            u8 *q = (u8 *)&D_0019F398;
            *(Blk_1254B8 **)(q + 0x18) = h;
        }
    }
    return ret;
}
/* localdecomp:end func_0012D8F8 */
