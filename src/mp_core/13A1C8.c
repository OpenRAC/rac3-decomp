#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0013A1C8 */
extern int func_00128BF0();
extern char D_001B5EB0[];

int func_0013A1C8(u64 *p1, u64 *p2)
{
    u32 i;

    i = 0;
    while (*(volatile u32 *)0x1000A000 & 0x100) {
        if (i++ > 0x1000000) {
            goto timeout;
        }
    }
    *(volatile u32 *)0x1000A020 = 6;
    if (((u32)p1 & 0x70000000) == 0x70000000) {
        *(volatile u32 *)0x1000A010 = ((u32)p1 & 0x0FFFFFFF) | 0x80000000;
    } else {
        *(volatile u32 *)0x1000A010 = (u32)p1 & 0x0FFFFFFF;
    }
    *(volatile u32 *)0x1000A000 = 0x101;
    while (*(volatile u32 *)0x1000A000 & 0x100) {
        if (i++ > 0x1000000) {
            goto timeout;
        }
    }
    *(volatile u32 *)0x1000A020 = p1[10] & 0x7FFF;
    if (((u32)p2 & 0x70000000) != 0x70000000) {
        goto other;
    }
    *(volatile u32 *)0x1000A010 = ((u32)p2 & 0x0FFFFFFF) | 0x80000000;
    goto kick;
timeout:
    func_00128BF0(D_001B5EB0);
    return -1;
other:
    *(volatile u32 *)0x1000A010 = (u32)p2 & 0x0FFFFFFF;
kick:
    *(volatile u32 *)0x1000A000 = 0x101;
    return 0;
}
/* localdecomp:end func_0013A1C8 */
TEXT_FILL(1);
