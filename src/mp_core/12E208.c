#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0012E208(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0012E208 */
typedef struct Alarm_125C68 {
    struct Alarm_125C68 *next;
    s32 id;
    void *handler;
    void *arg;
} Alarm_125C68;

s32 func_0012E208(void) {
    extern Alarm_125C68 D_001CA1C0[];
    extern Alarm_125C68 *D_001CA5C0;
    s32 i;
    D_001CA5C0 = D_001CA1C0;
    for (i = 63; i >= 0; i--) {
        D_001CA1C0[i].next = &D_001CA1C0[i + 1];
    }
    D_001CA1C0[63].next = 0;
    return 0;
}
/* localdecomp:end func_0012E208 */

/* localdecomp:start func_0012E258 */
typedef struct Alarm_00125CB8 {
    struct Alarm_00125CB8 *next;
    volatile int id;
    s32 (*handler)(s32, s32, s32, void *);
    void *arg;
} Alarm_00125CB8;
extern Alarm_00125CB8 *D_001CA5C0;

s32 func_0012E258(s32 a, s32 b, s32 c, Alarm_00125CB8 *p)
{
    s32 r;

    r = p->handler(((s32)p << 4) | (a & 0xFE) | 1, b, c, p->arg);
    if (r == 0) {
        p->next = D_001CA5C0;
        D_001CA5C0 = p;
        p->id = 0;
        return -1;
    }
    return r;
}
/* localdecomp:end func_0012E258 */
