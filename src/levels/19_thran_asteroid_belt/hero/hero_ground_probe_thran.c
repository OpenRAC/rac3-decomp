#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/thran_asteroid_belt_records.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L19_004E3CB8 */
#include "vu0.h"
typedef union {
    f32 f;
    s32 i;
} GroundProbeFloatBits;
typedef union {
    f32 f[2];
    s32 i[2];
} GroundProbeSidePair;
typedef union {
    s16 s;
    u16 u;
} GroundProbeCounter;
typedef union {
    f32 f[4];
    s32 i[4];
} GroundProbeNormal;
typedef struct {
    u8 pad0[0x80];
    vu0_v4 pos;                         /* 0x80 */
    u8 pad90[0x20];
    vu0_v4 unk_B0;                         /* 0xB0: gravity point, w > 0 pulls towards it */
    u8 padC0[0x284 - 0xC0];
    f32 unk_284;                           /* 0x284: capsule radius */
    u8 pad288[0x2C0 - 0x288];
    GroundProbeNormal normal;                 /* 0x2C0: ground normal */
    vu0_v4 water_surface_normal;                        /* 0x2D0: water normal */
    vu0_v4 down;                        /* 0x2E0: gravity direction */
    vu0_v4 ground_point;                        /* 0x2F0: ground point */
    vu0_v4 last_ground;                        /* 0x300: last ground point */
    vu0_v4 gravity_dir_override;                        /* 0x310: gravity override, used while w != 0 */
    GroundProbeSidePair unk_320;            /* 0x320: side heights */
    GroundProbeSidePair unk_328;            /* 0x328: side tilts y */
    GroundProbeSidePair unk_330;            /* 0x330: side tilts x */
    GroundProbeFloatBits unk_338;            /* 0x338: ground z */
    f32 ground_clearance;                           /* 0x33C: ground distance */
    GroundProbeFloatBits unk_340;            /* 0x340: ground slope */
    GroundProbeFloatBits unk_344;            /* 0x344: ground tilt y */
    GroundProbeFloatBits unk_348;            /* 0x348: ground tilt x */
    f32 downhill_yaw;                           /* 0x34C: downhill yaw */
    f32 water_height;                           /* 0x350: water surface z */
    f32 quicksand_height;
    s32 in_water_frames;                           /* 0x358: frames in water */
    void *ground_moby;                         /* 0x35C: ground moby */
    s32 ground_frames;                           /* 0x360: frames on the ground */
    u8 pad364[6];
    s16 unk_36A;                           /* 0x36A */
    GroundProbeCounter unk_36C;            /* 0x36C: frames off the ground */
    GroundProbeCounter unk_36E;            /* 0x36E: frames in the air */
    u8 pad370[0x46C - 0x370];
    u8 landed_frames;
    u8 pad46D[0xBF0 - 0x46D];
    void *last_landed_moby;                         /* 0xBF0: last landed moby */
    u8 padBF4[0x1470 - 0xBF4];
    s16 ground_type;                          /* 0x1470: ground type */
    u8 pad1472[0x147F - 0x1472];
    u8 ground_sound_class;                           /* 0x147F: ground sound class */
    u8 pad1480[0x1B70 - 0x1480];
    s32 unk_1B70;                          /* 0x1B70 */
    u8 pad1B74[0x25C0 - 0x1B74];
    void *moby;                         /* 0x25C0 */
    s32 state;
    u8 pad25C8[4];
    s32 state_type;                     /* 0x25CC: control mode */
    u8 pad25D0[0x25F4 - 0x25D0];
    u8 mode;                            /* 0x25F4: gravity mode */
} GroundProbeHero;
extern struct Hero hero;
extern struct CollResult coll_hit_result;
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
extern void hero_local_tilt_angles(vu0_v4 *, f32 *);
extern void hero_point_in_front(char *target, s32 add_position, f32 magnitude, f32 angle, f32 height);
/* the side probes call `hero_point_in_front` with rac2's parameter order (func_L00_002D3638(void *,
 * float, float, float, int)): the same registers under the EABI, and only this order gives
 * retail's argument moves */
typedef void (*SideProbe_004E3CB8)(char *target, f32 magnitude, f32 angle, f32 height, s32 add_position);

/* from rac2-decomp's func_L01_002B5218 (the hero's ground probe) */
void hero_ground_probe_thran(void) {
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
    struct HeroGroundProbeThranInfo *info;
    s32 alongGravity;
    f32 height;

    (u16)hero.air_frames++;
    (u16)hero.frames_off_any++;
    hero.ground_normal.z = 1.0f;
    (*(GroundProbeHero *)&hero).normal.i[0] = 0;
    (*(GroundProbeHero *)&hero).normal.i[1] = 0;
    (*(GroundProbeHero *)&hero).unk_340.i = 0;
    (*(GroundProbeHero *)&hero).unk_338.i = 0;
    qzero(&hero.ground_point);
    hero.on_no_walk_moby = 0;
    hero.ground_clearance = 32.0f;
    hero.ground_moby = 0;
    if (hero.in_water_frames != 0)
        hero.in_water_frames++;
    alongGravity = 1;
    height = hero.radius * 2.2f;
    if (hero.state_type == 2)
        height = hero.radius * 2.9f;
    if (hero_hand_blocks_firing())
        height = 0.0f;
    hero_vertical_probe_points(&rayStart, &rayEnd, alongGravity, height, -48.0f);
    if (coll_line(&rayStart, &rayEnd, 2, hero.body_moby, 0) == 0)
        goto probed;
    hero.ground_sound_class = coll_hit_footstep_set();
    if (coll_hit_result.moby != 0) {
        hero.ground_sound_class = 0;
        if (level_current == 2) {
            if (coll_hit_result.moby->oclass == 0x18C6) hero.ground_sound_class = 2;
            if (coll_hit_result.moby->oclass == 0x18AF) hero.ground_sound_class = 2;
        }
        if (level_current == 5) {
            if (coll_hit_result.moby->oclass == 0x1607) hero.ground_sound_class = 2;
            if (coll_hit_result.moby->oclass == 0x1681) hero.ground_sound_class = 2;
            if (coll_hit_result.moby->oclass == 0x15F7) hero.ground_sound_class = 2;
            if (coll_hit_result.moby->oclass == 0x16BB) hero.ground_sound_class = 3;
        }
        if (level_current == 8) {
            if (coll_hit_result.moby->oclass == 0x1A44) hero.ground_sound_class = 2;
        }
        if (level_current == 10) {
            if (coll_hit_result.moby->oclass == 0x1645) hero.ground_sound_class = 3;
            if (coll_hit_result.moby->oclass == 0x162E) hero.ground_sound_class = 1;
        }
        if (level_current == 0x15) {
            if (coll_hit_result.moby->oclass == 0x1BA9) hero.ground_sound_class = 3;
        }
    }
    hero.ground_type = collision_hit_material();
    if (hero.ground_type == 0) {
        hero.water_height = surface_height_at(&coll_hit_result.pos, &hero.water_surface_normal);
        if (hero.pos.z < hero.water_height && hero.in_water_frames <= 0)
            hero.in_water_frames = 1;
        if (coll_line(&rayStart, &rayEnd, 0x24, hero.body_moby, 0) == 0)
            goto probed;
        hero.ground_sound_class = coll_hit_footstep_set();
    }
    if (hero.ground_type == 13) {
        hero.water_height = coll_hit_result.pos.z;
        rayStart.z = coll_hit_result.pos.z - 0.01f;
        if (coll_line(&rayStart, &rayEnd, 4, hero.body_moby, 0) == 0)
            goto probed;
    }
    if (hero.ground_type == 11) {
        hero.quicksand_height = coll_hit_result.pos.z;
        goto probed;
    }
    if (hero.ground_type == 1) {
        if ((u32)(hero.state - 0x7E) < 2)
            goto probed;
    }
    if (coll_hit_result.moby != 0) {
        if (moby_is_class_500_to_540(coll_hit_result.moby))
            hero.on_no_walk_moby = 1;
        info = moby_damage_record(coll_hit_result.moby);
        if (info != 0 && (info->unk_1E & 8))
            hero.on_no_walk_moby = 1;
        info = moby_moving_collision(coll_hit_result.moby);
        if (info != 0 && (info->unk_3C & 8))
            hero.on_no_walk_moby = 1;
    }
    if (coll_hit_result.surface > 0) {
        *(vu0_q *)&hero.ground_point = *(vu0_q *)&coll_hit_result.pos;
        hero.ground_z = coll_hit_result.pos.z;
        if (level_custom_gravity)
            hero.ground_z = gravity_height_at(&coll_hit_result.pos);
        hero.ground_clearance = vec_distance(&hero.pos, &hero.ground_point);
        hero.ground_moby = coll_hit_result.moby;
        func_0012FE98(&(*(GroundProbeHero *)&hero).normal, &coll_hit_result.normal);
        hero.ground_slope = hero_frame_angle_from_up(&coll_hit_result.normal);
        hero.downhill_yaw = fast_atan2(coll_hit_result.normal.x, coll_hit_result.normal.y);
        vec_sub_ba(&work, &hero.ground_point, &hero.pos);
        if (0.0f < vec3_dot(&work, &(*(GroundProbeHero *)&hero).normal))
            hero.ground_clearance = -hero.ground_clearance;
        if (hero.ground_clearance < 0.02f) {
            hero.frames_off_any = 0;
            if (hero.ground_slope <= DEG_TO_RAD(50.0f) || hero.gravity_mode != 0) {
                hero.air_frames = 0;
                hero.last_landed_moby = coll_hit_result.moby;
            }
        }
    }
probed:
    if (hero.pos.z > hero.water_height)
        hero.in_water_frames = 0;
    if (hero.air_frames != 0) {
        hero.ground_frames = 0;
    } else {
        hero.ground_frames++;
        hero.last_ground = hero.ground_point;
    }
    qzero(&hero.down);
    switch (hero.gravity_mode) {
    case 0:
        hero.down.z = -1.0f;
        break;
    case 1:
        if (hero.gravity_dir_override.w != 0.0f) {
            approach_float(&hero.gravity_dir_override.w, 0.0f, 1.0f);
            *(vu0_q *)&hero.down = *(vu0_q *)&hero.gravity_dir_override;
            vec_scale(&(*(GroundProbeHero *)&hero).normal, &hero.down, -1.0f);
        } else {
            *(vu0_q *)&hero.down = *(vu0_q *)&(*(GroundProbeHero *)&hero).normal;
            vec_scale(&hero.down, &hero.down, -1.0f);
        }
        break;
    case 2:
        sign = -1.0f;
        if (hero.gravity_point.w > 0.0f)
            sign = 1.0f;
        vec_sub_ab(&hero.down, &hero.gravity_point, &hero.pos);
        vec_set_length(&hero.down, &hero.down, sign);
        break;
    }
    (*(GroundProbeHero *)&hero).unk_344.i = 0;
    (*(GroundProbeHero *)&hero).unk_348.i = 0;
    (*(GroundProbeHero *)&hero).unk_330.i[0] = 0;
    (*(GroundProbeHero *)&hero).unk_330.i[1] = 0;
    (*(GroundProbeHero *)&hero).unk_328.i[0] = 0;
    (*(GroundProbeHero *)&hero).unk_328.i[1] = 0;
    (*(GroundProbeHero *)&hero).unk_320.i[0] = 0;
    (*(GroundProbeHero *)&hero).unk_320.i[1] = 0;
    if (hero.ground_clearance < 0.25f) {
        if (!(hero.state_type == 0 || hero.state_type == 12 ||
              hero.state_type == 9 || hero.state_type == 7 ||
              (hero.state_type == 4 && hero.landed_frames) ||
              hero.state_type == 1))
            return;
        hero_local_tilt_angles(&(*(GroundProbeHero *)&hero).normal, &work.x);
        if (-DEG_TO_RAD(45.0f) < work.y && work.y < DEG_TO_RAD(45.0f))
            hero.ground_pitch = work.y;
        if (-DEG_TO_RAD(45.0f) < work.x && work.x < DEG_TO_RAD(45.0f))
            hero.ground_roll = work.x;
        for (side = 0; side < 2; side++) {
            angle = DEG_TO_RAD(90.0f);
            if (side == 1)
                angle = -angle;
            ((SideProbe_004E3CB8)hero_point_in_front)((char *)&sideStart, 0.2f, angle, 0.45f, 1);
            ((SideProbe_004E3CB8)hero_point_in_front)((char *)&sideEnd, 0.2f, angle, -0.45f, 1);
            if (coll_line(&sideStart, &sideEnd, 0x22, hero.body_moby, 0)) {
                if (level_custom_gravity)
                    (*(GroundProbeHero *)&hero).unk_320.f[side] = gravity_height_at(&coll_hit_result.pos) -
                                            gravity_height_at(&hero.ground_point);
                else
                    (*(GroundProbeHero *)&hero).unk_320.f[side] = coll_hit_result.pos.z - hero.ground_z;
                if (0.4f < fabs_asm((*(GroundProbeHero *)&hero).unk_320.f[side]))
                    (*(GroundProbeHero *)&hero).unk_320.f[side] = 0.0f;
                func_0012FE98(&sideNormal, &coll_hit_result.normal);
                hero_local_tilt_angles(&sideNormal, &sideAngles.x);
                if (-DEG_TO_RAD(45.0f) < sideAngles.y && sideAngles.y < DEG_TO_RAD(45.0f))
                    (*(GroundProbeHero *)&hero).unk_328.f[side] = sideAngles.y;
                if (-DEG_TO_RAD(45.0f) < sideAngles.x && sideAngles.x < DEG_TO_RAD(45.0f))
                    (*(GroundProbeHero *)&hero).unk_330.f[side] = sideAngles.x;
            } else {
                (*(GroundProbeHero *)&hero).unk_320.i[side] = 0;
                (*(GroundProbeHero *)&hero).unk_328.f[side] = hero.ground_pitch;
                (*(GroundProbeHero *)&hero).unk_330.f[side] = hero.ground_roll;
            }
        }
    }
}
/* localdecomp:end func_L19_004E3CB8 */
