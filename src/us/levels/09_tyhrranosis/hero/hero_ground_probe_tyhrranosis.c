#include "common.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L09_005081E0 (src/levels/09_tyhrranosis/L09_005081E0.c): 100 -> 120 */
/* localdecomp:start func_L09_005041C8 */
#include "vu0.h"
typedef struct {
    u8 pad0[0xAA]; s16 oclass;
} GroundProbeMoby;
typedef struct {
    u8 pad0[0x18]; GroundProbeMoby *moby; s32 count;
    vu0_v4 v20;
    u8 pad30[0x10];
    vu0_v4 v40;
} GroundProbeCollResult;
typedef union { f32 f; s32 i; } FloatOrWord;
typedef union { f32 f[2]; s32 i[2]; } FloatOrWordPair;
typedef union { s16 s; u16 u; } SignedOrUnsignedShort;
typedef union { f32 f[4]; s32 i[4]; } Vec4OrWords;
typedef struct {
    u8 pad0[0x80];
    vu0_v4 pos;                         /* 0x80 */
    u8 pad90[0x20];
    vu0_v4 vB0;                         /* 0xB0: gravity point, w > 0 pulls towards it */
    u8 padC0[0x284 - 0xC0];
    f32 f284;                           /* 0x284: capsule radius */
    u8 pad288[0x2C0 - 0x288];
    Vec4OrWords v2C0;                 /* 0x2C0: ground normal */
    vu0_v4 v2D0;                        /* 0x2D0: water normal */
    vu0_v4 v2E0;                        /* 0x2E0: gravity direction */
    vu0_v4 v2F0;                        /* 0x2F0: ground point */
    vu0_v4 v300;                        /* 0x300: last ground point */
    vu0_v4 v310;                        /* 0x310: gravity override, used while w != 0 */
    FloatOrWordPair f320;            /* 0x320: side heights */
    FloatOrWordPair f328;            /* 0x328: side tilts y */
    FloatOrWordPair f330;            /* 0x330: side tilts x */
    FloatOrWord f338;            /* 0x338: ground z */
    f32 f33C;                           /* 0x33C: ground distance */
    FloatOrWord f340;            /* 0x340: ground slope */
    FloatOrWord f344;            /* 0x344: ground tilt y */
    FloatOrWord f348;            /* 0x348: ground tilt x */
    f32 f34C;                           /* 0x34C: downhill yaw */
    f32 f350;                           /* 0x350: water surface z */
    f32 f354;
    s32 w358;                           /* 0x358: frames in water */
    void *w35C;                         /* 0x35C: ground moby */
    s32 w360;                           /* 0x360: frames on the ground */
    u8 pad364[6];
    s16 h36A;                           /* 0x36A */
    SignedOrUnsignedShort h36C;            /* 0x36C: frames off the ground */
    SignedOrUnsignedShort h36E;            /* 0x36E: frames in the air */
    u8 pad370[0x46C - 0x370];
    u8 b46C;
    u8 pad46D[0xBF0 - 0x46D];
    void *wBF0;                         /* 0xBF0: last landed moby */
    u8 padBF4[0x1470 - 0xBF4];
    s16 h1470;                          /* 0x1470: ground type */
    u8 pad1472[0x147F - 0x1472];
    u8 b147F;                           /* 0x147F: ground sound class */
    u8 pad1480[0x1B70 - 0x1480];
    s32 w1B70;                          /* 0x1B70 */
    u8 pad1B74[0x25C0 - 0x1B74];
    void *moby;                         /* 0x25C0 */
    u8 pad25C4[8];
    s32 state_type;                     /* 0x25CC: control mode */
    u8 pad25D0[0x25F4 - 0x25D0];
    u8 mode;                            /* 0x25F4: gravity mode */
} GroundProbeHero;
extern GroundProbeHero hero_us;
extern GroundProbeCollResult coll_result_tyhrranosis_us;
extern s32 level_current_us;
extern s32 D_L09_001D673C_005041C8;
extern s32 hero_hand_blocks_firing(void);
extern void func_L01_004EB918_005041C8(vu0_v4 *, vu0_v4 *, s32, f32, f32);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern s32 coll_hit_footstep_set(void);
extern s32 func_003D00C0(void);
extern f32 func_003BE988(void *, void *);
extern s32 func_003BF5E0(void *);
extern u8 *func_0037E0B8(void *);
extern u8 *func_003BF7E8(void *);
extern f32 gravity_height_at(void *);
extern f32 func_003887C8(void *, void *);
extern void func_0012FE98(void *, void *);
extern f32 hero_frame_angle_from_up(void *);
extern f32 func_00388A28(f32, f32);
extern f32 func_00388730(void *, void *);
extern f32 func_003BEBF8(f32 *, f32, f32);
extern void func_003886E8(void *, void *, f32);
extern void func_00388830(void *, void *, f32);
extern s32 hero_was_in_state_within(s32, s32);
extern void hero_local_tilt_angles(vu0_v4 *, f32 *);
extern void hero_point_in_front(char *target, s32 add_position, f32 magnitude, f32 angle, f32 height);
/* the side probes call `hero_point_in_front` with rac2's parameter order (func_L00_002D3638(void *,
 * float, float, float, int)): the same registers under the EABI, and only this order gives
 * retail's argument moves */
typedef void (*SideProbe_005081E0)(char *target, f32 magnitude, f32 angle, f32 height, s32 add_position);

/* from rac2-decomp's func_L01_002B5218 (the hero's ground probe) */
void hero_l09_ground_probe_us(void) {
    vu0_v4 rayEnd;
    vu0_v4 rayStart;
    vu0_v4 work;
    vu0_v4 sideStart;
    vu0_v4 sideEnd;
    vu0_v4 sideAngles;
    vu0_v4 sideNormal;
    s32 side;
    f32 angle;
    f32 sign;
    u8 *info;
    s32 alongGravity;
    f32 height;

    hero_us.h36E.u++;
    hero_us.h36C.u++;
    hero_us.v2C0.f[2] = 1.0f;
    hero_us.v2C0.i[0] = 0;
    hero_us.v2C0.i[1] = 0;
    hero_us.f340.i = 0;
    hero_us.f338.i = 0;
    qzero(&hero_us.v2F0);
    hero_us.h36A = 0;
    hero_us.f33C = 32.0f;
    hero_us.w35C = 0;
    if (hero_us.w358 != 0)
        hero_us.w358++;
    alongGravity = 1;
    height = hero_us.f284 * 2.2f;
    if (hero_us.state_type == 2)
        height = hero_us.f284 * 2.9f;
    if (hero_hand_blocks_firing())
        height = 0.0f;
    func_L01_004EB918_005041C8(&rayStart, &rayEnd, alongGravity, height, -48.0f);
    if (func_003CE740(&rayStart, &rayEnd, 2, hero_us.moby, 0) == 0)
        goto probed;
    hero_us.b147F = coll_hit_footstep_set();
    if (coll_result_tyhrranosis_us.moby != 0) {
        hero_us.b147F = 0;
        if (level_current_us == 2) {
            if (coll_result_tyhrranosis_us.moby->oclass == 0x18C6) hero_us.b147F = 2;
            if (coll_result_tyhrranosis_us.moby->oclass == 0x18AF) hero_us.b147F = 2;
        }
        if (level_current_us == 5) {
            if (coll_result_tyhrranosis_us.moby->oclass == 0x1607) hero_us.b147F = 2;
            if (coll_result_tyhrranosis_us.moby->oclass == 0x1681) hero_us.b147F = 2;
            if (coll_result_tyhrranosis_us.moby->oclass == 0x15F7) hero_us.b147F = 2;
            if (coll_result_tyhrranosis_us.moby->oclass == 0x16BB) hero_us.b147F = 3;
        }
        if (level_current_us == 8) {
            if (coll_result_tyhrranosis_us.moby->oclass == 0x1A44) hero_us.b147F = 2;
        }
        if (level_current_us == 10) {
            if (coll_result_tyhrranosis_us.moby->oclass == 0x1645) hero_us.b147F = 3;
            if (coll_result_tyhrranosis_us.moby->oclass == 0x162E) hero_us.b147F = 1;
        }
        if (level_current_us == 0x15) {
            if (coll_result_tyhrranosis_us.moby->oclass == 0x1BA9) hero_us.b147F = 3;
        }
    }
    hero_us.h1470 = func_003D00C0();
    if (hero_us.h1470 == 0) {
        hero_us.f350 = func_003BE988(&coll_result_tyhrranosis_us.v20, &hero_us.v2D0);
        if (hero_us.pos.z < hero_us.f350 && hero_us.w358 <= 0)
            hero_us.w358 = 1;
        if (func_003CE740(&rayStart, &rayEnd, 0x24, hero_us.moby, 0) == 0)
            goto probed;
        hero_us.b147F = coll_hit_footstep_set();
    }
    if (hero_us.h1470 == 13) {
        hero_us.f350 = coll_result_tyhrranosis_us.v20.z;
        rayStart.z = coll_result_tyhrranosis_us.v20.z - 0.01f;
        if (func_003CE740(&rayStart, &rayEnd, 4, hero_us.moby, 0) == 0)
            goto probed;
    }
    if (hero_us.h1470 == 3) {
        hero_us.f354 = coll_result_tyhrranosis_us.v20.z;
        rayStart.z = coll_result_tyhrranosis_us.v20.z - 0.01f;
        if (func_003CE740(&rayStart, &rayEnd, 4, hero_us.moby, 0) == 0)
            goto probed;
    }
    if (hero_us.h1470 == 11) {
        hero_us.f354 = coll_result_tyhrranosis_us.v20.z;
        goto probed;
    }
    if (coll_result_tyhrranosis_us.moby != 0) {
        if (func_003BF5E0(coll_result_tyhrranosis_us.moby))
            hero_us.h36A = 1;
        info = func_0037E0B8(coll_result_tyhrranosis_us.moby);
        if (info != 0 && (*(u16 *)(info + 0x1E) & 8))
            hero_us.h36A = 1;
        info = func_003BF7E8(coll_result_tyhrranosis_us.moby);
        if (info != 0 && (*(s32 *)(info + 0x3C) & 8))
            hero_us.h36A = 1;
    }
    if (coll_result_tyhrranosis_us.count > 0) {
        *(vu0_q *)&hero_us.v2F0 = *(vu0_q *)&coll_result_tyhrranosis_us.v20;
        hero_us.f338.f = coll_result_tyhrranosis_us.v20.z;
        if (D_L09_001D673C_005041C8)
            hero_us.f338.f = gravity_height_at(&coll_result_tyhrranosis_us.v20);
        hero_us.f33C = func_003887C8(&hero_us.pos, &hero_us.v2F0);
        hero_us.w35C = coll_result_tyhrranosis_us.moby;
        func_0012FE98(&hero_us.v2C0, &coll_result_tyhrranosis_us.v40);
        hero_us.f340.f = hero_frame_angle_from_up(&coll_result_tyhrranosis_us.v40);
        hero_us.f34C = func_00388A28(coll_result_tyhrranosis_us.v40.x, coll_result_tyhrranosis_us.v40.y);
        vec_sub_ba(&work, &hero_us.v2F0, &hero_us.pos);
        if (0.0f < func_00388730(&work, &hero_us.v2C0))
            hero_us.f33C = -hero_us.f33C;
        if (hero_us.f33C < 0.02f) {
            hero_us.h36C.s = 0;
            if (hero_us.f340.f <= 0.87266463f || hero_us.mode != 0) {
                hero_us.h36E.s = 0;
                hero_us.wBF0 = coll_result_tyhrranosis_us.moby;
            }
        }
    }
probed:
    if (hero_us.pos.z > hero_us.f350)
        hero_us.w358 = 0;
    if (hero_us.h36E.s != 0) {
        hero_us.w360 = 0;
    } else {
        hero_us.w360++;
        *(vu0_q *)&hero_us.v300 = *(vu0_q *)&hero_us.v2F0;
        if (hero_was_in_state_within(0x38, 120) == 0)
            hero_us.w1B70 = 0;
    }
    qzero(&hero_us.v2E0);
    switch (hero_us.mode) {
    case 0:
        hero_us.v2E0.z = -1.0f;
        break;
    case 1:
        if (hero_us.v310.w != 0.0f) {
            func_003BEBF8(&hero_us.v310.w, 0.0f, 1.0f);
            *(vu0_q *)&hero_us.v2E0 = *(vu0_q *)&hero_us.v310;
            func_003886E8(&hero_us.v2C0, &hero_us.v2E0, -1.0f);
        } else {
            *(vu0_q *)&hero_us.v2E0 = *(vu0_q *)&hero_us.v2C0;
            func_003886E8(&hero_us.v2E0, &hero_us.v2E0, -1.0f);
        }
        break;
    case 2:
        sign = -1.0f;
        if (hero_us.vB0.w > 0.0f)
            sign = 1.0f;
        vec_sub_ab(&hero_us.v2E0, &hero_us.vB0, &hero_us.pos);
        func_00388830(&hero_us.v2E0, &hero_us.v2E0, sign);
        break;
    }
    hero_us.f344.i = 0;
    hero_us.f348.i = 0;
    hero_us.f330.i[0] = 0;
    hero_us.f330.i[1] = 0;
    hero_us.f328.i[0] = 0;
    hero_us.f328.i[1] = 0;
    hero_us.f320.i[0] = 0;
    hero_us.f320.i[1] = 0;
    if (!(hero_us.f33C < 0.25f))
        return;
    if (!(hero_us.state_type == 0 || hero_us.state_type == 12 ||
          hero_us.state_type == 9 || hero_us.state_type == 7 ||
          (hero_us.state_type == 4 && hero_us.b46C) ||
          hero_us.state_type == 1))
        return;
    hero_local_tilt_angles(&hero_us.v2C0, &work.x);
    if (-0.7853982f < work.y && work.y < 0.7853982f)
        hero_us.f344.f = work.y;
    if (-0.7853982f < work.x && work.x < 0.7853982f)
        hero_us.f348.f = work.x;
    for (side = 0; side < 2; side++) {
        angle = 1.5707964f;
        if (side == 1)
            angle = -angle;
        ((SideProbe_005081E0)hero_point_in_front)((char *)&sideStart, 0.2f, angle, 0.45f, 1);
        ((SideProbe_005081E0)hero_point_in_front)((char *)&sideEnd, 0.2f, angle, -0.45f, 1);
        if (func_003CE740(&sideStart, &sideEnd, 0x22, hero_us.moby, 0)) {
            if (D_L09_001D673C_005041C8)
                hero_us.f320.f[side] = gravity_height_at(&coll_result_tyhrranosis_us.v20) -
                                        gravity_height_at(&hero_us.v2F0);
            else
                hero_us.f320.f[side] = coll_result_tyhrranosis_us.v20.z - hero_us.f338.f;
            if (0.4f < fabs_asm(hero_us.f320.f[side]))
                hero_us.f320.f[side] = 0.0f;
            func_0012FE98(&sideNormal, &coll_result_tyhrranosis_us.v40);
            hero_local_tilt_angles(&sideNormal, &sideAngles.x);
            if (-0.7853982f < sideAngles.y && sideAngles.y < 0.7853982f)
                hero_us.f328.f[side] = sideAngles.y;
            if (-0.7853982f < sideAngles.x && sideAngles.x < 0.7853982f)
                hero_us.f330.f[side] = sideAngles.x;
        } else {
            hero_us.f320.i[side] = 0;
            hero_us.f328.f[side] = hero_us.f344.f;
            hero_us.f330.f[side] = hero_us.f348.f;
        }
    }
}
/* localdecomp:end func_L09_005041C8 */
