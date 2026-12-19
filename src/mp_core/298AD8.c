#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
extern void func_00298AD8(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00298AD8 */
extern s32 func_002949D0(s32);
extern s32 D_0024468C;
extern u8 D_001A4B50[];
extern s32 D_00247300[];
extern u8 D_001A58C7[];
extern u8 D_001F0A00_00298AD8[];
extern void func_00284658(s32 *);
extern void func_00298BA0(s32, s32, s32, s32, s32);
void func_00298AD8(s32 arg) {
    u32 *p;
    s32 idx;
    s32 v;
    s32 d;
    s32 x;
    s32 arr;
    u8 *q;
    s32 f;
    if (arg < 0) {
        D_0024468C = 0;
        return;
    }
    idx = func_002949D0(arg);
    p = (u32 *)(D_001A4B50 + (((u32)arg >> 2) << 2));
    *p |= 1 << (arg & 0x1F);
    func_00284658(D_00247300);
    q = D_001F0A00_00298AD8;
    arr = (s32)q + 8;
    x = (idx * 4 + 2) << 2;
    v = *(s32 *)(x + arr);
    d = D_001A58C7[0];
    if (D_00247300[0]) d = 0;
    f = idx == 0x1F;
    func_00298BA0(v + *(s32 *)(q + 4), *(s32 *)(D_001F0A00_00298AD8 + x + 0xC), (idx << 4) + arr, d, f);
}
/* localdecomp:end func_00298AD8 */
