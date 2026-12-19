#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00139E08 */
#include "cpu.h"
extern void *func_00139578(void);

/* libgraph: 2.9-ee-991111, @ee29 -O2 -G0 */
extern long func_00126780();
extern void func_001266F0();

s32 func_00139E08(void)
{
    u8 *p;
    p = func_00139578();
    if (*(s32 *)(p + 8) == 0)
    {
        func_001266F0();
        if (*(s16 *)p != 1)
        {
            return 1;
        }
        return (s32)((*(volatile unsigned long *)0x12001000 >> 13) & 1);
    }
    else
    {
        long v = func_00126780();
        long b = (v >> 13) & 1;
        if (*(s16 *)p != 1)
        {
            return 1;
        }
        return (s32)b;
    }
}
/* localdecomp:end func_00139E08 */
TEXT_FILL(1);
