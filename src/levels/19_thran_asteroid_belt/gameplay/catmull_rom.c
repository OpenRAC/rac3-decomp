#include "common.h"
#include "vu0.h"

typedef struct Bar_003CF388 {
    u8 pad_000[0x300];
    s32 f300;
    f32 f304;
    f32 f308;
    f32 f30C;
    f32 f310;
    f32 f314;
    f32 f318;
    f32 f31C;
    f32 f320;
    f32 f324;
    f32 f328;
    f32 f32C;
    f32 f330;
    s32 f334;
    s32 f338;
} Bar_003CF388;
typedef struct Foo_003CF388 {
    u8 pad_000[0x68];
    Bar_003CF388 *f68;
} Foo_003CF388;

/* localdecomp:start func_L19_003CDD90 */
/* Catmull-Rom spline: the value at t (0 to 1) between p1 and p2, with p0 and p3 as the
   neighboring control points. */
f32 func_L19_003CDD90(f32 t, f32 p0, f32 p1, f32 p2, f32 p3) {
    f32 t2, t3;
    t2 = t * t;
    t3 = t2 * t;
    return 0.5f * (2.0f * p1 + (-p0 + p2) * t + (2.0f * p0 - p1 * 5.0f + p2 * 4.0f - p3) * t2 + (-p0 + p1 * 3.0f - p2 * 3.0f + p3) * t3);
}
/* localdecomp:end func_L19_003CDD90 */

/* localdecomp:start func_L19_003CDE10 */
extern f32 func_L19_003CDD90(f32, f32, f32, f32, f32);

/* Catmull-Rom interpolation of the x, y and z of four points at t, written to out. */
void func_L19_003CDE10(f32 *out, f32 *p0, f32 *p1, f32 *p2, f32 *p3, f32 t) {
    out[0] = func_L19_003CDD90(t, p0[0], p1[0], p2[0], p3[0]);
    out[1] = func_L19_003CDD90(t, p0[1], p1[1], p2[1], p3[1]);
    out[2] = func_L19_003CDD90(t, p0[2], p1[2], p2[2], p3[2]);
}
/* localdecomp:end func_L19_003CDE10 */

/* localdecomp:start func_L19_003CDEC0 */
typedef struct { f32 x, y, z, w; } V_3CDEC0 __attribute__((aligned(16)));

__asm__(".extern D_001D66D0, 16");
__asm__(".extern D_001D545C, 16");
__asm__(".extern D_L19_001DF71C, 16");
__asm__(".extern D_L19_001DF800_003CDEC0_b, 16");
__asm__(".extern D_L19_001DF800_003CDEC0, 4");
__asm__(".extern D_L19_001DF050, 4");
extern s32 D_001D66D4;
extern s32 D_001D66D0;
extern s32 D_001D545C;
extern u8 D_001BBC40[];
extern u8 *D_L19_001DF71C;
extern u8 *D_L19_001DF800_003CDEC0_b;
extern u8 *D_L19_001DF800_003CDEC0;
extern f32 D_L19_001DF050;
extern s32 D_L19_002D4030[];
extern u8 *D_001D52FC;
extern u16 D_001A7464[];
extern u8 D_001A4C60[];
extern u8 D_001A4BE0[];
extern u8 D_L19_001E2080[];
typedef struct { u8 pad0[0x20]; f32 f20; u8 pad24[4]; s32 f28; s32 f2C; } E_3CDEC0;
extern E_3CDEC0 D_L19_001E2100;

extern s32 func_L01_0044C108(void *);
extern void func_L01_00456230(void *, s32);
extern void func_L01_004450F0(u8 *, s32, s32);
extern s32 func_L01_00445AD0(s32, s32, s32);
extern s32 func_00382380(void *, s32, s32);
extern s32 func_L01_00452560(s32, s32, s32, s32, s32, s32, s32);
extern void func_0038A238(s32);
extern void func_L01_0042B068(s32, s32);
extern void func_L01_004F50C8(void *, void *, s32, s32);
extern s32 func_L01_004561B8(u8 *);
extern void func_L01_003EB438(s32, void *, void *, s32, s32, s32);
extern void func_L19_004F32A0(s32, s32);
extern void func_L01_003EB350(s32, void *);
extern void func_L01_003EB3C0(s32, void *);
extern void func_L01_003EB5E0(s32, s32);
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038D160(f32, f32);
extern void func_003C4098(void *, void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L19_003CDE10(f32 *, f32 *, f32 *, f32 *, f32 *, f32);

/* Update of the controller of a scripted sequence. It shows a prompt in a trigger cuboid (or
   starts from a second cuboid), then runs a scripted camera over cuboid positions, the last part
   along a Catmull-Rom path, holds the hero at the end cuboid meanwhile and finally turns the
   camera back over to him. Skipped once its progress flag is set. */
void func_L19_003CDEC0(u8 *moby) {
    u8 *pvars;
    u8 *target_moby;
    u8 *target_pvars;
    u8 *target;
    u8 *cuboids;
    V_3CDEC0 camera_pos;
    V_3CDEC0 look_at;
    V_3CDEC0 camera_angles;
    V_3CDEC0 from;
    V_3CDEC0 to;
    V_3CDEC0 *angles;
    u8 *hero;
    f32 f;

    if (func_L01_0044C108(moby + 0x10) == 0)
        return;
    if (D_001D66D4 == 1 || D_001D66D4 == 2)
        return;
    if (D_001D66D0 == 1)
        return;
    if (D_001D66D0 == 2)
        return;
    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 0) {
        if (D_001BBC40[*(s32 *)(pvars + 8) + D_001D545C * 16] & 0x80) {
            func_L01_00456230(D_L19_001DF71C + (*(s32 *)(pvars + 0x14) << 8), 1);
            func_L01_004450F0(moby, 3, -1);
        } else {
            *(s32 *)(pvars + 0xC) = 0;
            func_L01_004450F0(moby, 1, -1);
        }
    }
    if (moby[0x20] == 1) {
        if ((D_001BBC40[*(s32 *)(pvars + 8) + D_001D545C * 16] & 0x80) == 0) {
            if (func_L01_00445AD0(*(s32 *)(pvars + 4), -1, 0) == 0) {
                if (func_00382380(D_001A4C60, *(s32 *)(pvars + 0x20), 0) != 0 && moby[0xBC] == 0) {
                    func_L01_004450F0(moby, 5, -1);
                } else if (func_00382380(D_001A4C60, *(s32 *)pvars, 0) != 0) {
                    func_L01_00452560(0, 9, 0x1420, 1, 0, 0, 0);
                    if (D_L19_002D4030[0] == 9 && *(s32 *)(D_001D52FC + 0x1A4) == 0x10) {
                        func_0038A238(0x19);
                        D_L19_001DF050 = 1.0f;
                        func_L01_0042B068(1, 0);
                        func_L01_004F50C8(D_L19_001DF800_003CDEC0_b + (*(s32 *)(pvars + 0x10) << 7) + 0x30,
                                          D_L19_001DF800_003CDEC0_b + (*(s32 *)(pvars + 0x10) << 7) + 0x70, 0, 1);
                    }
                }
            }
        } else {
            D_001A7464[0] = 0;
            func_L01_00456230(D_L19_001DF71C + (*(s32 *)(pvars + 0x14) << 8), 1);
            func_L01_004450F0(moby, 3, -1);
        }
    }
    if (moby[0x20] == 5) {
        if (func_L01_004561B8(moby) != 0) {
            func_L01_003EB438(0, D_L19_001E2080, D_L19_001E2080 + 0x10, 0, 0, 0);
            func_L19_004F32A0(0x74, 1);
        }
        look_at = *(V_3CDEC0 *)((*(s32 *)(pvars + 0x28) << 8) + (s32)D_L19_001DF71C + 0x10);
        camera_pos = *(V_3CDEC0 *)((*(s32 *)(pvars + 0x44) << 7) + (s32)D_L19_001DF800_003CDEC0_b + 0x30);
        if (*(u16 *)(moby + 0x96) >= 0x33) {
            func_L01_004450F0(moby, 4, -1);
            func_L19_004F32A0(0, 1);
        }
        camera_angles.x = 0.0f;
        camera_angles.y = -func_0038D160(func_0038CF38(&camera_pos, &look_at), look_at.z - camera_pos.z);
        camera_angles.z = func_0038D160(look_at.x - camera_pos.x, look_at.y - camera_pos.y);
        func_L01_003EB350(0, &camera_pos);
        func_L01_003EB3C0(0, &camera_angles);
    }
    if (moby[0x20] == 4) {
        target_moby = D_L19_001DF71C + (*(s32 *)(pvars + 0x40) << 8);
        if (func_L01_004561B8(moby) != 0) {
            target = D_L19_001DF71C + (*(s32 *)(pvars + 0x40) << 8);
            target_pvars = *(u8 **)(target + 0x68);
            cuboids = D_L19_001DF800_003CDEC0_b;
            *(f32 *)(target_pvars + 0x88) = *(f32 *)(target_pvars + 0x88) + 3.1415927f;
            *(s32 *)(target_pvars + 0xA0) = -1;
            *(f32 *)(target_pvars + 0x94) = 50.0f;
            *(f32 *)((*(s32 *)(target_pvars + 0x90) << 7) + (s32)cuboids + 0x78) = *(f32 *)((*(s32 *)(target_pvars + 0x90) << 7) + (s32)cuboids + 0x78) + 3.1415927f;
            *(f32 *)(target_pvars + 0x98) = 1.0f;
            func_L01_004450F0(target, 4, -1);
            *(u16 *)(target + 0x34) = *(u16 *)(target + 0x34) & 0xFFFD;
        }
        camera_pos = *(V_3CDEC0 *)((*(s32 *)(pvars + 0x24) << 7) + (s32)D_L19_001DF800_003CDEC0_b + 0x30);
        look_at = *(V_3CDEC0 *)(target_moby + 0x10);
        look_at.z = look_at.z + 8.0f;
        if (moby[0xBC] == 0) {
            if (*(u16 *)(moby + 0x96) >= 0x33) {
                D_L19_001E2100.f20 = 0.4f;
                D_L19_001E2100.f28 = 0x4B;
                D_L19_001E2100.f2C = 0;
                func_003A52A0(1, 0, D_L19_001DF71C + (*(s32 *)(pvars + 0x40) << 8));
                moby[0xBC] = 1;
            }
        }
        camera_angles.x = 0.0f;
        camera_angles.y = -func_0038D160(func_0038CF38(&camera_pos, &look_at), look_at.z - camera_pos.z);
        camera_angles.z = func_0038D160(look_at.x - camera_pos.x, look_at.y - camera_pos.y);
        func_L01_003EB350(0, &camera_pos);
        func_L01_003EB3C0(0, &camera_angles);
        if (*(u16 *)(moby + 0x96) >= 0x7E)
            func_L01_004450F0(moby, 6, -1);
    }
    if (moby[0x20] == 6) {
        f = (f32)*(u16 *)(moby + 0x96);
        if (f < 75.0f) {
            f = f / 75.0f;
            from = *(V_3CDEC0 *)((*(s32 *)(pvars + 0x24) << 7) + (s32)D_L19_001DF800_003CDEC0 + 0x30);
            to = *(V_3CDEC0 *)((*(s32 *)(pvars + 0x44) << 7) + (s32)D_L19_001DF800_003CDEC0 + 0x30);
            func_003C4098(&camera_pos, &from, &to, f);
            look_at = *(V_3CDEC0 *)((*(s32 *)(pvars + 0x40) << 8) + (s32)D_L19_001DF71C + 0x10);
            from.x = 0.0f;
            look_at.z = look_at.z + 8.0f;
            from.y = -func_0038D160(func_0038CF38(&camera_pos, &look_at), look_at.z - camera_pos.z);
            from.z = func_0038D160(look_at.x - camera_pos.x, look_at.y - camera_pos.y);
            look_at = *(V_3CDEC0 *)((*(s32 *)(pvars + 0x54) << 7) + (s32)D_L19_001DF800_003CDEC0_b + 0x30);
            camera_angles.x = 0.0f;
            camera_angles.y = -func_0038D160(func_0038CF38(&camera_pos, &look_at), look_at.z - camera_pos.z);
            camera_angles.z = func_0038D160(look_at.x - camera_pos.x, look_at.y - camera_pos.y) + 6.2831855f;
            func_003C4098(&camera_angles, &from, &camera_angles, f);
            angles = &camera_angles;
        } else {
            f = f - 75.0f;
            f = f * 0.015f;
            if (f < 1.0f) {
                func_L19_003CDE10((f32 *)&camera_pos, (f32 *)(D_L19_001DF800_003CDEC0_b + (*(s32 *)(pvars + 0x44) << 7) + 0x30),
                                  (f32 *)(D_L19_001DF800_003CDEC0_b + (*(s32 *)(pvars + 0x44) << 7) + 0x30),
                                  (f32 *)(D_L19_001DF800_003CDEC0_b + (*(s32 *)(pvars + 0x48) << 7) + 0x30),
                                  (f32 *)(D_L19_001DF800_003CDEC0_b + (*(s32 *)(pvars + 0x4C) << 7) + 0x30), f);
            } else if (f < 2.0f) {
                func_L19_003CDE10((f32 *)&camera_pos, (f32 *)(D_L19_001DF800_003CDEC0 + (*(s32 *)(pvars + 0x44) << 7) + 0x30),
                                  (f32 *)(D_L19_001DF800_003CDEC0 + (*(s32 *)(pvars + 0x48) << 7) + 0x30),
                                  (f32 *)(D_L19_001DF800_003CDEC0 + (*(s32 *)(pvars + 0x4C) << 7) + 0x30),
                                  (f32 *)(D_L19_001DF800_003CDEC0 + (*(s32 *)(pvars + 0x50) << 7) + 0x30), f - 1.0f);
            } else if (f < 3.0f) {
                func_L19_003CDE10((f32 *)&camera_pos, (f32 *)(D_L19_001DF800_003CDEC0_b + (*(s32 *)(pvars + 0x48) << 7) + 0x30),
                                  (f32 *)(D_L19_001DF800_003CDEC0_b + (*(s32 *)(pvars + 0x4C) << 7) + 0x30),
                                  (f32 *)(D_L19_001DF800_003CDEC0_b + (*(s32 *)(pvars + 0x50) << 7) + 0x30),
                                  (f32 *)(D_L19_001DF800_003CDEC0_b + (*(s32 *)(pvars + 0x50) << 7) + 0x30), f - 2.0f);
            } else {
                camera_pos = *(V_3CDEC0 *)((*(s32 *)(pvars + 0x50) << 7) + (s32)D_L19_001DF800_003CDEC0_b + 0x30);
            }
            f = f * 0.33333334f;
            if (f < 1.0f) {
                vec_sub_ba(&look_at, (void *)((*(s32 *)(pvars + 0x58) << 7) + (s32)D_L19_001DF800_003CDEC0_b + 0x30),
                           (void *)((*(s32 *)(pvars + 0x54) << 7) + (s32)D_L19_001DF800_003CDEC0_b + 0x30));
                func_0038CE20(&look_at, &look_at, f);
                vec_add_ab(&look_at, &look_at, (void *)((*(s32 *)(pvars + 0x54) << 7) + (s32)D_L19_001DF800_003CDEC0_b + 0x30));
            } else {
                look_at = *(V_3CDEC0 *)((*(s32 *)(pvars + 0x58) << 7) + (s32)D_L19_001DF800_003CDEC0_b + 0x30);
            }
            camera_angles.x = 0.0f;
            camera_angles.y = -func_0038D160(func_0038CF38(&camera_pos, &look_at), look_at.z - camera_pos.z);
            camera_angles.z = func_0038D160(look_at.x - camera_pos.x, look_at.y - camera_pos.y);
            angles = &camera_angles;
        }
        func_L01_003EB350(0, &camera_pos);
        func_L01_003EB3C0(0, angles);
        if (*(u16 *)(moby + 0x96) >= 0x12D) {
            func_L01_004F50C8(D_L19_001DF800_003CDEC0_b + (*(s32 *)(pvars + 0x5C) << 7) + 0x30,
                              D_L19_001DF800_003CDEC0_b + (*(s32 *)(pvars + 0x5C) << 7) + 0x70, 0, 0);
            hero = D_001A4BE0;
            *(f32 *)(hero + 0x98) = func_0038D160(look_at.x - *(f32 *)(hero + 0x80), look_at.y - *(f32 *)(hero + 0x84));
            func_L01_003EB5E0(0, 2);
            func_L01_004450F0(moby, 1, -1);
        }
    }
    switch (moby[0x20]) {
    case 5:
        if (*(u16 *)(moby + 0x96) < 10)
            break;
    case 4:
    case 6:
        camera_angles = *(V_3CDEC0 *)((*(s32 *)(pvars + 0x5C) << 7) + (s32)D_L19_001DF800_003CDEC0_b + 0x30);
        camera_angles.z = camera_angles.z + 300.0f;
        func_L01_004F50C8(&camera_angles, D_L19_001DF800_003CDEC0_b + (*(s32 *)(pvars + 0x5C) << 7) + 0x70, 0x74, 0);
        break;
    }
    if (moby[0x20] == 3)
        *(u16 *)(moby + 0x34) = *(u16 *)(moby + 0x34) | 2;
    if (*(u16 *)(moby + 0x96) < 0xFFFF)
        *(u16 *)(moby + 0x96) = *(u16 *)(moby + 0x96) + 1;
}
/* localdecomp:end func_L19_003CDEC0 */

/* localdecomp:start func_L19_003CE990 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3CE990;
extern u8 *D_L19_001DF71C;
extern s32 D_L19_001DF240;
extern s32 func_L01_0044C108(void *);
extern void func_L19_003CEEF8(u8 *);
extern void func_L19_003CF090(u8 *);
extern void func_L19_003CF280(u8 *);
extern s32 func_L01_004561B8(u8 *);
extern void func_003C3938(void *, s32, s32);
extern s32 func_0038CAD0(void *);
extern void func_L01_004450F0(u8 *, s32, s32);
extern void func_003C3A10(u8 *, s32, s32, s32);
extern s32 func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_003C2880(u8 *);
extern u8 *func_L01_00447490(u8 *, s32, s32);
extern void func_003C4A40(void *, void *);
extern f32 func_003824E0(f32, f32);
extern f32 func_00382538(void);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern s32 func_00382498(s32, s32);
extern void func_L01_00463378(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern void func_L01_0044ABD0(void *, void *);
extern void func_L01_00456BD0(void *, s32);

/* Update of what is probably a turret that carries the moby named in pvars+0x114. It tracks with
   that mount while it has health (pvars+0x30); at zero it folds up, smokes, waits pvars+0x10C
   frames and comes back with full health. A hit from class 0x185E destroys it. */
void func_L19_003CE990(u8 *moby) {
    u8 *pvars;
    u8 *hit;
    u8 *pulse;
    u8 *mount_pvars;
    V4_3CE990 velocity;
    V4_3CE990 velocity_end;
    V4_3CE990 smoke_pos;
    f32 angle;
    f32 radius;
    s32 timer;
    s32 fade_in, blend_frames, fade_out;
    s32 start_colour, end_colour;
    V4_3CE990 *velocity_ptr;

    if (func_L01_0044C108(moby + 0x10) == 0)
        return;
    pvars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        func_L19_003CEEF8(moby);
        func_L01_004450F0(moby, 4, -1);
        break;
    case 2:
        if (func_L01_004561B8(moby))
            func_003C3938(moby, 0, 0);
        func_0038CAD0(pvars + 0x10C);
        if (*(s32 *)(pvars + 0x10C) == 0) {
            *(f32 *)(pvars + 0x30) = (f32)*(s16 *)(pvars + 0x34);
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    case 3:
        if (func_L01_004561B8(moby) && moby[0x43] != 1)
            func_003C3A10(moby, 1, 0, 5);
        func_L19_003CF090(moby);
        if (moby[0x60] & 2) {
            func_003C3938(moby, 2, 0);
            func_L01_004450F0(moby, 4, -1);
        }
        break;
    case 4:
        if (func_L01_004561B8(moby))
            func_003C3938(moby, 2, 0);
        func_L19_003CF090(moby);
        break;
    case 1:
        mount_pvars = *(u8 **)((*(s32 *)(pvars + 0x114) << 8) + (s32)D_L19_001DF71C + 0x68);
        if (moby[0x42] == moby[0x43]) {
            if (moby[0x42] != 4 && *(s32 *)(mount_pvars + 0x18) == 0)
                func_003C3A10(moby, 4, 0, 5);
            if (moby[0x42] == moby[0x43] && moby[0x42] == 4 && (moby[0x60] & 2)) {
                func_003C3938(moby, 0, 0);
                func_L01_004450F0(moby, 2, -1);
            }
        }
        break;
    case 5:
        func_L01_003303B8(moby + 0x10, 0, 0, 0x14, 0, 8, 0x28, 4, 1.0f, 2.0f, 0.0f, 0.0f,
            1, 1, 1, 1, 1, 0, 0, 0, 0xFF4020FF, 0xFF6020C0, 0, 0, 0xFF802040, 0, 0xFFF02060, 0xFF4020FF, 0xFF802040, 0);
        func_003C2880(moby);
        return;
    }
    hit = func_L01_00447490(moby, -1, 0);
    pulse = pvars + 0x70;
    if (hit != 0) {
        if (*(u8 **)(hit + 0x20) != D_L19_001DF71C + (*(s32 *)(pvars + 0x114) << 8)) {
            if ((u32)(moby[0x20] - 3) < 2 && D_L19_001DF240 >= *(s32 *)(pvars + 0x118)) {
                pvars[0x77] = 0xFF;
                func_003C4A40(moby, pulse);
                *(f32 *)(pvars + 0x30) = *(f32 *)(pvars + 0x30) - *(f32 *)(hit + 0x2C);
                if (*(f32 *)(pvars + 0x30) <= 0.0f) {
                    *(s32 *)(pvars + 0x10C) = (*(s32 *)(pvars + 0x108) * 5 + 2) / 6;
                    func_L01_004450F0(moby, 1, -1);
                }
                if (*(u16 *)(hit + 0x2A) == 0x185E)
                    func_L01_004450F0(moby, 5, -1);
            }
        }
        moby[0xA8] = 0xFF;
    }
    if (*(f32 *)(pvars + 0x30) <= 0.0f) {
        velocity_ptr = &velocity;
        qzero(&velocity);
        velocity.z = func_003824E0(0.020000001f, 0.030000001f);
        qzero(&velocity_end);
        velocity_end.w = 0.25f;
        velocity.w = 0.15f;
        angle = func_00382538();
        radius = func_003824E0(-0.25f, 0.25f);
        smoke_pos.x = func_0038D098(angle) * radius;
        smoke_pos.y = func_0038D0B0(angle) * radius;
        smoke_pos.z = 0.0f;
        vec_add_ba(&smoke_pos, &smoke_pos, moby + 0x10);
        timer = *(s32 *)(pvars + 0x10C);
        end_colour = ((timer >> 1) << 24) | 0x404040;
        start_colour = timer << 24;
        fade_in = (func_00382498(5, 10) * 5 + 2) / 6;
        blend_frames = (func_00382498(0x3C, 0x78) * 5 + 2) / 6;
        fade_out = (func_00382498(0x1E, 0x3C) * 5 + 2) / 6;
        func_L01_00463378(&smoke_pos, velocity_ptr, &velocity_end, start_colour, end_colour, fade_in, blend_frames, fade_out, -1);
    }
    func_L19_003CF280(moby);
    func_L01_0044ABD0(moby, pulse);
    if (0.0f < *(f32 *)(pvars + 0x30))
        func_L01_00456BD0(moby, 3);
}
/* localdecomp:end func_L19_003CE990 */

/* localdecomp:start func_L19_003CEEF8 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3CEEF8;
extern V4_3CEEF8 D_L19_001E8E60;
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern f32 func_0038CE68(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_003C2F58(void *, s32, void *);
extern void func_L01_0043A430(void *, s32, void *);

/* First-frame setup of the turret: fills its health and pulse settings, snaps it to the ground
   along its up axis, finds where its aim point sits on that axis and hooks the two joint layers
   used for aiming. */
void func_L19_003CEEF8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    V4_3CEEF8 ray_start;
    V4_3CEEF8 ray_end;

    pvars[0x58] = 0xA;
    pvars[0x5A] = 2;
    *(f32 *)(pvars + 0x40) = 0.3f;
    pvars[0x3E] = 3;
    pvars[0x39] = 0;
    pvars[0x3F] = 0;
    pvars[0x64] = 0;
    if (*(s16 *)(pvars + 0x34) == 0) {
        *(s16 *)(pvars + 0x34) = 1;
        *(f32 *)(pvars + 0x30) = 1.0f;
    }
    vec_add_ab(&ray_start, moby + 0x10, moby + 0xE0);
    func_0038CE20(&ray_end, moby + 0xE0, -10.0f);
    vec_add_ab(&ray_end, &ray_end, moby + 0x10);
    if (func_003D3CB0(&ray_start, &ray_end, 0, moby, 0) != 0)
        *(V4_3CEEF8 *)(moby + 0x10) = D_L19_001E8E60;
    *(s32 *)(pvars + 0x118) = 0;
    *(s32 *)(pvars + 0x110) = (*(s32 *)(pvars + 0x110) * 5 + 2) / 6;
    func_003C3938(moby, 2, 0);
    func_003C2F58(moby, 1, pvars + 0x130);
    vec_sub_ba(pvars + 0x130, pvars + 0x130, moby + 0x10);
    func_0038CE20(pvars + 0x130, moby + 0xE0, func_0038CE68(pvars + 0x130, moby + 0xE0));
    vec_add_ba(pvars + 0x130, pvars + 0x130, moby + 0x10);
    func_L01_0043A430(moby, 2, pvars + 0x80);
    func_L01_0043A430(moby, 0, pvars + 0xC0);
}
/* localdecomp:end func_L19_003CEEF8 */

/* localdecomp:start func_L19_003CF090 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3CF090;
typedef struct { u8 pad[0x30]; V4_3CF090 v; u8 pad2[0x40]; } P_3CF090;
extern s32 D_L19_001DF240;
extern P_3CF090 *D_L19_001DF800;
__asm__(".extern D_L19_001DEB30, 4");
extern f32 D_L19_001DEB30;
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D890(void *, void *, void *, f32);
extern f32 func_0038D0B0(f32);
extern void func_003C4098(void *, void *, void *, f32);
extern void func_003C5060(void *, void *, void *, s32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038CED8(void *);
extern void func_0038D750(void *, s32, f32);

/* Aims the turret. The target point either circles (pvars+0x11C set) or sweeps between two
   cuboids, with a period of pvars+0x110 frames; the yaw and pitch joint layers are then turned
   toward it. */
void func_L19_003CF090(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    V4_3CF090 v;
    V4_3CF090 w;
    f32 angle;
    f32 pitch;

    if (*(s32 *)(pvars + 0x11C) != 0) {
        u8 *target = pvars + 0x120;
        angle = (f32)(D_L19_001DF240 % *(s32 *)(pvars + 0x110));
        angle = angle * 6.2831855f;
        angle = angle / (f32)*(s32 *)(pvars + 0x110);
        angle = angle - 3.1415927f;
        func_0038CE20(target, moby + 0xC0, 128.0f);
        func_0038D890(target, target, moby + 0xE0, angle);
        vec_add_ab(pvars + 0x120, pvars + 0x120, pvars + 0x130);
    } else {
        angle = (f32)(D_L19_001DF240 % *(s32 *)(pvars + 0x110)) * 6.2831855f / (f32)*(s32 *)(pvars + 0x110) - 3.1415927f;
        angle = func_0038D0B0(angle);
        v = D_L19_001DF800[*(s32 *)(pvars + 0x100)].v;
        w = D_L19_001DF800[*(s32 *)(pvars + 0x104)].v;
        func_003C4098(pvars + 0x120, &v, &w, angle * 0.5f + 0.5f);
    }
    vec_sub_ba(&v, pvars + 0x120, moby + 0x10);
    func_003C5060(moby, &v, &v, 0);
    angle = func_0038DAB8(func_0038D160(v.x, v.y), D_L19_001DEB30);
    pitch = func_0038D160(func_0038CED8(&v), v.z);
    func_0038D750(pvars + 0x90, 1, -pitch);
    func_0038D750(pvars + 0xD0, 2, angle);
}
/* localdecomp:end func_L19_003CF090 */

/* localdecomp:start func_L19_003CF280 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3CF280;
extern s32 D_L19_001DEB38;
__asm__(".extern D_L19_001DEB38, 4");
extern f32 D_L19_001DEB34;
__asm__(".extern D_L19_001DEB34, 4");
extern void func_003C2EC0(void *, s32, void *);
extern f32 func_0038CF38(void *, void *);
extern void func_L01_00456230(void *, s32);

/* Places the moby named in pvars+0x114 at an offset from joint 1 of the turret, turned to face
   the aim point, and marks the turret triggered while it is in state 4. */
void func_L19_003CF280(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *mount = D_L19_001DF71C + (*(s32 *)(pvars + 0x114) << 8);
    V4_3CF280 joint_matrix[4];
    V4_3CF280 offset;
    u8 *mount_pvars;
    s32 n;

    func_003C2EC0(moby, 1, joint_matrix);
    func_0038CE20(&offset, &joint_matrix[D_L19_001DEB38], D_L19_001DEB34);
    vec_add_ab(mount + 0x10, &offset, &joint_matrix[3]);
    *(f32 *)(mount + 0xF8) = func_0038D160(*(f32 *)(pvars + 0x120) - *(f32 *)(mount + 0x10), *(f32 *)(pvars + 0x124) - *(f32 *)(mount + 0x14));
    *(f32 *)(mount + 0xF4) = -func_0038D160(func_0038CF38(mount + 0x10, pvars + 0x120), *(f32 *)(pvars + 0x128) - *(f32 *)(mount + 0x18));
    *(s32 *)(mount + 0xF0) = 0;
    *(s32 *)(mount + 0x98) = 0;
    mount_pvars = *(u8 **)(mount + 0x68);
    n = *(s32 *)(mount_pvars + 0x2C);
    if (n >= 2)
        n = 1;
    *(s32 *)(mount_pvars + 0x2C) = n;
    func_L01_00456230(moby, moby[0x20] == 4);
}
/* localdecomp:end func_L19_003CF280 */

/* localdecomp:start func_L19_003CF388 */
/* Sets the jagged-curve settings (from pvars+0x300) used to draw the laser beams. */
void func_L19_003CF388(Foo_003CF388 *moby) {
    Bar_003CF388 *curve = moby->f68;

    curve->f300 = 4;
    curve->f304 = 0.33f;
    curve->f308 = 1200.0f;
    curve->f30C = 1500.0f;
    curve->f314 = 5.5f;
    curve->f318 = 0.1f;
    curve->f31C = 0.02f;
    curve->f320 = 0.05f;
    curve->f310 = 3.0f;
    curve->f324 = 3.0f;
    curve->f328 = 5.0f;
    curve->f32C = 0.2f;
    curve->f330 = 1.0f;
    curve->f334 = 0;
    curve->f338 = 0;
}
/* localdecomp:end func_L19_003CF388 */

/* localdecomp:start func_L19_003CF440 */
typedef struct {
    V4_3CF090 pos;
    V4_3CF090 x10;
    s32 x20;
    s32 x24;
    s32 x28;
    s32 x2C;
    u8 pad30[0x80];
} E_3CF440;
typedef struct {
    f32 x0;
    s32 x4;
    s32 x8;
    u8 padC[4];
    s32 x10;
    s32 x14;
    s32 x18;
    s32 x1C;
    s32 x20;
    s32 x24;
    u8 pad28[0x18];
    E_3CF440 e[4];
    s32 x300;
} D_3CF440;
typedef struct { u8 pad[8]; s32 x8; } G_3CF440;
typedef struct { u8 pad[0x18]; u8 *x18; } H_3CF440;
__asm__(".extern D_L19_001DEB3C, 4");
extern f32 D_L19_001DEB3C;
extern G_3CF440 D_00142660;
extern H_3CF440 D_L19_001E8E40;
extern u8 D_001A30B0[];
extern u8 D_001A4C60[];
extern u8 D_L19_001D66F0[8];
extern s32 func_00382468(s32);
extern void func_L19_003CF388(Foo_003CF388 *);
extern void func_L19_003CFB20(u8 *);
extern void func_L01_0040C7A0(void *, void *);
extern void func_L01_004450F0(u8 *, s32, s32);
extern f32 func_0038CF00(void *, void *);
extern f32 func_003824E0(f32, f32);
extern u8 *func_L01_0046B458(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);
extern void func_L01_0040C8A0(void *, void *);
extern void func_L01_00404A10(void *, void *);
extern void func_L19_003CF930(u8 *obj);
extern s32 func_L19_003D0130(s32 a);
extern s32 func_L03_00433C70(void *, void *, void *, s32, s32, s32, s32, f32, f32);
extern void func_0038D308(void *, void *);

/* Update of a rotating laser emitter with up to four beams (pvars+8). It spins at the speed in
   pvars+0, recomputes where each beam ends, damages what the beams cross and lowers their curve
   detail with distance from the hero. */
void func_L19_003CF440(u8 *moby) {
    D_3CF440 *pvars = *(D_3CF440 **)(moby + 0x68);
    E_3CF440 *beam;
    u8 *angles;
    u8 *sound_slot;
    s32 i;
    s32 k;
    s32 beam_index;
    f32 size;
    f32 yaw;

    switch (moby[0x20]) {
    case 0:
        moby[0x31] = 0;
        *(u16 *)(moby + 0x34) |= 1;
        if (pvars->x8 > 4)
            pvars->x8 = 4;
        else if (pvars->x8 <= 0)
            pvars->x8 = 1;
        func_L19_003CF388((Foo_003CF388 *)moby);
        pvars->x4 = (pvars->x1C << 24) | (pvars->x18 << 16) | (pvars->x14 << 8) | pvars->x10;
        if (pvars->x4 <= 0) {
            k = 0xFF;
            k = (k << (func_00382468(3) * 8)) | 0xDD000000;
            pvars->x4 = k;
        }
        func_L19_003CFB20(moby);
        for (i = 0; i < pvars->x8; i++) {
            beam = &pvars->e[i];
            beam->pos = *(V4_3CF090 *)(moby + 0x10);
            beam->x20 = -1;
            beam->x24 = -1;
            beam->x28 = pvars->x4;
            beam->x2C = pvars->x4;
            func_L01_0040C7A0(beam, &pvars->x300);
        }
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (pvars->x20 == -1 || (sound_slot = D_001A30B0 + (pvars->x20 << 7), *(u8 **)(sound_slot + 0xDC) != moby) || sound_slot[0xD0] == 0)
            pvars->x20 = func_003A52A0(0, 4, moby);
        k = 12;
        k -= (s32)(func_0038CF00(moby + 0x10, D_001A4C60) * D_L19_001DEB3C);
        if (k > 12)
            k = 12;
        else if (k < 4)
            k = 4;
        pvars->x300 = k;
        func_L19_003CFB20(moby);
        size = func_003824E0(1.0f, 2.0f);
        func_L01_0046B458(moby + 0x10, 2, size, size, pvars->x4, 0, 0, D_L19_001D66F0, 0.0f, 0);
        for (beam_index = 0; beam_index < pvars->x8; beam_index++) {
            func_L01_0040C8A0(&pvars->e[beam_index], &pvars->x300);
            func_L01_00404A10(func_L19_003CF930, moby);
            if (func_L03_00433C70(moby, moby + 0x10, &pvars->e[beam_index].x10, 0x410001, 0, 1, 0,
                                  (f32)func_L19_003D0130(D_00142660.x8 / 5 + 1), 1.0f) != 0
                && D_L19_001E8E40.x18 != 0 && pvars->x24 <= 0) {
                func_003A52A0(1, 0, moby);
                pvars->x24 = 0x11;
            }
        }
        angles = moby + 0xF0;
        yaw = *(f32 *)(moby + 0xF4);
        *(f32 *)(moby + 0xF4) = func_0038DAB8(yaw, pvars->x0 * 0.0200000014f);
        func_0038D308(moby + 0xC0, angles);
        break;
    }
}
/* localdecomp:end func_L19_003CF440 */

/* localdecomp:start func_L19_003CF7B8 */
typedef int u128_t __attribute__((mode(TI)));
extern s32 func_0038DC20(void *, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382468(s32);
extern u8 D_L19_001D66F0[8];
extern u8 *func_L01_0046B458(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);

/* If the point is in view, spawns a sparkle there with a random size between min_size and
   max_size, and a second, smaller-starting one spinning the other way when second_life and
   second_colour are non-zero. */
void func_L19_003CF7B8(void *pos, s32 life, s32 colour, s32 second_life, s32 second_colour, f32 min_size, f32 max_size) {
    u128_t points[2];
    f32 size;
    f32 z;
    s32 spin;
    s32 r;
    points[0] = *(u128_t *)pos;
    points[1] = *(u128_t *)pos;
    ((f32 *)&points[1])[3] = 0.1f;
    if (func_0038DC20(&points[1], 32.0f) > 0) {
        size = func_003824E0(min_size, max_size);
        spin = func_00382468(2);
        z = 0.0f;
        if (spin == 0)
            spin--;
        func_L01_0046B458((u8 *)&points[0], (life * 5 + 2) / 6, size * 0.3f, size, colour, 0, spin, D_L19_001D66F0, z, 0);
        if (second_life != 0 && second_colour != 0) {
            func_L01_0046B458((u8 *)&points[0], (second_life * 5 + 2) / 6, size * 0.04f, size * 0.4f, second_colour, 1, -spin, D_L19_001D66F0, z, 0);
        }
    }
}
/* localdecomp:end func_L19_003CF7B8 */

/* localdecomp:start func_L19_003CF930 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3CF930;
typedef struct { u8 pad[0x10]; V4_3CF930 pos; u8 pad2[0x90]; } E_3CF930;
typedef struct { u8 pad[4]; s32 x4; s32 x8; u8 pad2[0x34]; E_3CF930 e[4]; u8 pad3[0x300 - 0x40 - 4 * 0xB0]; u8 x300[4]; } D_3CF930;
extern u8 D_001A4C60[];
extern f32 func_0038CF00(void *, void *);
extern s32 func_0038DC20(void *, f32);
extern void func_L01_0040C948(void *, void *);
extern s32 func_00382468(s32);
extern void func_L19_003CF7B8(void *, s32, s32, s32, s32, f32, f32);

/* Draw callback of the rotating laser: draws each beam when its end or the emitter is in view
   and throws sparks at its far end, less often the farther the hero is. */
void func_L19_003CF930(u8 *moby) {
    D_3CF930 *pvars = *(D_3CF930 **)(moby + 0x68);
    V4_3CF930 center;
    V4_3CF930 end;
    V4_3CF930 spark_pos;
    f32 hero_distance;
    s32 i;
    s32 life;
    s32 spark_rarity;
    V4_3CF930 *end_ptr;

    center = *(V4_3CF930 *)(moby + 0x10);
    center.w = 0.05f;
    hero_distance = func_0038CF00(moby + 0x10, D_001A4C60);
    for (i = 0; i < pvars->x8; i++) {
        end_ptr = (V4_3CF930 *)((u8 *)pvars + 0x50 + i * 0xB0);
        end = *end_ptr;
        end.w = 1.0f;
        if (func_0038DC20(&end, 64.0f) >= 0 || func_0038DC20(&center, 64.0f) >= 0)
            func_L01_0040C948((u8 *)end_ptr - 0x10, pvars->x300);
        life = 0xF;
        spark_rarity = 1;
        /* Every distance of 10 or more takes this branch, so the three below it never run. */
        if (hero_distance >= 10.0f) {
            life = 0xA;
            spark_rarity = 2;
        } else if (hero_distance >= 20.0f) {
            life = 5;
            spark_rarity = 3;
        } else if (hero_distance >= 30.0f) {
            life = 1;
            spark_rarity = 4;
        } else if (hero_distance > 35.0f) {
            spark_rarity = 0;
        }
        if (spark_rarity == 1 || (spark_rarity > 0 && func_00382468(spark_rarity) == 0)) {
            spark_pos = pvars->e[i].pos;
            func_L19_003CF7B8(&spark_pos, (life * 5 + 2) / 6, pvars->x4, (life * 5 + 2) / 6, -1, 0.5f, 1.0f);
        }
    }
}
/* localdecomp:end func_L19_003CF930 */

/* localdecomp:start func_L19_003CFB20 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3CFB20;
typedef struct { u8 pad[0x10]; V4_3CFB20 pos; u8 pad2[0x90]; } E_3CFB20;
typedef struct { u8 pad[8]; s32 x8; f32 xC; u8 pad2[0x30]; E_3CFB20 e[4]; } D_3CFB20;
extern void func_0038D308(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);

/* Computes the end of each laser beam: 10 units from the moby, each beam turned pvars+0xC
   degrees further than the last, cut short where it hits the world. The moby's angles are
   restored afterwards. */
void func_L19_003CFB20(u8 *moby) {
    V4_3CFB20 old_angles;
    V4_3CFB20 end;
    D_3CFB20 *pvars;
    s32 i;

    old_angles = *(V4_3CFB20 *)(moby + 0xF0);
    pvars = *(D_3CFB20 **)(moby + 0x68);
    for (i = 0; i < pvars->x8; i++) {
        *(f32 *)(moby + 0xF4) = func_0038DAB8(*(f32 *)(moby + 0xF4), pvars->xC * 0.017453292f);
        func_0038D308(moby + 0xC0, moby + 0xF0);
        end = *(V4_3CFB20 *)(moby + 0xC0);
        func_0038CF68(&end, &end, 10.0f);
        vec_add_ab(&end, &end, moby + 0x10);
        if (func_003D3CB0(moby + 0x10, &end, 2, moby, 0) != 0)
            end = *(V4_3CFB20 *)&D_L19_001E8E60;
        pvars->e[i].pos = end;
    }
    *(V4_3CFB20 *)(moby + 0xF0) = old_angles;
    func_0038D308(moby + 0xC0, moby + 0xF0);
}
/* localdecomp:end func_L19_003CFB20 */
