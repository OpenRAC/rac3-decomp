#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
extern void func_00285660(s32, s32, s32, s32, s32, s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00285660 */
extern u32 *D_002446A8_00285660;
extern int func_00139EA0(void *, s16, s16, s16, s32, s32, s16, s16);
extern void func_001264E0(s32);
extern int func_0013A1C8(void *, s32);
void func_00285660(s32 a0, s32 a1, s32 a2, s32 d, s32 e, s32 f) {
    u32 tmp[24];
    u32 *buf;
    s32 c, m;
    c = (1 << d) >> 6;
    m = 1 << (d + e - 4);
    if (c <= 0) c = 1;
    if (f == 0) {
        D_002446A8_00285660[0] = 0x10000006;
        D_002446A8_00285660[1] = 0;
        D_002446A8_00285660[2] = 0;
        D_002446A8_00285660[3] = 0x50000006;
        buf = D_002446A8_00285660 + 4;
        D_002446A8_00285660 = (u32 *)((u8 *)D_002446A8_00285660 + 0x70);
    } else {
        buf = tmp;
    }
    func_00139EA0(buf, a1, c, a2, 0, 0, 1 << d, 1 << e);
    if (f == 0) {
        D_002446A8_00285660[0] = m | 0x30000000;
        D_002446A8_00285660[1] = a0;
        D_002446A8_00285660[2] = 0;
        D_002446A8_00285660[3] = m | 0x50000000;
        D_002446A8_00285660 += 4;
    } else {
        func_001264E0(0);
        func_0013A1C8(buf, a0);
    }
}
/* localdecomp:end func_00285660 */
