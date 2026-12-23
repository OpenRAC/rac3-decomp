#include "common.h"

typedef unsigned int DebrisQuad __attribute__((mode(TI)));
typedef union { DebrisQuad q; float f[4]; } DebrisVector;

/* localdecomp:start func_L09_003CBEC0 */
#include "vu0.h"
extern void func_00382580(void *, f32, f32);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_003D8E60(void *, void *, s32, s32, s32, s32, void *, s32, f32, f32, f32);
extern u8 *func_L01_00475C60(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern void func_L01_003303B8(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern u8 D_L09_00220018[];
__asm__(".extern D_L09_00220018, 16");

/* Spawns one explosion burst at a point: flames, sometimes a full explosion (one chance in cnt),
   and count pairs of spinning sprites, all scaled by size. */
void func_L09_003CBEC0(f32 size, u8 *position, s32 count, u8 *flame_size, s32 explosion_odds) {
    u8 velocity[0x10];
    u8 *particle;
    s32 spin;
    f32 f22, f21, f20, f23, t;
    s32 v;

    func_00382580(velocity, 0.020000001f, 0.040000003f);
    func_L01_003D8E60(position, velocity, 60, 7, 5, count, flame_size, 0, -1e+05f, size * 3.5f, -5.0f);
    if (explosion_odds > 0) {
        if (func_00382468(explosion_odds) == 0) {
            func_L01_003303B8(position, size, 0, 2, 2, 2, 1, 2, 1, 0.0f, 0.0f, 0.0f,
                0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        }
    }
    if (count > 0) {
        u8 *table = D_L09_00220018;
        explosion_odds = count;
        v = 0xF2;
        do {
            func_00382580(velocity, 0.040000003f, 0.080000006f);
            spin = func_00382498(-2, 2);
            f22 = size * 3.0f;
            t = func_003824E0(-6.0f, -10.0f);
            f23 = f22 * 2.1e+05f;
            particle = func_L01_00475C60(position, velocity, 50, spin, 0x7F407FFF, 0x407FFF, f23, f23, t, 0);
            if (particle != 0) {
                particle[9] = (u8)v;
                particle[2] = ((u8 *)*(u8 **)(table + 0x184))[3];
            }
            func_0038CE20(velocity, velocity, 2.0f);
            *(f32 *)(velocity + 8) = fabs_asm(*(f32 *)(velocity + 8));
            spin = func_00382498(-2, 2);
            f21 = (f22 * 0.4f) * 2.1e+05f;
            f20 = (f22 * 0.04f) * 2.1e+05f;
            t = func_003824E0(24.0f, 4e+01f);
            particle = func_L01_00475C60(position, velocity, 50, spin, 0x7F0048FF, 0x48FF, f21, f20, t, 0);
            if (particle != 0) {
                particle[9] = (u8)v;
                particle[2] = ((u8 *)*(u8 **)(table + 0x184))[3];
            }
            explosion_odds--;
        } while (explosion_odds != 0);
    }
}
/* localdecomp:end func_L09_003CBEC0 */

/* localdecomp:start func_L09_003CC1F0 */
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
extern s32 func_0038DC20(void *, f32);
extern void func_00382580(void *, f32, f32);
extern void func_L09_003CBEC0(f32, u8 *, s32, u8 *, s32);
extern s32 func_L01_004AAC98(s32, s32, u8 *, s32);

/* If the point is in view, spawns two explosion bursts at random offsets around a spot near the
   moby and plays a sound. */
void func_L09_003CC1F0(u8 *moby, s32 count, f32 height, f32 spread, f32 burst_spread, f32 size, s32 flame_size, s32 explosion_odds) {
    vu0_v4 sphere;
    vu0_v4 center;
    vu0_v4 burst_point;
    s32 i;
    s32 j;
    f32 radius;
    *(u128_t *)&sphere = *(u128_t *)(moby + 0x10);
    sphere.w = size + size;
    i = flame_size == 0x1FF ? 0xFF : (s32)(f32)flame_size;
    radius = i < 0x81 ? 128.0f : (f32)i;
    if (func_0038DC20(&sphere, radius) >= 0) {
        func_00382580(&center, spread * 0.8f, spread * 1.2f);
        center.z += height;
        vec_add_ba(&center, &center, moby + 0x10);
        j = 1;
        do {
            func_00382580(&burst_point, burst_spread * 0.75f, burst_spread * 1.25f);
            j--;
            vec_add_ab(&burst_point, &center, &burst_point);
            func_L09_003CBEC0(size * 0.75f, (u8 *)&burst_point, count, (u8 *)i, explosion_odds);
        } while (j >= 0);
        if (moby[0x20] != 4) {
            func_L01_004AAC98(1, 0x10, moby, 0x1AEE);
        }
    }
}
/* localdecomp:end func_L09_003CC1F0 */

/* localdecomp:start func_L09_003CC3A0 */
/* from the NTSC-U draft of its twin func_L09_003CA908 */
typedef int V4_003CC3A0 __attribute__((mode(TI)));
extern s32 func_L01_0044C108(void *);
extern s32 func_L01_004561B8(void *);
extern s32 func_L01_004561E0(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L09_003C6C38(void *);
extern void func_L09_005164C0(s32, s32);
extern s32 func_0038CB00(void *);
extern s32 func_0038CAD0(void *);
extern void func_L01_003EC9E0(void *);
extern void func_L09_003CC1F0(u8 *, s32, f32, f32, f32, f32, s32, s32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern void func_L01_00451FE0(void *, s32, u8 *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern u8 *func_L01_00452460(void *, s32, s32);
extern void func_003A52A0(s32, s32, void *);
extern s32 func_L01_0041A4F0(void);
extern void func_L01_003303B8(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L09_00405450(void *);
extern void func_L09_003175A0(void *, s32, s32, s32);
extern void func_003C2F58(void *, s32, void *);
extern f32 func_0038D160(f32, f32);
extern float func_0038D098(float);
extern float func_0038D0B0(float);
extern void func_L09_00350968(void *, void *, void *, f32, s32);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern void func_L01_00448890(void *, void *, f32, f32, f32, f32, s32);
extern void func_L01_004AA760(s32, void *);
extern s32 D_001D545C, D_001D545C_sda;
extern u8 D_001BBC40[], D_L09_001D66B0[8];
typedef struct { u8 a[0x1DC]; s16 timer; u8 b[0x1802]; void *obj; } Hero_003CC3A0;
extern Hero_003CC3A0 D_001A4BE0;
typedef struct { u8 a[0x20]; f32 x; s32 b, c, d; } Effect_003CC3A0;
extern Effect_003CC3A0 D_L09_001E2B80;
extern s16 D_001A4DBC[];
extern u8 D_0014275B[];
extern f32 D_L09_001DA9F0, D_L09_002F1D50[];
extern u8 *D_L09_001E009C;
__asm__(".extern D_001D545C, 16");
__asm__(".extern D_001D545C_sda, 4");
__asm__(".extern D_L09_001DA9F0, 4");
__asm__(".extern D_001A4BE0, 16");
__asm__(".extern D_L09_001E2B80, 16");

/* Update of a large object that turns between random headings and fires shots until it is
   triggered, then plays a camera flythrough and blows up in stages, throwing debris. It stays
   hidden once its progress flag is set. */
void func_L09_003CC3A0(u8 *moby) {
    u8 position[16] __attribute__((aligned(16)));
    u8 velocity[16] __attribute__((aligned(16)));
    u8 *pvars;
    s32 still_firing;
    f32 t;
    if (!func_L01_0044C108(moby + 0x10)) return;
    still_firing = 1;
    pvars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        moby[0x30] = 255;
        if (!func_L01_004561B8(moby)) {
            if (D_001BBC40[moby[0xB0] + (D_001D545C << 4)] & 0x80) {
                *(u16 *)(moby + 0x34) |= 0x41;
                func_L01_004450F0(moby, 6, -1);
            } else func_L01_004450F0(moby, 1, -1);
        } else *(f32 *)(pvars + 0x10) = *(f32 *)(moby + 0xF8);
        return;
    case 2:
        if (func_L01_004561B8(moby)) {
            *(s16 *)(pvars + 8) = 50;
            if (D_001A4BE0.obj) func_L09_003C6C38(D_001A4BE0.obj);
            D_001A4BE0.timer = 50;
            func_L09_005164C0(116, 1);
        }
        if (func_0038CB00(pvars + 8)) {
            func_L01_003EC9E0(*(void **)pvars);
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    case 3: {
        f32 y;
        s32 n;
        if (func_L01_004561B8(moby)) {
            *(s16 *)(pvars + 8) = 120;
            D_001A4DBC[0] = 120;
        }
        if (*(s16 *)(pvars + 8) % 20 == 0) func_L09_003CC1F0(moby, 10, 7.0f, 2.0f, 4.0f, 1.0f, 128, 2);
        if (func_0038CB00(pvars + 8)) {
            D_L09_001E2B80.c = 37;
            D_L09_001E2B80.x = 0.8f;
            D_L09_001E2B80.d = 0;
            *(u16 *)(moby + 0x34) |= 0x41;
            *(s32 *)(moby + 0x98) = 0;
            y = func_003824E0(10, 20);
            n = func_00382498(90, 150);
            func_L01_00451FE0(moby, 0x1FFF, D_L09_001D66B0, 2.0f, 3.0f, 5.0f, 7.0f, 255, 6.0f, y, n, 0, 0, 35, 1.0f, 1.0f, 0, 3);
            func_L01_00452460(moby, 0x1EF4, 0);
            func_003A52A0(0, 16, moby);
            func_003A52A0(3, 16, moby);
            *(s16 *)(pvars + 8) = 130;
            D_001A4DBC[0] = 180;
            moby[0xBC] = 0;
            *(V4_003CC3A0 *)position = *(V4_003CC3A0 *)(moby + 0x10);
            *(f32 *)(position + 8) += 7;
            if (func_L01_0041A4F0()) {
                s32 index = D_001D545C_sda;
                if (index != 7 || !D_0014275B[0]) t = D_L09_002F1D50[index] * 30;
                else t = D_L09_001DA9F0 * 30;
            } else t = 30;
            func_L01_003303B8(position, 8, 0, 30, 20, 20, 20, 15, 4, 0, t, 15, 0, 1, 1, 1, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            still_firing = 0;
            func_L01_004450F0(moby, 4, -1);
        }
        break;
    }
    case 4:
        if (moby[0xBC] == 0) {
            if (*(s16 *)(pvars + 8) % 3 == 0) func_L09_003CC1F0(moby, 10, 10.0f, 4.0f, 4.0f, 1.0f, 128, 2);
            if (func_0038CB00(pvars + 8)) {
                *(s16 *)(pvars + 8) = 50;
                moby[0xBC] = 1;
            }
        } else if (moby[0xBC] == 1) {
            if (func_0038CB00(pvars + 8)) func_L01_004450F0(moby, 5, -1);
        }
        still_firing = 0;
        break;
    case 5:
        D_001A4DBC[0] = 30;
        func_L09_005164C0(0, 1);
        if (*(s32 *)(pvars + 4) != -1) {
            func_L09_00405450(*(void **)pvars);
            func_L09_003175A0(D_L09_001E009C + (*(s32 *)(pvars + 4) << 8), *(s32 *)(pvars + 12), moby[0xB0], *(s32 *)(pvars + 0x20));
        }
        still_firing = 0;
        func_L01_004450F0(moby, 6, -1);
        break;
    case 6:
        *(u16 *)(moby + 0x34) |= 2;
        still_firing = 0;
        break;
    }
    if (still_firing) {
        if (func_0038CB00(pvars + 10)) {
            f32 x, z;
            *(s16 *)(pvars + 10) = (func_00382498(45, 80) * 5 + 2) / 6;
            func_003C2F58(moby, 0, position);
            x = func_0038D098(func_0038D160(*(f32 *)position - *(f32 *)(moby + 16), *(f32 *)(position + 4) - *(f32 *)(moby + 20)));
            x *= func_003824E0(62, 66) * 0.020000001f;
            *(f32 *)velocity = x;
            z = func_0038D0B0(func_0038D160(*(f32 *)position - *(f32 *)(moby + 16), *(f32 *)(position + 4) - *(f32 *)(moby + 20)));
            z *= func_003824E0(62, 66) * 0.020000001f;
            *(f32 *)(velocity + 4) = z;
            *(s32 *)(velocity + 8) = 0;
            func_003A52A0(1, 0, moby);
            func_L09_00350968(moby, velocity, position, 0, 0);
        }
        if (func_0038CAD0(pvars + 0x1C)) {
            *(s32 *)(pvars + 0x1C) = (s32)(func_00382498(5, 10) * 50.0f);
            *(f32 *)(pvars + 0x14) = func_0038DAB8(*(f32 *)(pvars + 0x10), func_L01_00443A18(10, 40) * 0.0174532924f);
        }
        func_L01_00448890(moby + 0xF8, pvars + 0x18, *(f32 *)(pvars + 0x14), 0.000400000019f, 0.000400000019f, 0.100000009f, 0);
        if (func_0038DBA0(*(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0x14)) > 0.0349065848f) {
            if (func_L01_004561E0(moby)) func_003A52A0(2, 4, moby);
        } else {
            moby[0xBE] &= 0xFD;
            func_L01_004AA760(2, moby);
        }
    } else func_L01_004AA760(2, moby);
}
/* localdecomp:end func_L09_003CC3A0 */

/* localdecomp:start func_L09_003CCB28 */
void func_L01_00445130(s32, s32, s32);
/* Triggers the moby: stores the given value in its pvars and switches it to state 2 if it is not
   already there. */
void func_L09_003CCB28(void *moby, s32 value) {
    *(s32 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x20) = value;
    func_L01_00445130((s32) moby, 2, -1);
}
/* localdecomp:end func_L09_003CCB28 */

/* localdecomp:start func_L09_003CCB50 */
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_L09_003CCC00(void *, s32, f32, f32, f32, f32);
extern void func_003C2880(void *);
/* Update of a breakable object: in state 1 waits for a hit of the right kind, in state 2 bursts
   into pieces and deletes itself. */
void func_L09_003CCB50(u8 *moby) {
    switch (moby[0x20]) {
    case 0:
        break;
    case 1:
        if (func_L01_00447490(moby, 0x8010000, 0) != 0) {
            func_L01_004450F0(moby, 2, -1);
        }
        moby[0xA8] = 0xFF;
        break;
    case 2:
        func_L09_003CCC00(moby, 0x3C, 0.4f, 10.0f, 10.0f, 0.100000009f);
        func_003C2880(moby);
        break;
    }
}
/* localdecomp:end func_L09_003CCB50 */

/* localdecomp:start func_L09_003CCC00 */
extern float func_0038D098(float);
extern float func_0038D0B0(float);
extern void func_0038CF68(void *, void *, float);
extern void func_L02_00429840(void *, void *, f32, s32, s32, void *, f32, f32, f32, s32, void *, s32);

/* Throws count glinting pieces from random points on a circle around the moby, between the two
   heights, flying outwards at about the given speed. */
void func_L09_003CCC00(void *moby, s32 count, f32 min_height, f32 max_height, f32 radius, f32 speed)
{
    DebrisVector position;
    DebrisVector velocity;
    float angle;
    position.q = 0;
    velocity.q = 0;
    if (count > 0) {
        int remaining = count;
        do {
            angle = func_003824E0(-3.1415927f, 3.1415927f);
            position.f[0] = radius * func_0038D098(angle);
            position.f[1] = radius * func_0038D0B0(angle);
            position.f[2] = func_003824E0(0.0f, 1.0f);
            func_0038CF68(&velocity, &position, func_003824E0(speed * 0.75f, speed * 1.25f));
            position.f[2] = func_003824E0(min_height, max_height);
            vec_add_ab(&position, (u8 *)moby + 0x10, &position);
            func_L02_00429840(moby, &position, 0.0f, 1, 1, &velocity, 0.0f, 1.0f, 3.5f, 0x80402000, 0, 0xB4);
        } while (--remaining);
    }
}
/* localdecomp:end func_L09_003CCC00 */
