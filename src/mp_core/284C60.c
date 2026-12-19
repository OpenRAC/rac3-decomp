#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00284C60 */
typedef struct { u16 x0; u16 x2; u16 x4; u8 x6; u8 x7; } E_38ED00;
extern E_38ED00 *D_00244424[];
s32 func_002847D8(s32);
typedef struct { s16 a; s16 b; } P_392108;
typedef struct { s32 w; s32 pad; } W_392108;
extern u8 D_00241EDC;
extern P_392108 *D_00244428[];
extern W_392108 *D_0024442C[];
extern W_392108 *D_00244430[];
s32 func_00284C60(s32 key, s32 n) {
    s32 r;
    s32 idx;
    u32 mask;
    E_38ED00 *e;
    P_392108 *p;
    if (D_00241EDC == 0) {
        r = func_002847D8(key);
        D_00241EDC = (u32)r >> 31;
        e = (E_38ED00 *)((r << 3) + (s32)D_00244424[0]);
        if (e->x0 != 0xFFFF && n < e->x2) {
            idx = e->x4 + n;
            p = (P_392108 *)((idx << 2) + (s32)D_00244428[0]);
            if ((D_00244430[0][p->a].w & 0x80000000) == 0) {
                return (D_0024442C[0][p->b].w & 0x80000000) ? 0 : idx;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_00284C60 */
