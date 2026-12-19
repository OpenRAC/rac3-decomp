#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00285960 */
/* from rac1-decomp's InitMemSlots (initonce.c), the slot table and its sizes adapted */
extern void func_0011D534(void *, s32, s32);
extern s32 D_00247480[];
extern u8 D_002B1A7F[];
extern u8 D_01F38000[];
extern u8 D_01FFC000[];
extern s32 D_002446B0;
__asm__(".extern D_002446B0, 16");

void func_00285960(void) {
    s32 base;
    s32 size;
    s32 a, b, c;
    s32 e, f, g;
    s32 h;

    func_0011D534(D_00247480, 0, 0xA0);
    D_00247480[0] = 0;
    base = (s32)D_002B1A7F & 0xFFFFF000;
    size = D_002446B0;
    D_00247480[3] = base;
    a = base + size;
    D_00247480[4] = a;
    b = a + size;
    D_00247480[5] = b;
    c = b + 0x100000;
    D_00247480[6] = c;
    e = (s32)D_01F38000;
    h = (s32)D_01FFC000;
    D_00247480[34] = e;
    f = e - 0x40000;
    D_00247480[33] = f;
    g = f - 0x64000;
    D_00247480[32] = g;
    D_00247480[31] = g;
    D_00247480[26] = c;
    D_00247480[35] = h;
    D_00247480[27] = g;
    D_00247480[36] = 0x7000000;
    D_00247480[37] = 0x7100000;
    D_00247480[38] = 0x7180000;
    D_00247480[1] = 0x100000;
    D_00247480[2] = base;
    D_00247480[39] = 0x7200000;
}
/* localdecomp:end func_00285960 */
