#include "common.h"

/* localdecomp:start func_L19_003CFC58 */
#include "vu0.h"
typedef struct {
    s32 count;
    u8 pad4[0xC];
    vu0_v4 pts[1];
} Path_003CFC58;

typedef struct {
    s32 w0;
    u8 pad4[0x1C];
    s32 w20;
    f32 f24;
    f32 f28;
    u8 b2C;
    u8 b2D;
    u8 b2E;
    u8 b2F;
    u8 pad30[0x24];
    Path_003CFC58 *w54;
    f32 f58;
    s32 w5c;
    s32 w60;
    s32 w64;
    u8 pad68[8];
    vu0_v4 v70;
    vu0_v4 v80;
    vu0_v4 v90;
    vu0_v4 va0;
    s32 wb0;
    s32 wb4;
    s32 wb8;
    s32 wbc;
} V_003CFC58;

extern Path_003CFC58 *D_L19_0021D500[];
extern u8 D_001A30B0[];
extern u8 D_L19_001D66F0[8];
extern s32 D_00142668[];
extern u8 *D_L19_001E8E58[];
extern char D_L19_001D64E0[] __attribute__((section(".sdata")));
extern void func_003C2880(void *);
extern void func_003C7DD8(void *);
extern void func_L01_0040C7A0(void *, void *);
extern void func_L01_0040C8A0(void *, void *);
extern s32 func_L01_0040E050(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003A4F28(s32);
extern s32 func_003A52A0(s32, s32, u8 *);
extern u8 *func_L01_0046B458(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);
extern void func_L01_00404A10(void *, void *);
extern void func_L19_003D0108(void *arg0);
extern s32 func_L19_003D0130(s32 a);
extern s32 func_L03_00433C70(void *, void *, void *, s32, s32, s32, s32, f32, f32);

void func_L19_003CFC58(u8 *obj) {
    V_003CFC58 *v = *(V_003CFC58 **)(obj + 0x68);
    u8 *s;
    s32 off;

    switch (obj[0x20]) {
    case 0:
        if (v->w0 == -1) {
            func_003C2880(obj);
            return;
        }
        obj[0x31] = 0;
        *(u16 *)(obj + 0x34) |= 1;
        v->w5c = 0;
        v->w54 = D_L19_0021D500[v->w0];
        v->v90 = v->v70 = v->w54->pts[0];
        v->va0 = v->v80 = v->w54->pts[1];
        v->wb0 = -1;
        v->wb4 = -1;
        v->wb8 = (v->b2F << 24) | (v->b2E << 16) | (v->b2D << 8) | v->b2C;
        v->wbc = (v->b2F << 24) | (v->b2E << 16) | (v->b2D << 8) | v->b2C;
        func_L01_0040C7A0(&v->v90, D_L19_001D64E0);
        if (v->w20 == 0) {
            v->f58 = (v->f28 * 5.0f + 2.0f) / 6.0f;
            func_L01_004450F0(obj, 2, -1);
        } else {
            v->f58 = (v->f24 * 5.0f + 2.0f) / 6.0f;
            func_L01_004450F0(obj, 1, -1);
        }
        return;
    case 2:
        if (v->w60 != -1) {
            s = D_001A30B0 + (v->w60 << 7);
            if (*(u8 **)(s + 0xDC) == obj && s[0xD0] != 0) {
                func_003A4F28(v->w60);
            }
        }
        v->w60 = -1;
        if (func_L01_0040E050(&v->f58) != 0) {
            v->f58 = (v->f24 * 5.0f + 2.0f) / 6.0f;
            func_L01_004450F0(obj, 1, -1);
        }
        return;
    case 1:
        if (func_L01_0040E050(&v->f58) != 0) {
            v->w5c = v->w5c + 1;
            if (v->w5c >= v->w54->count - 1) {
                v->w5c = 0;
                v->f58 = (v->f28 * 5.0f + 2.0f) / 6.0f;
                func_L01_004450F0(obj, 2, -1);
            } else {
                v->f58 = (v->f24 * 5.0f + 2.0f) / 6.0f;
            }
            /* Byte offset of the current point in the path block, then of the next one. */
            off = (v->w5c << 4) + 0x10;
            v->v90 = v->v70 = *(vu0_v4 *)((u8 *)v->w54 + off);
            off += 0x10;
            v->va0 = v->v80 = *(vu0_v4 *)((u8 *)v->w54 + off);
            *(vu0_v4 *)(obj + 0x10) = v->v80;
            func_003C7DD8(obj);
            if (obj[0x20] == 2) {
                return;
            }
        }
        if (v->w60 == -1 || (s = D_001A30B0 + (v->w60 << 7), *(u8 **)(s + 0xDC) != obj) || s[0xD0] == 0) {
            v->w60 = func_003A52A0(0, 4, obj);
        }
        func_L01_0046B458((u8 *)&v->v70, 1, 1.0f, 1.0f, (v->b2F << 24) | (v->b2E << 16) | (v->b2D << 8) | v->b2C,
                          0, 0, D_L19_001D66F0, 0.0f, 0);
        func_L01_0046B458((u8 *)&v->v80, 1, 1.0f, 1.0f, (v->b2F << 24) | (v->b2E << 16) | (v->b2D << 8) | v->b2C,
                          0, 0, D_L19_001D66F0, 0.0f, 0);
        func_L01_0040C8A0(&v->v90, D_L19_001D64E0);
        func_L01_00404A10(func_L19_003D0108, obj);
        if (func_L03_00433C70(obj, &v->v70, &v->v80, 0x410001, 0, 1, 0,
                              (f32)func_L19_003D0130(D_00142668[0] / 5 + 1), 1.0f) != 0
            && D_L19_001E8E58[0] != 0 && v->w64 <= 0) {
            func_003A52A0(1, 0, obj);
            v->w64 = 0x11;
        }
        break;
    }
}
/* localdecomp:end func_L19_003CFC58 */

/* localdecomp:start func_L19_003D0108 */
/* m2c3 */
void func_L01_0040C948(s32, s32 *);              /* extern */
extern s32 D_001D64E0;

void func_L19_003D0108(void *arg0) {
    func_L01_0040C948((*(s32 *)((u8 *)(arg0) + 0x68)) + 0x90, &D_001D64E0);
}
/* localdecomp:end func_L19_003D0108 */

/* localdecomp:start func_L19_003D0130 */
extern s16 D_001426A0[];

s32 func_L19_003D0130(s32 a) {
    f32 f = 0.0f;

    switch (D_001426A0[0]) {
    case 0:
        f = 0.0f;
        break;
    case 1:
        f = 0.33f;
        break;
    case 2:
        f = 0.5f;
        break;
    case 3:
        f = 0.67f;
        break;
    case 4:
        f = 0.8f;
        break;
    }
    if (f <= 0.0f) {
        return a;
    }
    return (s32)((f32)a / f);
}
/* localdecomp:end func_L19_003D0130 */
