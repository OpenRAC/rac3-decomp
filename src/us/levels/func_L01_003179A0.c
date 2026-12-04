/* NTSC-U counterpart of func_L01_00317DF0 (src/levels/shared/L01_00314158.c). */
#include "common.h"
typedef struct { u8 pad0[0x25C0]; s32 x25C0; u8 pad25C4[0x2850 - 0x25C4]; s32 x2850; } G_00318408;
extern void func_003BD360(u8 *);
#include "vu0.h"
extern void func_003BD360(u8 *);
extern vu0_v4 D_L01_001E2A40_003179A0;
extern u8 *D_L01_001EEB00[];
extern s32 func_00388398(void *);
extern void func_00388830(f32 *, f32 *, f32);
extern s32 func_003CF790(void *, s32, void *, s32, f32);
extern f32 func_003893C8(f32, f32);
extern f32 func_00388960(f32);
extern f32 func_00389380(f32, f32);
extern f32 func_00389380(f32, f32);
extern f32 func_00388960(f32);
extern f32 func_0037E2A8(void);
extern vu0_v4 D_L01_001E2A40_003179A0;
extern vu0_v4 D_L01_001E2A40_003179A0;

/* localdecomp:start func_L01_003179A0 */
#include "vu0.h"
typedef struct {
    vu0_q vector;
    u8 pad10[8];
    u8 type, mode;
    u16 class_id;
    s32 pad1C, flags;
    u8 pad24[12];
} Hit_00317DF0;
typedef struct { s32 f0, f4; f32 alpha; s32 fC; vu0_q pos; } Particle_00317DF0;
extern G_00318408 D_001A4BE0;
extern u8 D_001A4CC0[];
extern f32 D_L01_002741B0[][2];
extern vu0_q D_L01_001EAAA0[];
extern u8 *D_L01_001EEB00[];
extern s32 D_L01_001DC81C;
extern u8 D_001A4EA0[];
extern Particle_00317DF0 D_L01_001F1BC0[];
extern vu0_v4 D_L01_001E2A40_003179A0;
extern f32 func_0037E2A8(void);
extern f32 func_L01_00442068(f32);
extern void func_0037E4B8(void *, f32, f32, f32);
extern s32 func_003CE740(void *, void *, s32, void *, void *);
extern void func_L01_00318E00(void *, void *, s32);
extern s32 func_00388398(void *);
extern s32 func_003CF790(void *, s32, void *, s32, f32);
extern void func_00388830(f32 *, f32 *, f32);
extern void func_L01_00443628(void *, void *, s32, f32, void *);
extern void func_L01_00443840(void *, void *);
extern void func_L01_003181A0(void);
extern void func_L01_00318428(s32);
extern void func_L01_00318258(u8 *);
extern void func_003BD360(u8 *);
extern void func_L01_00421FE0(s32);
extern f32 func_00388960(f32);
extern f32 func_00389380(f32, f32);
extern f32 func_003893C8(f32, f32);
extern void func_00388BD0(void *, void *);
extern void func_L01_00318560(u8 *);
extern void func_L01_003187D8(u8 *);
extern void func_L01_00319028(void *);
extern void func_L01_00318A10(u8 *);
extern void func_L01_004026A0(void (*)(u8 *), u8 *);

void func_L01_003179A0(u8 *obj)
{
    vu0_v4 v;
    Hit_00317DF0 hit;
    u8 *vars = *(u8 **)(obj + 0x68);
    f32 t;
    s32 i, j, count;
    Particle_00317DF0 *particle;

    *(vu0_q *)(obj + 0x10) = *(vu0_q *)((u8 *)D_001A4BE0.x25C0 + 0x10);
    switch (obj[0x20]) {
    case 0:
        obj[0x20] = 1;
        *(s32 *)(vars + 4) = 60;
        *(s32 *)(vars + 20) = 0;
        for (i = 0; i < 137; i++) {
            D_L01_002741B0[i][0] = func_0037E2A8();
            D_L01_002741B0[i][1] = func_0037E2A8();
        }
    case 1:
        obj[0x20] = 2;
    case 2:
        *(f32 *)(vars + 20) = func_L01_00442068(1.0f - (f32)*(s32 *)(vars + 4) / 60.0f) * 15.0f;
        if (*(s32 *)(vars + 4) % 3 == 0 && *(s32 *)(vars + 24) == 0) {
            f32 a = func_0037E2A8();
            f32 b = func_0037E2A8();
            func_0037E4B8(&v, *(f32 *)(vars + 20), a, b);
            vec_add_ab(&v, &v, D_001A4CC0);
            if (func_003CE740(D_001A4CC0, &v, 0, *(void **)(D_001A4CC0 + 0x24E0), 0))
                *(vu0_q *)&v = D_L01_001EAAA0[0];
            func_L01_00318E00(obj, &v, 10);
        }
        if (*(s32 *)(vars + 4) < 10 && (*(s32 *)(vars + 4) & 7) == 0)
            func_L01_00318428((s32)obj);
        if (func_00388398(vars + 4)) {
            *(s32 *)(vars + 4) = 120;
            obj[0x20] = 3;
            if (*(s32 *)(vars + 24) == 0) {
                count = func_003CF790(D_001A4CC0, 0, obj, 0, 10.0f);
                for (j = 0; j < count; j++) {
                    u8 *moby = D_L01_001EEB00[j];
                    if ((*(unsigned long *)(moby + 0x30) & 0x500000000000UL) &&
                        moby != (u8 *)D_001A4BE0.x25C0 &&
                        *(s16 *)(moby + 0xAA) != 0xCE7 &&
                        *(s16 *)(moby + 0xAA) != 0x107E &&
                        *(s16 *)(moby + 0xAA) != 0x1A17 &&
                        *(s16 *)(moby + 0xAA) != 0xBB8) {
                        vec_sub_ba(&v, moby + 0x10, (u8 *)&D_001A4BE0 + 0xE0);
                        func_00388830((f32 *)&v, (f32 *)&v, 1.0f);
                        func_00388830((f32 *)&hit, (f32 *)&hit, 1.0f);
                        func_L01_00443628(&hit, obj, 0x1030000, 30.0f, &v);
                        hit.vector = *(vu0_q *)&v;
                        hit.flags = 1;
                        ((f32 *)&hit.vector)[3] = 5627.9248046875f;
                        hit.type = 5;
                        hit.mode = 3;
                        hit.class_id = *(u16 *)(D_L01_001EEB00[j] + 0xAA);
                        func_L01_00443840(D_L01_001EEB00[j], &hit);
                    }
                }
            }
            ((void (*)(u8 *))func_L01_003181A0)(obj);
        }
        break;
    case 3:
        if ((*(s32 *)(vars + 4) & 7) == 0)
            func_L01_00318428((s32)obj);
        func_00388398(vars + 4);
        func_L01_00318258(obj);
        if (*(s32 *)(vars + 4) == 40)
            obj[0x20] = 4;
        break;
    case 4:
        if (func_00388398(vars + 4) && *(s32 *)vars == 0) {
            if (*(u8 **)(vars + 8))
                func_003BD360(*(u8 **)(vars + 8));
            if (*(u8 **)(vars + 12))
                func_003BD360(*(u8 **)(vars + 12));
            if (*(s32 *)(vars + 16) != -1)
                func_L01_00421FE0(*(s32 *)(vars + 16));
            D_L01_001DC81C = 0;
            func_003BD360(obj);
            return;
        }
        break;
    }
    t = (func_00388960((1.0f - (f32)*(s32 *)(vars + 4) / 120.0f) * 6.2831855f - 3.1415927f) + 1.0f) * 0.5f;
    if (*(u8 **)(vars + 8)) {
        u8 *moby = *(u8 **)(vars + 8);
        **(s32 **)(moby + 0x68) = (s32)(t * 32.0f);
        *(f32 *)(*(u8 **)(vars + 8) + 0xF8) = func_00389380(*(f32 *)(*(u8 **)(vars + 8) + 0xF8), 0.0523598827f);
        moby = *(u8 **)(vars + 8);
        func_00388BD0(moby + 0xC0, moby + 0xF0);
        *(f32 *)(*(u8 **)(vars + 8) + 0xC0) *= 0.5f;
        *(f32 *)(*(u8 **)(vars + 8) + 0xD4) *= 0.5f;
        *(f32 *)(*(u8 **)(vars + 8) + 0xE8) = t * 1.5f;
        *(vu0_q *)(*(u8 **)(vars + 8) + 0x10) = *(vu0_q *)((u8 *)D_001A4BE0.x25C0 + 0x10);
    }
    if (*(u8 **)(vars + 12)) {
        u8 *moby = *(u8 **)(vars + 12);
        **(s32 **)(moby + 0x68) = (s32)(t * 32.0f);
        *(f32 *)(*(u8 **)(vars + 12) + 0xF8) = func_003893C8(*(f32 *)(*(u8 **)(vars + 12) + 0xF8), 0.0523598827f);
        moby = *(u8 **)(vars + 12);
        func_00388BD0(moby + 0xC0, moby + 0xF0);
        *(f32 *)(*(u8 **)(vars + 12) + 0xE8) = t;
        *(vu0_q *)(*(u8 **)(vars + 12) + 0x10) = *(vu0_q *)((u8 *)D_001A4BE0.x25C0 + 0x10);
    }
    if (*(s32 *)(vars + 16) != -1) {
        particle = &D_L01_001F1BC0[*(s32 *)(vars + 16)];
        func_00388830((f32 *)&v, (f32 *)D_001A4EA0, 0.5f);
        vec_add_ba(&particle->pos, *(u8 **)(D_001A4EA0 + 0x2300) + 0x10, &v);
        vec_sub_ab(&v, &D_L01_001E2A40_003179A0, &particle->pos);
        func_00388830((f32 *)&v, (f32 *)&v, 0.15f);
        vec_add_ab(&particle->pos, &particle->pos, &v);
        ((f32 *)&particle->pos)[3] = 5.0f;
        particle->alpha = t;
        particle->fC = 0;
    }
    func_L01_00318560(obj);
    func_L01_003187D8(obj);
    func_L01_00319028(obj);
    func_L01_004026A0(func_L01_00318A10, obj);
}
/* localdecomp:end func_L01_003179A0 */
