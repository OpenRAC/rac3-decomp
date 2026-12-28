#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/tyhrranosis_records.h"
#include "structs/globals_gameplay.h"
#include "structs/hero_types.h"

/*
 * NTSC-U version of `hero_ground_probe_tyhrranosis`. Constants changed from PAL to NTSC-U: 100 ->
 * 120.
 */
/* localdecomp:start func_L09_005041C8 */
#include "vu0.h"
extern struct Hero hero_us;
extern struct CollResult coll_result_tyhrranosis_us;
extern s32 level_current_us;
extern s32 D_L09_001D673C_005041C8;
extern s32 hero_hand_blocks_firing(void);
extern void func_L01_004EB918_005041C8(vu0_v4 *, vu0_v4 *, s32, f32, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern s32 coll_hit_footstep_set(void);
extern s32 collision_hit_material_us(void);
extern f32 surface_height_at_us(void *, void *);
extern s32 moby_is_class_500_to_540_us(void *);
extern u8 *moby_damage_record_us(void *);
extern u8 *moby_moving_collision_us(void *);
extern f32 gravity_height_at(void *);
extern f32 vec_distance_us(void *, void *);
extern void func_0012FE98(void *, void *);
extern f32 hero_frame_angle_from_up(void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 vec3_dot_us(void *, void *);
extern f32 approach_float_us(f32 *, f32, f32);
extern void vec_scale_us(void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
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
    struct HeroL09GroundProbeInfo *info;
    s32 alongGravity;
    f32 height;

    (u16)hero_us.air_frames++;
    (u16)hero_us.frames_off_any++;
    hero_us.ground_normal.z = 1.0f;
    (*(GroundProbeHero *)&hero_us).normal.i[0] = 0;
    (*(GroundProbeHero *)&hero_us).normal.i[1] = 0;
    (*(GroundProbeHero *)&hero_us).unk_340.i = 0;
    (*(GroundProbeHero *)&hero_us).unk_338.i = 0;
    qzero(&hero_us.ground_point);
    hero_us.on_no_walk_moby = 0;
    hero_us.ground_clearance = 32.0f;
    hero_us.ground_moby = 0;
    if (hero_us.in_water_frames != 0)
        hero_us.in_water_frames++;
    alongGravity = 1;
    height = hero_us.radius * 2.2f;
    if (hero_us.state_type == 2)
        height = hero_us.radius * 2.9f;
    if (hero_hand_blocks_firing())
        height = 0.0f;
    func_L01_004EB918_005041C8(&rayStart, &rayEnd, alongGravity, height, -48.0f);
    if (coll_line_us(&rayStart, &rayEnd, 2, hero_us.body_moby, 0) == 0)
        goto probed;
    hero_us.ground_sound_class = coll_hit_footstep_set();
    if (coll_result_tyhrranosis_us.moby != 0) {
        hero_us.ground_sound_class = 0;
        if (level_current_us == 2) {
            if (coll_result_tyhrranosis_us.moby->oclass == 0x18C6) hero_us.ground_sound_class = 2;
            if (coll_result_tyhrranosis_us.moby->oclass == 0x18AF) hero_us.ground_sound_class = 2;
        }
        if (level_current_us == 5) {
            if (coll_result_tyhrranosis_us.moby->oclass == 0x1607) hero_us.ground_sound_class = 2;
            if (coll_result_tyhrranosis_us.moby->oclass == 0x1681) hero_us.ground_sound_class = 2;
            if (coll_result_tyhrranosis_us.moby->oclass == 0x15F7) hero_us.ground_sound_class = 2;
            if (coll_result_tyhrranosis_us.moby->oclass == 0x16BB) hero_us.ground_sound_class = 3;
        }
        if (level_current_us == 8) {
            if (coll_result_tyhrranosis_us.moby->oclass == 0x1A44) hero_us.ground_sound_class = 2;
        }
        if (level_current_us == 10) {
            if (coll_result_tyhrranosis_us.moby->oclass == 0x1645) hero_us.ground_sound_class = 3;
            if (coll_result_tyhrranosis_us.moby->oclass == 0x162E) hero_us.ground_sound_class = 1;
        }
        if (level_current_us == 0x15) {
            if (coll_result_tyhrranosis_us.moby->oclass == 0x1BA9) hero_us.ground_sound_class = 3;
        }
    }
    hero_us.ground_type = collision_hit_material_us();
    if (hero_us.ground_type == 0) {
        hero_us.water_height = surface_height_at_us(&coll_result_tyhrranosis_us.pos, &hero_us.water_surface_normal);
        if (hero_us.pos.z < hero_us.water_height && hero_us.in_water_frames <= 0)
            hero_us.in_water_frames = 1;
        if (coll_line_us(&rayStart, &rayEnd, 0x24, hero_us.body_moby, 0) == 0)
            goto probed;
        hero_us.ground_sound_class = coll_hit_footstep_set();
    }
    if (hero_us.ground_type == 13) {
        hero_us.water_height = coll_result_tyhrranosis_us.pos.z;
        rayStart.z = coll_result_tyhrranosis_us.pos.z - 0.01f;
        if (coll_line_us(&rayStart, &rayEnd, 4, hero_us.body_moby, 0) == 0)
            goto probed;
    }
    if (hero_us.ground_type == 3) {
        hero_us.quicksand_height = coll_result_tyhrranosis_us.pos.z;
        rayStart.z = coll_result_tyhrranosis_us.pos.z - 0.01f;
        if (coll_line_us(&rayStart, &rayEnd, 4, hero_us.body_moby, 0) == 0)
            goto probed;
    }
    if (hero_us.ground_type == 11) {
        hero_us.quicksand_height = coll_result_tyhrranosis_us.pos.z;
        goto probed;
    }
    if (coll_result_tyhrranosis_us.moby != 0) {
        if (moby_is_class_500_to_540_us(coll_result_tyhrranosis_us.moby))
            hero_us.on_no_walk_moby = 1;
        info = moby_damage_record_us(coll_result_tyhrranosis_us.moby);
        if (info != 0 && (info->unk_1E & 8))
            hero_us.on_no_walk_moby = 1;
        info = moby_moving_collision_us(coll_result_tyhrranosis_us.moby);
        if (info != 0 && (info->unk_3C & 8))
            hero_us.on_no_walk_moby = 1;
    }
    if (coll_result_tyhrranosis_us.surface > 0) {
        *(vu0_q *)&hero_us.ground_point = *(vu0_q *)&coll_result_tyhrranosis_us.pos;
        hero_us.ground_z = coll_result_tyhrranosis_us.pos.z;
        if (D_L09_001D673C_005041C8)
            hero_us.ground_z = gravity_height_at(&coll_result_tyhrranosis_us.pos);
        hero_us.ground_clearance = vec_distance_us(&hero_us.pos, &hero_us.ground_point);
        hero_us.ground_moby = coll_result_tyhrranosis_us.moby;
        func_0012FE98(&(*(GroundProbeHero *)&hero_us).normal, &coll_result_tyhrranosis_us.normal);
        hero_us.ground_slope = hero_frame_angle_from_up(&coll_result_tyhrranosis_us.normal);
        hero_us.downhill_yaw = fast_atan2_us(coll_result_tyhrranosis_us.normal.x, coll_result_tyhrranosis_us.normal.y);
        vec_sub_ba(&work, &hero_us.ground_point, &hero_us.pos);
        if (0.0f < vec3_dot_us(&work, &(*(GroundProbeHero *)&hero_us).normal))
            hero_us.ground_clearance = -hero_us.ground_clearance;
        if (hero_us.ground_clearance < 0.02f) {
            hero_us.frames_off_any = 0;
            if (hero_us.ground_slope <= DEG_TO_RAD(50.0f) || hero_us.gravity_mode != 0) {
                hero_us.air_frames = 0;
                hero_us.last_landed_moby = coll_result_tyhrranosis_us.moby;
            }
        }
    }
probed:
    if (hero_us.pos.z > hero_us.water_height)
        hero_us.in_water_frames = 0;
    if (hero_us.air_frames != 0) {
        hero_us.ground_frames = 0;
    } else {
        hero_us.ground_frames++;
        hero_us.last_ground = hero_us.ground_point;
        if (hero_was_in_state_within(0x38, 120) == 0)
            hero_us.sink_jump_count = 0;
    }
    qzero(&hero_us.down);
    switch (hero_us.gravity_mode) {
    case 0:
        hero_us.down.z = -1.0f;
        break;
    case 1:
        if (hero_us.gravity_dir_override.w != 0.0f) {
            approach_float_us(&hero_us.gravity_dir_override.w, 0.0f, 1.0f);
            *(vu0_q *)&hero_us.down = *(vu0_q *)&hero_us.gravity_dir_override;
            vec_scale_us(&(*(GroundProbeHero *)&hero_us).normal, &hero_us.down, -1.0f);
        } else {
            *(vu0_q *)&hero_us.down = *(vu0_q *)&(*(GroundProbeHero *)&hero_us).normal;
            vec_scale_us(&hero_us.down, &hero_us.down, -1.0f);
        }
        break;
    case 2:
        sign = -1.0f;
        if (hero_us.gravity_point.w > 0.0f)
            sign = 1.0f;
        vec_sub_ab(&hero_us.down, &hero_us.gravity_point, &hero_us.pos);
        vec_set_length_us(&hero_us.down, &hero_us.down, sign);
        break;
    }
    (*(GroundProbeHero *)&hero_us).unk_344.i = 0;
    (*(GroundProbeHero *)&hero_us).unk_348.i = 0;
    (*(GroundProbeHero *)&hero_us).unk_330.i[0] = 0;
    (*(GroundProbeHero *)&hero_us).unk_330.i[1] = 0;
    (*(GroundProbeHero *)&hero_us).unk_328.i[0] = 0;
    (*(GroundProbeHero *)&hero_us).unk_328.i[1] = 0;
    (*(GroundProbeHero *)&hero_us).unk_320.i[0] = 0;
    (*(GroundProbeHero *)&hero_us).unk_320.i[1] = 0;
    if (hero_us.ground_clearance < 0.25f) {
        if (!(hero_us.state_type == 0 || hero_us.state_type == 12 ||
              hero_us.state_type == 9 || hero_us.state_type == 7 ||
              (hero_us.state_type == 4 && hero_us.landed_frames) ||
              hero_us.state_type == 1))
            return;
        hero_local_tilt_angles(&(*(GroundProbeHero *)&hero_us).normal, &work.x);
        if (-DEG_TO_RAD(45.0f) < work.y && work.y < DEG_TO_RAD(45.0f))
            hero_us.ground_pitch = work.y;
        if (-DEG_TO_RAD(45.0f) < work.x && work.x < DEG_TO_RAD(45.0f))
            hero_us.ground_roll = work.x;
        for (side = 0; side < 2; side++) {
            angle = DEG_TO_RAD(90.0f);
            if (side == 1)
                angle = -angle;
            ((SideProbe_005081E0)hero_point_in_front)((char *)&sideStart, 0.2f, angle, 0.45f, 1);
            ((SideProbe_005081E0)hero_point_in_front)((char *)&sideEnd, 0.2f, angle, -0.45f, 1);
            if (coll_line_us(&sideStart, &sideEnd, 0x22, hero_us.body_moby, 0)) {
                if (D_L09_001D673C_005041C8)
                    (*(GroundProbeHero *)&hero_us).unk_320.f[side] = gravity_height_at(&coll_result_tyhrranosis_us.pos) -
                                            gravity_height_at(&hero_us.ground_point);
                else
                    (*(GroundProbeHero *)&hero_us).unk_320.f[side] = coll_result_tyhrranosis_us.pos.z - hero_us.ground_z;
                if (0.4f < fabs_asm((*(GroundProbeHero *)&hero_us).unk_320.f[side]))
                    (*(GroundProbeHero *)&hero_us).unk_320.f[side] = 0.0f;
                func_0012FE98(&sideNormal, &coll_result_tyhrranosis_us.normal);
                hero_local_tilt_angles(&sideNormal, &sideAngles.x);
                if (-DEG_TO_RAD(45.0f) < sideAngles.y && sideAngles.y < DEG_TO_RAD(45.0f))
                    (*(GroundProbeHero *)&hero_us).unk_328.f[side] = sideAngles.y;
                if (-DEG_TO_RAD(45.0f) < sideAngles.x && sideAngles.x < DEG_TO_RAD(45.0f))
                    (*(GroundProbeHero *)&hero_us).unk_330.f[side] = sideAngles.x;
            } else {
                (*(GroundProbeHero *)&hero_us).unk_320.i[side] = 0;
                (*(GroundProbeHero *)&hero_us).unk_328.f[side] = hero_us.ground_pitch;
                (*(GroundProbeHero *)&hero_us).unk_330.f[side] = hero_us.ground_roll;
            }
        }
    }
}
/* localdecomp:end func_L09_005041C8 */
