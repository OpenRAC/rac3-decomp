#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/tyhrranosis_records.h"
#include "structs/globals_gameplay.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L09_005081E0 */
#include "vu0.h"
extern struct Hero hero;
extern struct CollResult coll_result;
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
    struct HeroGroundProbeTyhrranosisInfo *info;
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
    if (coll_result.moby != 0) {
        hero.ground_sound_class = 0;
        if (level_current == 2) {
            if (coll_result.moby->oclass == 0x18C6) hero.ground_sound_class = 2;
            if (coll_result.moby->oclass == 0x18AF) hero.ground_sound_class = 2;
        }
        if (level_current == 5) {
            if (coll_result.moby->oclass == 0x1607) hero.ground_sound_class = 2;
            if (coll_result.moby->oclass == 0x1681) hero.ground_sound_class = 2;
            if (coll_result.moby->oclass == 0x15F7) hero.ground_sound_class = 2;
            if (coll_result.moby->oclass == 0x16BB) hero.ground_sound_class = 3;
        }
        if (level_current == 8) {
            if (coll_result.moby->oclass == 0x1A44) hero.ground_sound_class = 2;
        }
        if (level_current == 10) {
            if (coll_result.moby->oclass == 0x1645) hero.ground_sound_class = 3;
            if (coll_result.moby->oclass == 0x162E) hero.ground_sound_class = 1;
        }
        if (level_current == 0x15) {
            if (coll_result.moby->oclass == 0x1BA9) hero.ground_sound_class = 3;
        }
    }
    hero.ground_type = collision_hit_material();
    if (hero.ground_type == 0) {
        hero.water_height = surface_height_at(&coll_result.pos, &hero.water_surface_normal);
        if (hero.pos.z < hero.water_height && hero.in_water_frames <= 0)
            hero.in_water_frames = 1;
        if (coll_line(&rayStart, &rayEnd, 0x24, hero.body_moby, 0) == 0)
            goto probed;
        hero.ground_sound_class = coll_hit_footstep_set();
    }
    if (hero.ground_type == 13) {
        hero.water_height = coll_result.pos.z;
        rayStart.z = coll_result.pos.z - 0.01f;
        if (coll_line(&rayStart, &rayEnd, 4, hero.body_moby, 0) == 0)
            goto probed;
    }
    if (hero.ground_type == 3) {
        hero.quicksand_height = coll_result.pos.z;
        rayStart.z = coll_result.pos.z - 0.01f;
        if (coll_line(&rayStart, &rayEnd, 4, hero.body_moby, 0) == 0)
            goto probed;
    }
    if (hero.ground_type == 11) {
        hero.quicksand_height = coll_result.pos.z;
        goto probed;
    }
    if (coll_result.moby != 0) {
        if (moby_is_class_500_to_540(coll_result.moby))
            hero.on_no_walk_moby = 1;
        info = moby_damage_record(coll_result.moby);
        if (info != 0 && (info->unk_1E & 8))
            hero.on_no_walk_moby = 1;
        info = moby_moving_collision(coll_result.moby);
        if (info != 0 && (info->unk_3C & 8))
            hero.on_no_walk_moby = 1;
    }
    if (coll_result.surface > 0) {
        *(vu0_q *)&hero.ground_point = *(vu0_q *)&coll_result.pos;
        hero.ground_z = coll_result.pos.z;
        if (level_custom_gravity)
            hero.ground_z = gravity_height_at(&coll_result.pos);
        hero.ground_clearance = vec_distance(&hero.pos, &hero.ground_point);
        hero.ground_moby = coll_result.moby;
        func_0012FE98(&(*(GroundProbeHero *)&hero).normal, &coll_result.normal);
        hero.ground_slope = hero_frame_angle_from_up(&coll_result.normal);
        hero.downhill_yaw = fast_atan2(coll_result.normal.x, coll_result.normal.y);
        vec_sub_ba(&work, &hero.ground_point, &hero.pos);
        if (0.0f < vec3_dot(&work, &(*(GroundProbeHero *)&hero).normal))
            hero.ground_clearance = -hero.ground_clearance;
        if (hero.ground_clearance < 0.02f) {
            hero.frames_off_any = 0;
            if (hero.ground_slope <= 0.87266463f || hero.gravity_mode != 0) {
                hero.air_frames = 0;
                hero.last_landed_moby = coll_result.moby;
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
        if (hero_was_in_state_within(0x38, 100) == 0)
            hero.sink_jump_count = 0;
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
    if (!(hero.ground_clearance < 0.25f))
        return;
    if (!(hero.state_type == 0 || hero.state_type == 12 ||
          hero.state_type == 9 || hero.state_type == 7 ||
          (hero.state_type == 4 && hero.landed_frames) ||
          hero.state_type == 1))
        return;
    hero_local_tilt_angles(&(*(GroundProbeHero *)&hero).normal, &work.x);
    if (-0.7853982f < work.y && work.y < 0.7853982f)
        hero.ground_pitch = work.y;
    if (-0.7853982f < work.x && work.x < 0.7853982f)
        hero.ground_roll = work.x;
    for (side = 0; side < 2; side++) {
        angle = 1.5707964f;
        if (side == 1)
            angle = -angle;
        ((SideProbe_005081E0)hero_point_in_front)((char *)&sideStart, 0.2f, angle, 0.45f, 1);
        ((SideProbe_005081E0)hero_point_in_front)((char *)&sideEnd, 0.2f, angle, -0.45f, 1);
        if (coll_line(&sideStart, &sideEnd, 0x22, hero.body_moby, 0)) {
            if (level_custom_gravity)
                (*(GroundProbeHero *)&hero).unk_320.f[side] = gravity_height_at(&coll_result.pos) -
                                        gravity_height_at(&hero.ground_point);
            else
                (*(GroundProbeHero *)&hero).unk_320.f[side] = coll_result.pos.z - hero.ground_z;
            if (0.4f < fabs_asm((*(GroundProbeHero *)&hero).unk_320.f[side]))
                (*(GroundProbeHero *)&hero).unk_320.f[side] = 0.0f;
            func_0012FE98(&sideNormal, &coll_result.normal);
            hero_local_tilt_angles(&sideNormal, &sideAngles.x);
            if (-0.7853982f < sideAngles.y && sideAngles.y < 0.7853982f)
                (*(GroundProbeHero *)&hero).unk_328.f[side] = sideAngles.y;
            if (-0.7853982f < sideAngles.x && sideAngles.x < 0.7853982f)
                (*(GroundProbeHero *)&hero).unk_330.f[side] = sideAngles.x;
        } else {
            (*(GroundProbeHero *)&hero).unk_320.i[side] = 0;
            (*(GroundProbeHero *)&hero).unk_328.f[side] = hero.ground_pitch;
            (*(GroundProbeHero *)&hero).unk_330.f[side] = hero.ground_roll;
        }
    }
}
/* localdecomp:end func_L09_005081E0 */
