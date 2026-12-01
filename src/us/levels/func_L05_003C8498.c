/* NTSC-U counterpart of func_L05_003CA628 (src/levels/shared/L05_003CA628.c). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L05_003C8498 */
extern s32 func_L01_00452EC8(void *);
extern s32 func_00388398(void *);
extern void func_003BD360(void *);
extern f32 func_00388770(void *);
extern f32 func_003887C8(void *, void *);
extern void func_00388830(void *, void *, f32);
extern void func_L01_00443628(void *, void *, s32, void *, f32);
extern void func_L01_004C76B8(void);
extern void func_L01_004C76F0(void);
extern s32 func_003CE740(void *, void *, s32, void *, void *);
extern void func_L05_003C8EE8(void *);
extern void func_L05_003C8CC8(void *);
extern void func_L01_004026A0(void *, void *);
extern void func_L05_003C8748(u8 *);
extern u8 D_L05_001D66B0[8];
extern u8 *D_L05_001EA758[];
extern vu0_q D_L05_001EA760[];

static __inline__ void scale_003CA628(void *d, void *v, f32 s) {
    func_00388830(d, v, s);
}

void func_L05_003C8498(u8 *obj) {
    vu0_v4 old;
    vu0_v4 dest;
    vu0_q work[3];
    u8 *sub;
    u8 *hit;
    s32 result;
    f32 len;

    old = *(vu0_v4 *)(obj + 0x10);
    sub = *(u8 **)(obj + 0x68);
    if (obj[0x20] == 0) {
        if (func_L01_00452EC8(obj) == 0) {
            vec_add_ab(obj + 0x10, obj + 0x10, sub);
        }
        if (func_00388398(sub + 0x24)) {
            func_003BD360(obj);
            return;
        }
        if (*(s32 *)(sub + 0x30) == 0) {
            if (func_00388770(sub) > *(f32 *)(sub + 0x20)) {
                vec_add_ab(&dest, obj + 0x10, sub);
            } else {
                scale_003CA628(&dest, sub, *(f32 *)(sub + 0x20));
                vec_add_ab(&dest, &dest, obj + 0x10);
            }
            func_L01_00443628(work, obj, 0x10001, D_L05_001D66B0, *(f32 *)(sub + 0x34));
            func_L01_004C76B8();
            result = func_003CE740(obj + 0x10, &dest, 16, obj, work);
            if (result && (hit = D_L05_001EA758[0]) && *(s16 *)(hit + 0xAA) == 0x186D && hit[0x20] != 2 && hit[0x20] != 5) {
                hit[0x20] = 4;
            }
            func_L01_004C76F0();
            if (result) {
                *(s32 *)(sub + 0x30) = 1;
                *(vu0_q *)(sub + 0x10) = D_L05_001EA760[0];
                len = func_003887C8(obj + 0x10, sub + 0x10);
                len = len / func_00388770(sub);
                *(s32 *)(sub + 0x24) = ((s32)len);
                *(f32 *)(sub + 0x28) = 1.0f / (f32)*(s32 *)(sub + 0x24);
                if (*(u8 **)((u8 *)D_L05_001EA760 - 8) == 0) {
                    func_L05_003C8EE8(obj);
                } else {
                    func_L05_003C8CC8(sub + 0x10);
                }
            }
        }
        func_L01_004026A0(func_L05_003C8748, obj);
    }
    if (*(f32 *)(obj + 0x10) < 2.0f || *(f32 *)(obj + 0x10) > 1021.0f ||
        *(f32 *)(obj + 0x14) < 2.0f || *(f32 *)(obj + 0x14) > 1021.0f ||
        *(f32 *)(obj + 0x18) < 2.0f || *(f32 *)(obj + 0x18) > 1021.0f) {
        func_003BD360(obj);
    }
}
/* localdecomp:end func_L05_003C8498 */
