#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void func_0011E718(const char *, ...);
extern s32 func_001941C0(s32, s32, void *, s32, long);
extern char D_002410A8[];

/* localdecomp:start func_00194768 */
void func_00194768(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f,
                   s32 g, s32 h, s32 i, s32 j, s32 k, long l)
{
    s32 packet[8];

    if (a == 0) {
        func_0011E718(D_002410A8);
    }
    packet[0] = a;
    packet[1] = b;
    packet[2] = (e << 16) | (c & 0xFFFF);
    packet[3] = (f << 16) | (d & 0xFFFF);
    packet[4] = g;
    packet[5] = h;
    packet[6] = i;
    packet[7] = j;
    func_001941C0(0x2C, 0x20, packet, k, l);
}
/* localdecomp:end func_00194768 */
