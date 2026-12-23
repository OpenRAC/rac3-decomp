#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L09_005081E0 */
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
extern GroundProbeHero hero;
extern GroundProbeCollResult coll_result;
extern s32 level_current;
extern s32 level_custom_gravity;
extern s32 hero_hand_blocks_firing(void);
extern void hero_vertical_probe_points(vu0_v4 *, vu0_v4 *, s32, f32, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 coll_hit_footstep_set(void);
extern s32 collision_hit_material(void);
extern f32 surface_height_at(void *, void *);
extern s32 moby_is_class_500_to_540(void *);
extern u8 *moby_damage_record(void *);
extern u8 *moby_moving_collision(void *);
extern f32 gravity_height_at(void *);
extern f32 vec_distance(void *, void *);
extern void func_0012FE98(void *, void *);
extern f32 hero_frame_angle_from_up(void *);
extern f32 fast_atan2(f32, f32);
extern f32 vec3_dot(void *, void *);
extern f32 approach_float(f32 *, f32, f32);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 hero_was_in_state_within(s32, s32);
extern void hero_local_tilt_angles(vu0_v4 *, f32 *);
extern void hero_point_in_front(char *target, s32 add_position, f32 magnitude, f32 angle, f32 height);
/* the side probes call `hero_point_in_front` with rac2's parameter order (func_L00_002D3638(void *,
 * float, float, float, int)): the same registers under the EABI, and only this order gives
 * retail's argument moves */
typedef void (*SideProbe_005081E0)(char *target, f32 magnitude, f32 angle, f32 height, s32 add_position);

/* from rac2-decomp's func_L01_002B5218 (the hero's ground probe) */
void hero_ground_probe_tyhrranosis(void) {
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

    hero.h36E.u++;
    hero.h36C.u++;
    hero.v2C0.f[2] = 1.0f;
    hero.v2C0.i[0] = 0;
    hero.v2C0.i[1] = 0;
    hero.f340.i = 0;
    hero.f338.i = 0;
    qzero(&hero.v2F0);
    hero.h36A = 0;
    hero.f33C = 32.0f;
    hero.w35C = 0;
    if (hero.w358 != 0)
        hero.w358++;
    alongGravity = 1;
    height = hero.f284 * 2.2f;
    if (hero.state_type == 2)
        height = hero.f284 * 2.9f;
    if (hero_hand_blocks_firing())
        height = 0.0f;
    hero_vertical_probe_points(&rayStart, &rayEnd, alongGravity, height, -48.0f);
    if (coll_line(&rayStart, &rayEnd, 2, hero.moby, 0) == 0)
        goto probed;
    hero.b147F = coll_hit_footstep_set();
    if (coll_result.moby != 0) {
        hero.b147F = 0;
        if (level_current == 2) {
            if (coll_result.moby->oclass == 0x18C6) hero.b147F = 2;
            if (coll_result.moby->oclass == 0x18AF) hero.b147F = 2;
        }
        if (level_current == 5) {
            if (coll_result.moby->oclass == 0x1607) hero.b147F = 2;
            if (coll_result.moby->oclass == 0x1681) hero.b147F = 2;
            if (coll_result.moby->oclass == 0x15F7) hero.b147F = 2;
            if (coll_result.moby->oclass == 0x16BB) hero.b147F = 3;
        }
        if (level_current == 8) {
            if (coll_result.moby->oclass == 0x1A44) hero.b147F = 2;
        }
        if (level_current == 10) {
            if (coll_result.moby->oclass == 0x1645) hero.b147F = 3;
            if (coll_result.moby->oclass == 0x162E) hero.b147F = 1;
        }
        if (level_current == 0x15) {
            if (coll_result.moby->oclass == 0x1BA9) hero.b147F = 3;
        }
    }
    hero.h1470 = collision_hit_material();
    if (hero.h1470 == 0) {
        hero.f350 = surface_height_at(&coll_result.v20, &hero.v2D0);
        if (hero.pos.z < hero.f350 && hero.w358 <= 0)
            hero.w358 = 1;
        if (coll_line(&rayStart, &rayEnd, 0x24, hero.moby, 0) == 0)
            goto probed;
        hero.b147F = coll_hit_footstep_set();
    }
    if (hero.h1470 == 13) {
        hero.f350 = coll_result.v20.z;
        rayStart.z = coll_result.v20.z - 0.01f;
        if (coll_line(&rayStart, &rayEnd, 4, hero.moby, 0) == 0)
            goto probed;
    }
    if (hero.h1470 == 3) {
        hero.f354 = coll_result.v20.z;
        rayStart.z = coll_result.v20.z - 0.01f;
        if (coll_line(&rayStart, &rayEnd, 4, hero.moby, 0) == 0)
            goto probed;
    }
    if (hero.h1470 == 11) {
        hero.f354 = coll_result.v20.z;
        goto probed;
    }
    if (coll_result.moby != 0) {
        if (moby_is_class_500_to_540(coll_result.moby))
            hero.h36A = 1;
        info = moby_damage_record(coll_result.moby);
        if (info != 0 && (*(u16 *)(info + 0x1E) & 8))
            hero.h36A = 1;
        info = moby_moving_collision(coll_result.moby);
        if (info != 0 && (*(s32 *)(info + 0x3C) & 8))
            hero.h36A = 1;
    }
    if (coll_result.count > 0) {
        *(vu0_q *)&hero.v2F0 = *(vu0_q *)&coll_result.v20;
        hero.f338.f = coll_result.v20.z;
        if (level_custom_gravity)
            hero.f338.f = gravity_height_at(&coll_result.v20);
        hero.f33C = vec_distance(&hero.pos, &hero.v2F0);
        hero.w35C = coll_result.moby;
        func_0012FE98(&hero.v2C0, &coll_result.v40);
        hero.f340.f = hero_frame_angle_from_up(&coll_result.v40);
        hero.f34C = fast_atan2(coll_result.v40.x, coll_result.v40.y);
        vec_sub_ba(&work, &hero.v2F0, &hero.pos);
        if (0.0f < vec3_dot(&work, &hero.v2C0))
            hero.f33C = -hero.f33C;
        if (hero.f33C < 0.02f) {
            hero.h36C.s = 0;
            if (hero.f340.f <= 0.87266463f || hero.mode != 0) {
                hero.h36E.s = 0;
                hero.wBF0 = coll_result.moby;
            }
        }
    }
probed:
    if (hero.pos.z > hero.f350)
        hero.w358 = 0;
    if (hero.h36E.s != 0) {
        hero.w360 = 0;
    } else {
        hero.w360++;
        *(vu0_q *)&hero.v300 = *(vu0_q *)&hero.v2F0;
        if (hero_was_in_state_within(0x38, 100) == 0)
            hero.w1B70 = 0;
    }
    qzero(&hero.v2E0);
    switch (hero.mode) {
    case 0:
        hero.v2E0.z = -1.0f;
        break;
    case 1:
        if (hero.v310.w != 0.0f) {
            approach_float(&hero.v310.w, 0.0f, 1.0f);
            *(vu0_q *)&hero.v2E0 = *(vu0_q *)&hero.v310;
            vec_scale(&hero.v2C0, &hero.v2E0, -1.0f);
        } else {
            *(vu0_q *)&hero.v2E0 = *(vu0_q *)&hero.v2C0;
            vec_scale(&hero.v2E0, &hero.v2E0, -1.0f);
        }
        break;
    case 2:
        sign = -1.0f;
        if (hero.vB0.w > 0.0f)
            sign = 1.0f;
        vec_sub_ab(&hero.v2E0, &hero.vB0, &hero.pos);
        vec_set_length(&hero.v2E0, &hero.v2E0, sign);
        break;
    }
    hero.f344.i = 0;
    hero.f348.i = 0;
    hero.f330.i[0] = 0;
    hero.f330.i[1] = 0;
    hero.f328.i[0] = 0;
    hero.f328.i[1] = 0;
    hero.f320.i[0] = 0;
    hero.f320.i[1] = 0;
    if (!(hero.f33C < 0.25f))
        return;
    if (!(hero.state_type == 0 || hero.state_type == 12 ||
          hero.state_type == 9 || hero.state_type == 7 ||
          (hero.state_type == 4 && hero.b46C) ||
          hero.state_type == 1))
        return;
    hero_local_tilt_angles(&hero.v2C0, &work.x);
    if (-0.7853982f < work.y && work.y < 0.7853982f)
        hero.f344.f = work.y;
    if (-0.7853982f < work.x && work.x < 0.7853982f)
        hero.f348.f = work.x;
    for (side = 0; side < 2; side++) {
        angle = 1.5707964f;
        if (side == 1)
            angle = -angle;
        ((SideProbe_005081E0)hero_point_in_front)((char *)&sideStart, 0.2f, angle, 0.45f, 1);
        ((SideProbe_005081E0)hero_point_in_front)((char *)&sideEnd, 0.2f, angle, -0.45f, 1);
        if (coll_line(&sideStart, &sideEnd, 0x22, hero.moby, 0)) {
            if (level_custom_gravity)
                hero.f320.f[side] = gravity_height_at(&coll_result.v20) -
                                        gravity_height_at(&hero.v2F0);
            else
                hero.f320.f[side] = coll_result.v20.z - hero.f338.f;
            if (0.4f < fabs_asm(hero.f320.f[side]))
                hero.f320.f[side] = 0.0f;
            func_0012FE98(&sideNormal, &coll_result.v40);
            hero_local_tilt_angles(&sideNormal, &sideAngles.x);
            if (-0.7853982f < sideAngles.y && sideAngles.y < 0.7853982f)
                hero.f328.f[side] = sideAngles.y;
            if (-0.7853982f < sideAngles.x && sideAngles.x < 0.7853982f)
                hero.f330.f[side] = sideAngles.x;
        } else {
            hero.f320.i[side] = 0;
            hero.f328.f[side] = hero.f344.f;
            hero.f330.f[side] = hero.f348.f;
        }
    }
}
/* localdecomp:end func_L09_005081E0 */
