#include "common.h"

/* localdecomp:start func_L02_003067B8 */
#include "vu0.h"

typedef struct {
    u8 pad_0[0x70];
    s32 path;      /* 0x70 */
    f32 dz;        /* 0x74 */
    f32 speed;     /* 0x78 */
    f32 t;         /* 0x7C */
    vu0_v4 vel;    /* 0x80 */
    s32 flag;      /* 0x90 */
    f32 dt;        /* 0x94 */
    s32 timer;     /* 0x98 */
} S_003067B8;

extern s32 *D_L02_0021C700[];
extern s32 D_L02_001DE4C0;
extern f32 D_L02_001DC4E4;
__asm__(".extern D_L02_001DC4E4, 4");
extern f32 D_L02_001DC4E8;
__asm__(".extern D_L02_001DC4E8, 4");
extern s32 D_L02_001DC4EC;
__asm__(".extern D_L02_001DC4EC, 4");
extern s32 D_L02_001DC4F0;
__asm__(".extern D_L02_001DC4F0, 4");
extern s32 D_001D545C;
__asm__(".extern D_001D545C, 16");
extern u8 D_001A4C60[];

extern f32 func_0038CF00(void *, void *);
extern f32 func_0038CF38(void *, void *);
extern s32 func_00382468(s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_00477998(void *, f32, s32, void *, void *, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_0038D000(void *, void *, void *);
extern void func_L01_00459C50(s32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_004561B8(void *);
extern void func_L01_0044BB30(void *, void *, s32, f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern s32 func_0038CAD0(void *);
extern void func_003C2880(void *);
extern void func_L02_00306C88(u8 *);
extern void func_L01_00451E78(void *, s32, f32);

/* Update of a moby that circles a spline path, playing a sound when the hero is near. When hit
   it is knocked away, falls with gravity and is removed; state 3 adds a splash. */
void func_L02_003067B8(u8 *moby) {
    S_003067B8 *pvars = *(S_003067B8 **)(moby + 0x68);
    s32 *path = D_L02_0021C700[pvars->path];
    f32 height;
    f32 closing_length;

    switch (*(u8 *)(moby + 0x20)) {
    case 0:
        if (pvars->path == -1) {
            func_003C2880(moby);
            return;
        }
        D_L02_001DC4F0 = -1500;
        D_L02_001DC4EC = 0;
        height = func_0038CF00(path + 4, path + 8);
        closing_length = func_0038CF00(path + 4, path + path[0] * 4);
        pvars->dt = D_L02_001DC4E4 * 0.020000001f / height;
        pvars->flag = fabs_asm(height - closing_length) < 1.0f;
        pvars->t = pvars->speed * (f32)path[0];
        *(u8 *)(moby + 0x20) = 1;
        *(f32 *)(moby + 0x2C) = *(f32 *)(moby + 0x2C) * D_L02_001DC4E8;
        *(u8 *)(moby + 0x30) = 0xFF;
    case 1:
        if (D_L02_001DC4F0 + 750 < D_L02_001DE4C0) {
            if (func_0038CF38(moby + 0x10, D_001A4C60) < 20.0f) {
                if (func_00382468(250) == 0) {
                    func_003A52A0(0, 0, moby);
                    D_L02_001DC4F0 = D_L02_001DE4C0;
                }
            }
        }
        height = *(f32 *)(moby + 0x18);
        func_L01_00477998(path, pvars->t, pvars->flag, moby + 0x10, moby + 0xF0, 0);
        *(f32 *)(moby + 0xF4) = *(f32 *)(moby + 0xF4) * 0.5f;
        *(f32 *)(moby + 0x18) = *(f32 *)(moby + 0x18) + pvars->dz;
        pvars->t = pvars->t + pvars->dt;
        if ((f32)path[0] < pvars->t) {
            pvars->t = pvars->t - (f32)path[0];
        }
        if (*(u8 *)(moby + 0x60) & 2) {
            if (height < *(f32 *)(moby + 0x18)) {
                if (*(u8 *)(moby + 0x43) != 0) {
                    func_003C3A10(moby, 0, 0, 10);
                }
            } else if (*(u8 *)(moby + 0x43) != 1) {
                func_003C3A10(moby, 1, 0, 10);
            }
        }
        if (func_L01_00447490(moby, 0x10000, 0)) {
            pvars->vel.x = D_L02_001DC4E4 * 0.020000001f * 0.5f;
            func_0038D000(&pvars->vel, &pvars->vel, moby + 0xC0);
            pvars->vel.z = -0.060000002f;
            D_L02_001DC4EC++;
            if (D_L02_001DC4EC >= 10 && D_001D545C == 0x11) {
                func_L01_00459C50(20);
            }
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    case 2:
        if (func_L01_004561B8(moby)) {
            func_L01_0044BB30(moby, moby + 0x10, -1, 0.5f, 13.0f);
            func_003A52A0(1, 0, moby);
            pvars->timer = 500;
        }
        *(f32 *)(moby + 0x48) = 0.5f;
        vec_add_ba(moby + 0x10, moby + 0x10, &pvars->vel);
        pvars->vel.z = pvars->vel.z - 0.0043200003f;
        pvars->vel.x = pvars->vel.x * 0.976f;
        pvars->vel.y = pvars->vel.y * 0.976f;
        *(f32 *)(moby + 0xF0) = func_0038DAB8(-3.1415927f, (*(f32 *)(moby + 0xF0) + 3.1415927f) * 0.94f);
        if (fabs_asm(((f32 (*)(void *, s32, f32, void *))func_003C3D30)(moby + 0x10, 0, 0.5f, 0) - *(f32 *)(moby + 0x18)) < 0.5f) {
            pvars->timer = 25;
            func_L01_004450F0(moby, 3, -1);
        }
        if (func_0038CAD0(&pvars->timer)) {
            func_003C2880(moby);
        }
        break;
    case 3:
        if (func_L01_004561B8(moby)) {
            func_L02_00306C88(moby);
            func_L01_00451E78(moby, 1, 0.0f);
        }
        *(f32 *)(moby + 0x18) = *(f32 *)(moby + 0x18) + pvars->vel.z;
        if (func_0038CAD0(&pvars->timer)) {
            func_003C2880(moby);
        }
        break;
    }
}
/* localdecomp:end func_L02_003067B8 */
