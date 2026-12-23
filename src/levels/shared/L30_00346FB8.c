#include "common.h"

/* declared by functions of L30_003468C8.c, which this file was cut from */
extern f32 D_L30_001DCF40;

/* localdecomp:start func_L30_00346FB8 */
#include "vu0.h"
__asm__(".extern D_L30_001DCFF0, 4");
__asm__(".extern D_L30_001DCF40, 4");
typedef struct {
    u8 pad0[0x80];
    vu0_v4 acceleration;
    vu0_v4 velocity;
} S_00346FB8;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 pad20[0x68 - 0x20];
    S_00346FB8 *p68;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
} M_00346FB8;

extern s32 D_L30_001DCFF0;
extern f32 D_L30_001DCF40;
extern M_00346FB8 *D_L30_001E9018 __attribute__((section(".data")));
typedef struct { u8 pad0[0x84]; f32 f84; u8 pad88[0x25C0 - 0x88]; u8 *p25C0; } H_00346FB8;
extern H_00346FB8 D_001A4BE0;
extern s32 func_L01_003FB640(void *, s32, u8 *, f32);

/* Moves the fireball by its velocity and acceleration (unless D_L30_001DCFF0 is set) and tests a
   sphere against the world. Returns 1 on impact, ignoring a moby of class 0x15AD; otherwise
   snaps its y to the hero's so it stays in the play plane and returns 0. */
s32 func_L30_00346FB8(M_00346FB8 *moby) {
    S_00346FB8 *pvars = moby->p68;
    M_00346FB8 *hit_moby;

    if (D_L30_001DCFF0 == 0) {
        vec_add_ba(&pvars->velocity, &pvars->velocity, &pvars->acceleration);
        vec_add_ba(&moby->pos, &moby->pos, &pvars->velocity);
    }
    if (func_L01_003FB640(&moby->pos, 0x10, D_001A4BE0.p25C0, D_L30_001DCF40) != 0
        && ((hit_moby = D_L30_001E9018) == 0 || hit_moby->hAA != 0x15AD)) {
        return 1;
    }
    moby->pos.y = D_001A4BE0.f84;
    return 0;
}
/* localdecomp:end func_L30_00346FB8 */

/* localdecomp:start func_L30_00347060 */
#include "vu0.h"
__asm__(".extern D_L30_001DCF80, 4");
__asm__(".extern D_L30_001DCF84, 4");
__asm__(".extern D_L30_001DCF90, 4");
__asm__(".extern D_L30_001DCF94, 4");
__asm__(".extern D_L30_001DCF98, 4");
__asm__(".extern D_L30_001DCF9C, 4");
__asm__(".extern D_L30_001DCFA0, 4");
__asm__(".extern D_L30_001DCFAC, 4");
__asm__(".extern D_L30_001DCFB0, 4");
__asm__(".extern D_L30_001DCFF4, 4");
__asm__(".extern D_L30_001DCFF8, 4");
extern s32 D_L30_001DCF80;
extern s32 D_L30_001DCF84;
extern f32 D_L30_001DCF90;
extern f32 D_L30_001DCF94;
extern f32 D_L30_001DCF98;
extern f32 D_L30_001DCF9C;
extern f32 D_L30_001DCFA0;
extern f32 D_L30_001DCFAC;
extern f32 D_L30_001DCFB0;
extern f32 D_L30_001DCFF4;
extern f32 D_L30_001DCFF8;
typedef struct {
    u8 p0[4];
    s32 color;
    u8 rotation;
    u8 p9;
    s16 frames_left;
    f32 size;
    vu0_v4 pos;
} M_00347060;
typedef struct {
    u8 p0[0xA0];
    f32 fA0;
} S_00347060;
typedef struct {
    u8 p0[0x10];
    vu0_v4 pos;
    u8 p20[0x68 - 0x20];
    S_00347060 *f68;
} O_00347060;
typedef struct {
    O_00347060 *owner;
    s32 f4;
    s16 life;
    u16 flags;
    u16 pC;
    u16 hE;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
} P_00347060;
extern void func_L30_0034C958(void *, f32);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DB48(f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_L02_003BA9F8(void *, void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_L03_0034B440(s32, s32, s32, f32, f32, f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern f32 func_003C4088(f32, f32, f32);
/* Update for the fireball's explosion particles: on the first frame it starts at the fireball
   with a random velocity, stretched along and squeezed across the fireball's heading; after that
   it drifts while its color, size and rotation change with age. */
void func_L30_00347060(M_00347060 *particle, P_00347060 *params) {
    O_00347060 *owner;
    S_00347060 *pvars;
    vu0_v4 heading;
    vu0_v4 velocity;
    vu0_v4 along;
    vu0_v4 across;
    f32 ang;
    f32 speed;
    f32 age_fraction;

    if (params == 0) return;
    {
    s32 f4;
    owner = params->owner;
    pvars = owner->f68;
    f4 = params->f4;
    if (params->flags & 1) {
        if (owner == 0 || pvars == 0 || f4 == 0) return;
        *(vu0_q *)&particle->pos = *(vu0_q *)&owner->pos;
        func_L30_0034C958(&particle->pos, D_L30_001DCF90);
        ang = func_0038DB48(func_003824E0(0.0f, 6.2831855f));
        speed = func_003824E0(D_L30_001DCFB0, D_L30_001DCFAC);
        heading.x = func_0038D098(pvars->fA0);
        heading.z = func_0038D0B0(pvars->fA0);
        heading.y = 0.0f;
        velocity.x = func_0038D098(ang) * speed;
        velocity.z = func_0038D0B0(ang) * speed;
        velocity.y = 0.0f;
        func_L02_003BA9F8(&velocity, &heading, &along, &across);
        func_0038CE20(&along, &along, 1.0f - D_L30_001DCFF4);
        func_0038CE20(&across, &across, D_L30_001DCFF4 + 1.0f);
        vec_add_ab(&velocity, &along, &across);
        params->f10 = velocity.x;
        params->f14 = velocity.z;
        params->f18 = func_003824E0(D_L30_001DCFA0, D_L30_001DCF9C);
        params->f1C = func_003824E0(D_L30_001DCF98, D_L30_001DCF94);
    }
    }
    age_fraction = func_L03_0034B440(1, 0, 0, (f32)particle->frames_left, (f32)params->life, 1.0f);
    particle->pos.x += params->f10;
    particle->pos.z += params->f14;
    particle->color = func_0038DBD8(D_L30_001DCF84, D_L30_001DCF80, age_fraction);
    particle->size = func_003C4088(params->f18, params->f1C, age_fraction);
    particle->rotation = (s32)func_003C4088((f32)(params->hE & 0xFF), (f32)(params->hE & 0xFF) + D_L30_001DCFF8 * (f32)params->life * (f32)(params->hE >> 8) * 0.00390625f, age_fraction) % 256;
}
/* localdecomp:end func_L30_00347060 */

/* localdecomp:start func_L30_003472E8 */
__asm__(".extern D_L30_001DCFC4, 4");
__asm__(".extern D_L30_001DCFC8, 4");
__asm__(".extern D_L30_001DCFD4, 4");
extern s32 D_L30_001DCFC4;
extern s32 D_L30_001DCFC8;
extern s32 D_L30_001DCFD4;
extern s32 func_0038CAD0(void *);
extern s32 func_L30_0034DBA0(s32, s32);

typedef struct { s32 a; s32 c; } S_003472E8;

/* Counts down the fireball's 16 trail timers and restarts each expired one with a new random
   color. */
void func_L30_003472E8(u8 *moby) {
    S_003472E8 *trail = *(S_003472E8 **)(moby + 0x68);
    s32 i;

    for (i = 0; i < 16; i++) {
        if (func_0038CAD0(trail) != 0) {
            trail->a = D_L30_001DCFD4 - 1;
            trail->c = func_L30_0034DBA0(D_L30_001DCFC4, D_L30_001DCFC8);
        }
        trail++;
    }
}
/* localdecomp:end func_L30_003472E8 */
