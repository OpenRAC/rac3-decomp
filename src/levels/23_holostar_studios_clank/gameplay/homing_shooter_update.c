#include "common.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    f32 m[4][4];
    s32 c40, c44, c48, c4C;
    s32 x50, x54, x58;
    f32 x5C, x60;
    s32 x64;
    f32 x68, x6C;
    long x70, x78, x80, x88;
    V4 r[4];
} S_3ABB50;
typedef struct { s32 cooldown; f32 yaw_speed; u8 pad8[8]; u128_t home_position; } Vars_3AB2F0;

/* localdecomp:start func_L23_003AAA58 */
#include "vu0.h"
#include "structs/hero.h"
extern struct Hero D_001A4BE0;
extern f32 func_L01_0040E570(void *, void *);
extern void func_L01_004450F0(void *, s32, s32);
void func_L23_003AAD58(u8 *self);
void func_L23_003AAED8(u8 *a0);
void func_L23_003AAF58(u8 *self);
void func_L23_003AB058(u8 *a0);
extern s32 D_L23_001DEC40;
__asm__(".extern D_L23_001DEC40, 16");
extern struct Moby *D_L23_001E8798[];
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_L01_0045A9F0();
extern f32 func_0038D160(f32, f32);
extern void func_L01_00448890(void *a0, f32 f12, f32 f13, f32 f14, f32 f15, void *a1, s32 a2);
extern f32 func_0038DBA0(f32, f32);
extern s32 func_L01_004561B8(u8 *);
extern void func_L01_004048D0(void *, u8 *);
extern s32 func_0038CAD0(void *);
void func_L23_003AB140(u8 *self);

/* Update of a stationary enemy that fires homing shots: it waits until it has a clear line to
   the hero, turns to face him, fires, and pauses before aiming again. When it is destroyed it
   only queues its mark on the ground. */
void func_L23_003AAA58(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    V4 eye;
    f32 direction;
    u8 *position;

    if (moby[0x20] != 4)
        func_L23_003AAD58(moby);
    switch (moby[0x20]) {
    case 0:
        func_L23_003AAED8(moby);
        break;
    case 1:
        if ((D_L23_001DEC40 & 0xF) == (((s32)moby >> 8) & 0xF) &&
            func_L01_0040E570(moby + 0x10, &D_001A4BE0.pos) < 800.0f) {
            eye = *(V4 *)(moby + 0x10);
            eye.z += 1.5f;
            if (func_003D3CB0(&eye, &D_001A4BE0.pickup_point, 0, moby, 0) == 0 || D_L23_001E8798[0] == D_001A4BE0.hero_moby)
                func_L01_004450F0(moby, 2, -1);
        }
        func_L01_0045A9F0(moby);
        break;
    case 2:
        direction = func_0038D160(D_001A4BE0.pos.x - *(f32 *)(moby + 0x10), D_001A4BE0.pos.y - *(f32 *)(moby + 0x14));
        func_L01_00448890(moby + 0xF8, direction, 0.0025132743f, 0.0025132743f, 0.12566371f, pvars + 4, 0);
        *(u128_t *)(moby + 0x10) = *(u128_t *)(pvars + 0x10);
        if (func_L01_0040E570(moby + 0x10, &D_001A4BE0.pos) > 800.0f)
            func_L01_004450F0(moby, 1, -1);
        if (func_0038DBA0(*(f32 *)(moby + 0xF8), direction) < 0.08726646f) {
            if (fabs_asm(*(f32 *)(pvars + 4)) < 0.00087266468f) {
                *(f32 *)(pvars + 4) = 0.0f;
                func_L01_004450F0(moby, 3, -1);
            }
        }
        break;
    case 3:
        if (func_L01_004561B8(moby) != 0)
            func_L23_003AAF58(moby);
        position = moby + 0x10;
        *(u128_t *)position = *(u128_t *)(pvars + 0x10);
        if (*(s32 *)pvars <= 0) {
            if (func_003D3CB0(position, D_001A4BE0.pad_A0 + 0x30, 0, moby, 0) != 0 && D_L23_001E8798[0] != D_001A4BE0.hero_moby)
                func_L01_004450F0(moby, 1, -1);
            else
                func_L01_004450F0(moby, 2, -1);
        }
        break;
    case 4:
        if (func_L01_004561B8(moby) != 0) {
            func_L23_003AB058(moby);
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) |= 0x41;
        }
        func_L01_004048D0(func_L23_003AB140, moby);
        return;
    }
    /* +0x96 counts the moby's age; the timer at pvars+0 is the pause between shots. */
    *(u16 *)(moby + 0x96) += 1;
    func_0038CAD0(pvars);
}
/* localdecomp:end func_L23_003AAA58 */

/* localdecomp:start func_L23_003AAD58 */
#include "vu0.h"
#include "structs/hero.h"
extern u8 D_L23_001E1A40[];
extern struct Hero D_001A4BE0;
extern u8 *D_L23_001DE2D0;
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(void *);
extern void func_L01_00456BD0(void *, s32);
extern f32 func_L01_0040E570(void *, void *);
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);

/* Damage and proximity check of the homing shooter: it is destroyed when the hero or the moby in
   D_L23_001DE2D0 comes within 4 units at about its height, or when hits use up its health at
   pvars+8. */
void func_L23_003AAD58(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *hit;

    if (moby[0x31] != 0 && func_L01_0040E548(D_L23_001E1A40, moby + 0x10) < 1024.0f) {
        func_L01_004472C0(moby);
        moby[0x6F] = 0x1E;
    }
    if (moby[0x20] == 0)
        return;
    func_L01_00456BD0(moby, 3);
    if ((fabs_asm(*(f32 *)(moby + 0x18) - D_001A4BE0.pos.z) < 1.0f &&
         func_L01_0040E570(moby + 0x10, &D_001A4BE0.pos) < 16.0f) ||
        (fabs_asm(*(f32 *)(moby + 0x18) - *(f32 *)(D_L23_001DE2D0 + 0x18)) < 1.0f &&
         func_L01_0040E570(moby + 0x10, D_L23_001DE2D0 + 0x10) < 16.0f)) {
        func_L01_004450F0(moby, 4, -1);
    }
    hit = (u8 *)func_L01_00447490(moby, -1, 0);
    if (hit != 0) {
        *(f32 *)(pvars + 8) -= *(f32 *)(hit + 0x2C);
        if (*(f32 *)(pvars + 8) <= 0.0f)
            func_L01_004450F0(moby, 4, -1);
    }
}
/* localdecomp:end func_L23_003AAD58 */

/* localdecomp:start func_L23_003AAED8 */
extern f32 func_003C3D30(void *, s32, s32, f32);
extern void func_L01_004450F0(void *, s32, s32);

/* Sets up the homing shooter: drops it to the ground, gives it 40 health, clears its timers,
   saves its position and moves to state 1. */
void func_L23_003AAED8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    *(u16 *)(moby + 0x34) |= 0x10;
    *(f32 *)(moby + 0x18) = func_003C3D30(moby + 0x10, 0, 0, 0.5f);
    *(f32 *)(pvars + 8) = 40.0f;
    *(s32 *)(pvars + 0) = 0;
    *(s32 *)(pvars + 4) = 0;
    *(u128_t *)(pvars + 0x10) = *(u128_t *)(moby + 0x10);
    func_L01_004450F0(moby, 1, -1);
}
/* localdecomp:end func_L23_003AAED8 */

/* localdecomp:start func_L23_003AAF58 */
#include "vu0.h"
__asm__(".extern D_L23_001DE1D0, 4");
extern s32 D_L23_001DE1D0;
extern s32 D_001A71A0[];
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CF68(void *, void *, f32);
extern void *func_L23_003B0978(void *, void *, void *, s32, s32, s32);

/* Fires a homing projectile at the hero from just above the shooter, along its yaw, and starts
   the pause before the next shot. */
void func_L23_003AAF58(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    V4 position, velocity;

    position.x = func_0038D098(*(f32 *)(moby + 0xF8)) * 0.1f;
    position.y = func_0038D0B0(*(f32 *)(moby + 0xF8)) * 0.1f;
    position.z = 1.0f;
    vec_add_ba(&position, &position, moby + 0x10);
    velocity.x = func_0038D098(*(f32 *)(moby + 0xF8)) * 0.5f;
    velocity.y = func_0038D0B0(*(f32 *)(moby + 0xF8)) * 0.5f;
    velocity.z = 0.5f;
    func_0038CF68(&velocity, &velocity, 0.40000004f);
    func_L23_003B0978(moby, &position, &velocity, D_001A71A0[0], 0x96, 1);
    *(s32 *)pvars = D_L23_001DE1D0;
}
/* localdecomp:end func_L23_003AAF58 */

/* localdecomp:start func_L23_003AB058 */
extern s32 func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_003A52A0(s32, s32, void *);

/* Spawns the shooter's destruction explosion and plays its sound 0. */
void func_L23_003AB058(u8 *moby) {
    func_L01_003303B8(moby + 16, 1, 4, 20, 2, 10, 20, 4, 2.0f, 0.0f, 0.0f, 0.0f,
                      1, 1, 1, 1, 1, 0, 0, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 1);
    func_003A52A0(0, 0, moby);
}
/* localdecomp:end func_L23_003AB058 */

/* localdecomp:start func_L23_003AB140 */
#include "vu0.h"
extern f32 func_L01_0040E570(void *, void *);
extern s32 func_0038DBD8(s32, s32, f32);
extern long func_00389598(s32);
extern void func_0038D570(void *, void *);
extern void func_003D2DA0(S_3ABB50 *, V4 *, s32);
extern u8 D_L23_001E1A40[];
extern s32 D_L23_001DE1D8[2];
extern f32 D_L23_001DE1D4;
__asm__(".extern D_L23_001DE1D8, 8");
__asm__(".extern D_L23_001DE1D4, 4");

/* Draw callback: draws a flat quad at the destroyed shooter's position, turned with it and
   fading out between 32 and 40 units from the camera. Probably a scorch mark. */
void func_L23_003AB140(u8 *moby)
{
    S_3ABB50 quad;
    f32 distance_sq;
    s32 color;

    distance_sq = func_L01_0040E570(moby + 0x10, D_L23_001E1A40);
    if (distance_sq > 1600.0f) {
        return;
    }
    if (distance_sq > 1024.0f) {
        color = func_0038DBD8(0x50000000, 0, (distance_sq - 1024.0f) / 576.0f);
        quad.c4C = color;
        quad.c48 = color;
        quad.c44 = color;
        quad.c40 = color;
    } else {
        quad.c4C = 0x50000000;
        quad.c48 = 0x50000000;
        quad.c44 = 0x50000000;
        quad.c40 = 0x50000000;
    }
    quad.x78 = func_00389598(D_L23_001DE1D8[((s32)moby >> 8) % 2]);
    qzero(quad.m[0]);
    qzero(quad.m[1]);
    qzero(quad.m[2]);
    qzero(quad.m[3]);
    quad.m[0][0] = -D_L23_001DE1D4;
    quad.m[1][1] = D_L23_001DE1D4;
    quad.x80 = 0xFF9000000379L;
    quad.x70 = 5;
    quad.m[2][1] = -D_L23_001DE1D4;
    quad.m[3][0] = D_L23_001DE1D4;
    quad.x88 = 0x8000000044L;
    quad.x50 = 0;
    quad.x54 = 0;
    quad.x58 = 0;
    quad.x5C = 1.0f;
    quad.x60 = 1.0f;
    quad.x64 = 0;
    quad.x68 = 1.0f;
    quad.x6C = 1.0f;
    quad.m[0][3] = 1.0f;
    quad.m[1][3] = 1.0f;
    quad.m[2][3] = 1.0f;
    quad.m[3][3] = 1.0f;
    func_0038D570(quad.r, moby + 0xC0);
    quad.r[3] = *(V4 *)(moby + 0x10);
    quad.r[3].w = 1.0f;
    quad.r[3].z += 0.02f;
    func_003D2DA0(&quad, quad.r, 0);
}
/* localdecomp:end func_L23_003AB140 */

/* localdecomp:start func_L23_003AB2F0 */
/* 55 diff: only real difference is case 3's bgtzl (ours) vs bgtz + fallthrough delay slot (retail); everything else is the resulting branch-offset shift */
#include "vu0.h"
#include "structs/hero.h"
extern struct Hero D_001A4BE0;
extern s32 D_L23_001DEC40;
__asm__(".extern D_L23_001DEC40, 16");
extern struct Moby *D_L23_001E8798[];
extern f32 func_L01_0040E570(void *, void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern f32 func_0038D160(f32, f32);
extern void func_L01_00448890(void *a0, f32 f12, f32 f13, f32 f14, f32 f15, void *a1, s32 a2);
extern f32 func_0038DBA0(f32, f32);
extern s32 func_L01_004561B8(u8 *);
extern void func_L01_004048D0(void *, u8 *);
extern s32 func_0038CAD0(void *);
void func_L23_003AB5F0(u8 *self);
void func_L23_003AB770(u8 *self);
void func_L23_003AB7F0(u8 *self);
void func_L23_003ABA68(u8 *self);
void func_L23_003ABB50(u8 *self);

/* Update of a second kind of stationary enemy, the same as func_L23_003AAA58 except that it
   holds its saved position while idle and fires shots that do not home. */
void func_L23_003AB2F0(u8 *moby)
{
    Vars_3AB2F0 *pvars = *(Vars_3AB2F0 **)(moby + 0x68);
    V4 eye;
    u8 *position;
    f32 direction;

    if (moby[0x20] != 4)
        func_L23_003AB5F0(moby);
    switch (moby[0x20]) {
    case 0:
        func_L23_003AB770(moby);
        break;
    case 1:
        if ((D_L23_001DEC40 & 0xF) == (((s32)moby >> 8) & 0xF)) {
            if (func_L01_0040E570(moby + 0x10, &D_001A4BE0.pos) < 800.0f) {
                eye = *(V4 *)(moby + 0x10);
                eye.z += 1.5f;
                if (func_003D3CB0(&eye, &D_001A4BE0.pickup_point, 0, moby, 0) == 0 ||
                    D_L23_001E8798[0] == D_001A4BE0.hero_moby)
                    func_L01_004450F0(moby, 2, -1);
            }
        }
        *(u128_t *)(moby + 0x10) = pvars->home_position;
        break;
    case 2:
        direction = func_0038D160(D_001A4BE0.pos.x - *(f32 *)(moby + 0x10), D_001A4BE0.pos.y - *(f32 *)(moby + 0x14));
        func_L01_00448890(moby + 0xF8, direction, 0.0025132743f, 0.0025132743f, 0.12566371f, &pvars->yaw_speed, 0);
        *(u128_t *)(moby + 0x10) = pvars->home_position;
        if (func_L01_0040E570(moby + 0x10, &D_001A4BE0.pos) > 800.0f)
            func_L01_004450F0(moby, 1, -1);
        if (func_0038DBA0(*(f32 *)(moby + 0xF8), direction) < 0.08726646f) {
            if (fabs_asm(pvars->yaw_speed) < 0.0008726647f) {
                pvars->yaw_speed = 0.0f;
                func_L01_004450F0(moby, 3, -1);
            }
        }
        break;
    case 3:
        if (func_L01_004561B8(moby) != 0)
            func_L23_003AB7F0(moby);
        position = moby + 0x10;
        *(u128_t *)position = pvars->home_position;
        if (pvars->cooldown <= 0) {
            if (func_003D3CB0(position, D_001A4BE0.pad_A0 + 0x30, 0, moby, 0) != 0 &&
                D_L23_001E8798[0] != D_001A4BE0.hero_moby)
                func_L01_004450F0(moby, 1, -1);
            else
                func_L01_004450F0(moby, 2, -1);
        }
        break;
    case 4:
        if (func_L01_004561B8(moby) != 0) {
            func_L23_003ABA68(moby);
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) |= 0x41;
        }
        func_L01_004048D0(func_L23_003ABB50, moby);
        return;
    }
    (*(u16 *)(moby + 0x96))++;
    func_0038CAD0(pvars);
}
/* localdecomp:end func_L23_003AB2F0 */

/* localdecomp:start func_L23_003AB5F0 */
/* Damage and proximity check of the straight shooter: it is destroyed when the hero or the moby
   in D_L23_001DE2D0 comes within 4 units at about its height, or when hits use up its health at
   pvars+8. */
void func_L23_003AB5F0(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *hit;

    if (moby[0x31] != 0 && func_L01_0040E548(D_L23_001E1A40, moby + 0x10) < 1024.0f) {
        func_L01_004472C0(moby);
        moby[0x6F] = 0x1E;
    }
    if (moby[0x20] == 0)
        return;
    func_L01_00456BD0(moby, 3);
    if ((fabs_asm(*(f32 *)(moby + 0x18) - D_001A4BE0.pos.z) < 1.0f &&
         func_L01_0040E570(moby + 0x10, &D_001A4BE0.pos) < 16.0f) ||
        (fabs_asm(*(f32 *)(moby + 0x18) - *(f32 *)(D_L23_001DE2D0 + 0x18)) < 1.0f &&
         func_L01_0040E570(moby + 0x10, D_L23_001DE2D0 + 0x10) < 16.0f)) {
        func_L01_004450F0(moby, 4, -1);
    }
    hit = (u8 *)func_L01_00447490(moby, -1, 0);
    if (hit != 0) {
        *(f32 *)(pvars + 8) -= *(f32 *)(hit + 0x2C);
        if (*(f32 *)(pvars + 8) <= 0.0f)
            func_L01_004450F0(moby, 4, -1);
    }
}
/* localdecomp:end func_L23_003AB5F0 */

/* localdecomp:start func_L23_003AB770 */
extern f32 func_003C3D30(void *, s32, s32, f32);
extern void func_L01_004450F0(void *, s32, s32);

/* Sets up the straight shooter: drops it to the ground, gives it 40 health, clears its timers,
   saves its position and moves to state 1. */
void func_L23_003AB770(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);

    *(u16 *)(moby + 0x34) |= 0x10;
    *(f32 *)(moby + 0x18) = func_003C3D30(moby + 0x10, 0, 0, 0.5f);
    *(f32 *)(pvars + 0x8) = 40.0f;
    *(s32 *)(pvars + 0x0) = 0;
    *(s32 *)(pvars + 0x4) = 0;
    *(V4 *)(pvars + 0x10) = *(V4 *)(moby + 0x10);
    func_L01_004450F0(moby, 1, -1);
}
/* localdecomp:end func_L23_003AB770 */

extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_L01_00463378(void *, void *, void *, s32, s32, s32, s32, s32, s32);

__asm__(".extern D_L23_001DE1E0, 4");
extern s32 D_L23_001DE1E0;
/* localdecomp:start func_L23_003AB7F0 */
/* Fires a straight projectile toward the hero's chest from just above the shooter, with a spray
   of ten particles, and starts the pause before the next shot. */
void func_L23_003AB7F0(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    V4 position, velocity, particle_velocity, end_velocity;
    s32 i;
    s32 blend_frames, fade_out_frames;

    position.x = func_0038D098(*(f32 *)(moby + 0xF8)) * 0.1f;
    position.y = func_0038D0B0(*(f32 *)(moby + 0xF8)) * 0.1f;
    position.z = 1.0f;
    vec_add_ba(&position, &position, moby + 0x10);
    vec_sub_ab(&velocity, &D_001A4BE0.pickup_point, moby + 0x10);
    func_0038CF68(&velocity, &velocity, 1.2f);
    for (i = 9; i >= 0; i--) {
        particle_velocity = velocity;
        particle_velocity.x += func_003824E0(-0.40000004f, 0.40000004f);
        particle_velocity.y += func_003824E0(-0.40000004f, 0.40000004f);
        particle_velocity.z += func_003824E0(-0.40000004f, 0.40000004f);
        func_0038CE20(&particle_velocity, &particle_velocity, 0.25f);
        particle_velocity.w = func_003824E0(0.5f, 1.0f);
        qzero(&end_velocity);
        end_velocity.z = 0.01f;
        end_velocity.w = 1.2f;
        blend_frames = func_00382498(0x11, 0x19);
        fade_out_frames = func_00382498(8, 0x11);
        func_L01_00463378(&position, &particle_velocity, &end_velocity, 0x80406060, 0x80808080, 1, blend_frames, fade_out_frames, -1);
    }
    func_L23_003B0978(moby, &position, &velocity, (s32)D_001A4BE0.hero_moby, 0x96, 0);
    *(s32 *)pvars = D_L23_001DE1E0;
}
/* localdecomp:end func_L23_003AB7F0 */

/* localdecomp:start func_L23_003ABA68 */
extern s32 func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_003A52A0(s32, s32, void *);

/* Spawns the straight shooter's destruction explosion and plays its sound 0. */
void func_L23_003ABA68(u8 *moby)
{
    func_L01_003303B8(moby + 16, 1, 4, 20, 2, 10, 20, 4, 2.0f, 0.0f, 0.0f, 0.0f,
                      1, 1, 1, 1, 1, 0, 0, 0, 0x388EF7, 25591, 0x407FFF, 8447, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 1);
    func_003A52A0(0, 0, moby);
}
/* localdecomp:end func_L23_003ABA68 */

/* localdecomp:start func_L23_003ABB50 */
#include "vu0.h"
extern f32 func_L01_0040E570(void *, void *);
extern s32 func_0038DBD8(s32, s32, f32);
extern long func_00389598(s32);
extern void func_0038D570(void *, void *);
extern void func_003D2DA0(S_3ABB50 *, V4 *, s32);
extern u8 D_L23_001E1A40[];
extern s32 D_L23_001DE1E8[2];
extern f32 D_L23_001DE1E4;
__asm__(".extern D_L23_001DE1E8, 8");
__asm__(".extern D_L23_001DE1E4, 4");

/* Draw callback: draws a flat quad at the destroyed straight shooter's position, turned with it
   and fading out between 32 and 40 units from the camera. Probably a scorch mark. */
void func_L23_003ABB50(u8 *moby)
{
    S_3ABB50 quad;
    f32 distance_sq;
    s32 color;

    distance_sq = func_L01_0040E570(moby + 0x10, D_L23_001E1A40);
    if (distance_sq > 1600.0f) {
        return;
    }
    if (distance_sq > 1024.0f) {
        color = func_0038DBD8(0x50000000, 0, (distance_sq - 1024.0f) / 576.0f);
        quad.c4C = color;
        quad.c48 = color;
        quad.c44 = color;
        quad.c40 = color;
    } else {
        quad.c4C = 0x50000000;
        quad.c48 = 0x50000000;
        quad.c44 = 0x50000000;
        quad.c40 = 0x50000000;
    }
    quad.x78 = func_00389598(D_L23_001DE1E8[((s32)moby >> 8) % 2]);
    qzero(quad.m[0]);
    qzero(quad.m[1]);
    qzero(quad.m[2]);
    qzero(quad.m[3]);
    quad.m[0][0] = -D_L23_001DE1E4;
    quad.m[1][1] = D_L23_001DE1E4;
    quad.x80 = 0xFF9000000379L;
    quad.x70 = 5;
    quad.m[2][1] = -D_L23_001DE1E4;
    quad.m[3][0] = D_L23_001DE1E4;
    quad.x88 = 0x8000000044L;
    quad.x50 = 0;
    quad.x54 = 0;
    quad.x58 = 0;
    quad.x5C = 1.0f;
    quad.x60 = 1.0f;
    quad.x64 = 0;
    quad.x68 = 1.0f;
    quad.x6C = 1.0f;
    quad.m[0][3] = 1.0f;
    quad.m[1][3] = 1.0f;
    quad.m[2][3] = 1.0f;
    quad.m[3][3] = 1.0f;
    func_0038D570(quad.r, moby + 0xC0);
    quad.r[3] = *(V4 *)(moby + 0x10);
    quad.r[3].w = 1.0f;
    quad.r[3].z += 0.02f;
    func_003D2DA0(&quad, quad.r, 0);
}
/* localdecomp:end func_L23_003ABB50 */
