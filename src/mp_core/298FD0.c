#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void func_00298FD0(void);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00298FD0 */
/* DMA busy flags (frontbin's D_001D8014): the DMA interrupt handler clears their bits, and
   func_002990F0 spins on them, so the word is volatile. Port of frontbin's func_003A91D0. */
__asm__(".extern D_00243B18, 4");
extern volatile s32 D_00243B18;
extern s32 D_002446B8;
extern s32 D_002446B0;
extern s32 D_002446B4;
extern s32 D_002446A0[];
extern u32 *D_002446A8;
extern s32 *func_0013AB50();
extern void func_0013AE38();
extern void func_001264E0(s32);
extern void func_0027B408(void);
extern void func_00298F50(void);
extern void func_002990F0(s32 a);

void func_00298FD0(void)
{
    s32 t;
    s32 flags;
    s32 lim;
    s32 c;
    s32 *r;

    t = (s32)D_002446A8 - D_002446A0[D_002446B4];
    flags = D_00243B18 | 0x1F;
    lim = D_002446B8;
    if (t >= lim)
        lim = t;
    D_00243B18 = flags;
    c = D_002446B0 < t;
    D_002446B8 = lim;
    if (c == 0 || D_002446B4 == 0) {
        D_002446A8[0] = 0x70000000;
        D_002446A8[1] = 0;
        D_002446A8[2] = 0;
        D_002446A8[3] = 0;
        r = func_0013AB50(1);
        *r |= 0xC0;
        func_001264E0(0);
        func_0013AE38(r, D_002446A0[D_002446B4]);
        if (c != 0) {
            func_002990F0(1);
            func_00298F50();
        }
    } else {
        D_00243B18 = 0;
        func_0027B408();
    }
}
/* localdecomp:end func_00298FD0 */
