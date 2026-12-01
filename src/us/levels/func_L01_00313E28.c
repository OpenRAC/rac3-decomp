/* NTSC-U counterpart of func_L01_00314158 (src/levels/shared/L01_00314158.c). */
#include "common.h"
typedef struct {
    u8 *obj;
    s32 col;
    s32 pad8;
    f32 t;
    u8 pad10[16];
} Ent_003153D8;
/* localdecomp:start func_L01_00313E28 */
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_00314158;
typedef struct { s32 first, second; } Colors_00314158; /* two colours (0x00BBGGRR) */
extern Ent_003153D8 D_L01_00271BC0[];
extern s32 D_L01_001E17C0;
extern f32 D_L01_001DC7B8;
__asm__(".extern D_L01_001DC7B8, 4");
extern Colors_00314158 D_L01_001DC790;
__asm__(".extern D_L01_001DC790, 8");
extern Colors_00314158 D_L01_001DC798;
__asm__(".extern D_L01_001DC798, 8");
extern Colors_00314158 D_L01_001DC7A0;
__asm__(".extern D_L01_001DC7A0, 8");
extern Colors_00314158 D_L01_001DC7A8;
__asm__(".extern D_L01_001DC7A8, 8");
extern Colors_00314158 D_L01_001DC7B0;
__asm__(".extern D_L01_001DC7B0, 8");
extern void func_003BEBF8(f32 *, f32, f32);
extern s32 func_L01_004562A0(void *, s32, f32);
extern void func_L01_003142F0(u8 *, Colors_00314158 *, s32, f32, s32);
extern u8 **func_L01_00445E80(u8 *);
extern void func_L01_00438908(u8 *, s32, s32, s32);
extern void func_L01_003148F0(u8 *, Colors_00314158 *, f32);
extern void func_L01_00314F28(u8 *);
extern void func_L01_00315180(u8 *);
extern void func_L01_003153D8(s32, s32);
extern void func_003BD360(u8 *);
/* the effect on obj is over: hand obj back to the effect's callback (restoring its colour and
   flag 2) or destroy it, then move the last entry into slot i */
static __inline__ void finish_00314158(s32 i, u8 *obj) {
    if (*(void (**)(u8 *))D_L01_00271BC0[i].pad10 != 0) {
        s32 c = D_L01_00271BC0[i].col;
        func_L01_00438908(obj, c & 0xFF, (c >> 8) & 0xFF, (c >> 16) & 0xFF);
        obj[0x23] = 0x80;
        *(u16 *)(obj + 0x34) &= ~2;
        (*(void (**)(u8 *))D_L01_00271BC0[i].pad10)(obj);
    } else {
        func_003BD360(obj);
    }
    {
        s32 n = D_L01_001E17C0;
        D_L01_001E17C0 = n - 1;
        D_L01_00271BC0[i] = *(D_L01_00271BC0 + n - 1);
    }
}

void func_L01_00313E28(void) {
    s32 i;
    u8 *obj;
    f32 *phase;
    Colors_00314158 *colors;
    V_00314158 sphere;
    u8 **twin;

    for (i = 0; i < D_L01_001E17C0; i++) {
        switch (D_L01_00271BC0[i].pad8) {
        case 0: case 1: case 2: case 6: case 7:
            obj = D_L01_00271BC0[i].obj;
            if (D_L01_00271BC0[i].t != 0.0f) {
                colors = 0;
                func_003BEBF8(&D_L01_00271BC0[i].t, 0.0f, D_L01_001DC7B8 * 0.0166666675f /* 0x3CA3D70B */);
                sphere = *(V_00314158 *)(obj + 0x10);
                sphere.w = 5.0f;
                switch (D_L01_00271BC0[i].pad8) {
                case 0: colors = &D_L01_001DC7A0; break;
                case 1: colors = &D_L01_001DC798; break;
                case 2: colors = &D_L01_001DC7A8; break;
                case 6: colors = &D_L01_001DC7B0; break;
                case 7: colors = &D_L01_001DC790; break;
                }
                if (func_L01_004562A0(&sphere, 0, 96.0f) >= 0) {
                    func_L01_003142F0(obj, colors, 0, D_L01_00271BC0[i].t, D_L01_00271BC0[i].pad8);
                    twin = func_L01_00445E80(obj);
                    if (twin != 0 && *twin != 0) {
                        func_L01_003142F0(*twin, colors, 0, D_L01_00271BC0[i].t, D_L01_00271BC0[i].pad8);
                    }
                }
                func_L01_003153D8(i, colors[1].first);
                break;
            }
            finish_00314158(i, obj);
            break;
        case 3:
            obj = D_L01_00271BC0[i].obj;
            phase = &D_L01_00271BC0[i].t;
            if (*phase != 0.0f) {
                func_003BEBF8(phase, 0.0f, D_L01_001DC7B8 * 0.0166666675f);
                func_L01_003148F0(obj, &D_L01_001DC798, *phase);
                func_L01_003153D8(i, D_L01_001DC798.second);
                break;
            }
            finish_00314158(i, obj);
            break;
        case 4:
            obj = D_L01_00271BC0[i].obj;
            phase = &D_L01_00271BC0[i].t;
            if (*phase != 0.0f) {
                func_003BEBF8(phase, 0.0f, D_L01_001DC7B8 * 0.0166666675f);
                if (0.9f <= *phase) {
                    ((void (*)(u8 *, Colors_00314158 *, f32))func_L01_00314F28)(obj, &D_L01_001DC798, *phase);
                    twin = func_L01_00445E80(obj);
                    if (twin != 0 && *twin != 0) {
                        ((void (*)(u8 *, Colors_00314158 *, f32))func_L01_00314F28)(*twin, &D_L01_001DC798, *phase);
                    }
                }
                func_L01_003153D8(i, D_L01_001DC798.second);
                break;
            }
            finish_00314158(i, obj);
            break;
        case 5:
            obj = D_L01_00271BC0[i].obj;
            phase = &D_L01_00271BC0[i].t;
            if (*phase != 0.0f) {
                func_003BEBF8(phase, 0.0f, D_L01_001DC7B8 * 0.0166666675f);
                if (0.9f <= *phase) {
                    ((void (*)(u8 *, Colors_00314158 *, f32))func_L01_00315180)(obj, &D_L01_001DC798, *phase);
                    twin = func_L01_00445E80(obj);
                    if (twin != 0 && *twin != 0) {
                        ((void (*)(u8 *, Colors_00314158 *, f32))func_L01_00315180)(*twin, &D_L01_001DC798, *phase);
                    }
                }
                func_L01_003153D8(i, D_L01_001DC798.second);
                break;
            }
            finish_00314158(i, obj);
            break;
        }
    }
}
/* localdecomp:end func_L01_00313E28 */
