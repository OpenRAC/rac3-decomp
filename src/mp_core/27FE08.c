#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0027FE08 */
typedef int u128_387B10 __attribute__((mode(TI)));
extern s32 D_002446A8;
extern u8 D_00242D80[];
void func_0027FE08(long *a, s32 *b) {
    u8 *p;
    u8 *q;
    u8 *r;
    *(s32 *)(D_002446A8 + 0) = 0x10000005;
    *(s32 *)(D_002446A8 + 4) = 0;
    *(s32 *)(D_002446A8 + 8) = 0;
    *(s32 *)(D_002446A8 + 0xC) = 0x50000005;
    r = (u8 *)D_002446A8;
    D_002446A8 = (s32)r + 0x10;
    *(u128_387B10 *)(r + 0x10) = *(u128_387B10 *)D_00242D80;
    p = (u8 *)D_002446A8;
    q = p + 0x10;
    D_002446A8 = (s32)q;
    *(long *)(p + 0x10) = 0x4C;
    *(long *)(q + 8) = b[0];
    *(long *)(q + 0x10) = a[0];
    *(long *)(q + 0x18) = a[2];
    *(long *)(q + 0x20) = b[1];
    *(long *)(q + 0x28) = a[1];
    *(long *)(q + 0x30) = a[3];
    *(long *)(q + 0x38) = 0;
    D_002446A8 = D_002446A8 + 0x40;
}
/* localdecomp:end func_0027FE08 */
