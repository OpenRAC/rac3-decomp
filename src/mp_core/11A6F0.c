#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0011A6F0 */
extern void func_00192F58(s32);
extern void *D_0019D880[];
typedef struct At_116FD0 {
    struct At_116FD0 *next;
    s32 ind;
    void (*fns[32])(void);
} At_116FD0;

typedef struct Reent_118670 {
    u8 pad0[0x3C];
    void (*cleanup)(struct Reent_118670 *);
    u8 pad40[0x148 - 0x40];
    At_116FD0 *atexit;
} Reent_118670;

/* exit */
void func_0011A6F0(s32 code)
{
    At_116FD0 *p;
    s32 n;

    for (p = ((Reent_118670 *)D_0019D880[0])->atexit; p; p = p->next)
        for (n = p->ind; --n >= 0;)
            (*p->fns[n])();
    if (((Reent_118670 *)D_0019D880[0])->cleanup)
        (*((Reent_118670 *)D_0019D880[0])->cleanup)((Reent_118670 *)D_0019D880[0]);
    func_00192F58(code);
}
/* localdecomp:end func_0011A6F0 */
TEXT_FILL(1);
