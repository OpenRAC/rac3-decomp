#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/variants/levels/shared/hero/hero_wall_slide.h"
#include "pvars/shared_hero.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_hero_records.h"
#include "structs/shared_ui_records.h"
#include "structs/sound.h"
#include "structs/globals_camera.h"
#include "structs/globals_gameplay.h"
#include "structs/pad.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L01_004EF3A8 */
#include "vu0.h"
extern struct CollResult coll_result_3A8[] __asm__("D_L01_001EAA00");
extern u8 hero_intended_velocity[];
extern s32 collision_hit_count[];
extern struct Hero hero_004EF3A8;


/* Probes along the direction of the hero's intended velocity and, against a surface steeper than
   50 degrees or of material 8 or 12, removes the part of the velocity that points into it. A
   nonzero force probes straight ahead even when he is barely moving. */
void hero_wall_slide(s32 force) {
    extern f32 hero_frame_length_xy(void *);
    extern void hero_point_local(void *, s32, f32, f32, f32);
    extern void hero_point_local_3A8b(void *, f32, f32, s32, f32) __asm__("func_L01_005110E8");
    extern f32 vec_length_xy(void *);
    extern void vec_set_length(void *, void *, f32);
    extern void hero_set_up_component(void *, void *, f32);
    extern void vec_scale(Vec4_3A8 *, Vec4_3A8 *, f32);
    extern s32 coll_line(void *, void *, s32, void *, void *);
    extern s32 collision_hit_material(void);
    extern f32 hero_frame_angle_from_up(void *);
    extern f32 vec3_dot(void *, void *);
    vu0_v4 probe_start, probe_end, low_start, low_probe_end;
    struct Hero *ratchet;
    struct HeroWallSlideHeroBase *hero_base;
    f32 probe_height, reach;
    f32 wall_angle;
    f32 zero = 0.0f;
    s32 low_material;
    if (hero_frame_length_xy(hero_intended_velocity) < 0.002f) return;
    hero_base = (struct HeroWallSlideHeroBase *)(hero_intended_velocity - 0xF0);
    probe_height = 0.395f;
    reach = 0.5f;
    if ((u32)(hero_base->state_type - 17) < 2) {
        probe_height = 0.0f;
        reach = 0.7f;
    } else if (hero_base->body_kind == 1) {
        probe_height = 0.35f;
        reach = 0.27f;
    }
    hero_point_local(&probe_start, 1, 0.0f, 0.0f, probe_height);
    hero_point_local_3A8b(&low_start, zero, zero, 1, probe_height * 0.3f);
    if (force || vec_length_xy(hero_intended_velocity) < 0.01f) {
        vec_set_length(&probe_end, &hero_004EF3A8, reach);
        vec_set_length(&low_probe_end, &hero_004EF3A8, reach * 1.4f);
    } else {
        hero_set_up_component(&probe_end, hero_intended_velocity, 0.0f);
        vec_set_length(&probe_end, &probe_end, reach);
        vec_scale((Vec4_3A8 *)&low_probe_end, (Vec4_3A8 *)&probe_end, 1.4f);
    }
    vec_add_ba(&probe_end, &probe_end, &probe_start);
    vec_add_ab(&low_probe_end, &low_probe_end, &low_start);
    low_material = -1;
    if (coll_line(&low_start, &low_probe_end, 2, hero_004EF3A8.body_moby, 0) && collision_hit_count[0] > 0)
        low_material = collision_hit_material();
    wall_angle = 0.0f;
    if (coll_line(&probe_start, &probe_end, 2, hero_004EF3A8.body_moby, 0) && coll_result_3A8[0].surface > 0)
        wall_angle = hero_frame_angle_from_up(&coll_result_3A8[0].normal);
    if (wall_angle >= 0.87266463f || low_material == 8 || low_material == 12) {
        f32 into_wall;
        u8 *hit = (u8 *)coll_result_3A8;
        ratchet = &hero_004EF3A8;
        *(s32 *)&ratchet->moby_stood_on = ((HeroWallSlideHit *)hit)->moby_stood_on;
        hero_set_up_component(hit + 0x40, hit + 0x40, 0.0f);
        vec_set_length(hit + 0x40, hit + 0x40, 1.0f);
        into_wall = vec3_dot(hit + 0x40, &ratchet->intended_vel);
        if (into_wall < 0.0f) {
            vec_scale((Vec4_3A8 *)(hit + 0x40), (Vec4_3A8 *)(hit + 0x40), -into_wall);
            vec_add_ba(&ratchet->intended_vel, &ratchet->intended_vel, hit + 0x40);
        }
    }
}
/* localdecomp:end func_L01_004EF3A8 */

/* localdecomp:start func_L01_004EF6F0 */
#include "vu0.h"
extern s32 level_custom_gravity;
extern vu0_q hero_position[];
extern u8 hero_gravity_down[];
extern s32 hero_moby[];
extern void vec_set_length(void *, void *, f32);
extern void coll_segment_clip_positive(void *, void *);
/* Builds the two ends of a vertical probe around the hero: top is height above and bottom is
   depth from his position (depth is usually negative). With along_hero_up set the offsets follow
   his up axis or the level's gravity; otherwise they are along world z and bottom is kept at z
   >= 0. */
void hero_vertical_probe_points(vu0_v4 *top, vu0_v4 *bottom, s32 along_hero_up, f32 height, f32 depth) {
    vu0_v4 offset, copy;
    if (along_hero_up) {
        if (level_custom_gravity) vec_set_length(&offset, hero_gravity_down, -depth);
        else vec_set_length(&offset, (u8 *)hero_moby[0] + 0xE0, depth);
        vec_add_ba(bottom, hero_position, &offset);
        if (level_custom_gravity)
            vec_set_length(&offset, (u8 *)hero_position + 0x260, -height);
        else
            vec_set_length(&offset, ((struct LevelUpEffectHeroPickupPoint *)hero_position)->unk_2540 + 0xE0, height);
        vec_add_ba(top, hero_position, &offset);
        copy = *top;
        coll_segment_clip_positive(&copy, bottom);
    } else {
        *(vu0_q *)bottom = hero_position[0];
        offset = *bottom;
        bottom->z += depth;
        if (bottom->z < 0.0f) bottom->z = 0.0f;
        *(vu0_q *)top = *(vu0_q *)&offset;
        top->z += height;
    }
}
/* localdecomp:end func_L01_004EF6F0 */

/* localdecomp:start func_L01_004EF840 */
typedef struct {
    /* 0x0000 */ u8 unk_00[0x80];
    /* 0x0080 */ vu0_v4 position;
    /* 0x0090 */ u8 unk_90[0xB0 - 0x90];
    /* 0x00B0 */ vu0_v4 gravity_point;
    /* 0x00C0 */ u8 unk_C0[0x284 - 0xC0];
    /* 0x0284 */ f32 body_radius;
    /* 0x0288 */ u8 unk_288[0x2C0 - 0x288];
    /* 0x02C0 */ vu0_v4 ground_normal;
    /* 0x02D0 */ vu0_v4 water_surface_normal;
    /* 0x02E0 */ vu0_v4 gravity_down;
    /* 0x02F0 */ vu0_v4 ground_point;
    /* 0x0300 */ vu0_v4 last_ground_point;
    /* 0x0310 */ vu0_v4 gravity_dir_override;
    /* 0x0320 */ f32 foot_height[2];
    /* 0x0328 */ f32 foot_pitch[2];
    /* 0x0330 */ f32 foot_roll[2];
    /* 0x0338 */ f32 ground_height;
    /* 0x033C */ f32 ground_clearance;
    /* 0x0340 */ f32 ground_slope;
    /* 0x0344 */ f32 ground_pitch;
    /* 0x0348 */ f32 ground_roll;
    /* 0x034C */ f32 downhill_yaw;
    /* 0x0350 */ f32 water_height;
    /* 0x0354 */ f32 quicksand_height;
    /* 0x0358 */ s32 in_water_frames;
    /* 0x035C */ u8 *standing_moby;
    /* 0x0360 */ s32 grounded_frames;
    /* 0x0364 */ u8 unk_364[0x36A - 0x364];
    /* 0x036A */ s16 on_no_walk_moby;
    /* 0x036C */ s16 frames_off_any;
    /* 0x036E */ s16 airborne_frames;
    /* 0x0370 */ u8 unk_370[0x46C - 0x370];
    /* 0x046C */ u8 landed_frames;
    /* 0x046D */ u8 unk_46D[0xBF0 - 0x46D];
    /* 0x0BF0 */ u8 *last_standing_moby;
    /* 0x0BF4 */ u8 unk_BF4[0x1470 - 0xBF4];
    /* 0x1470 */ s16 ground_material;
    /* 0x1472 */ u8 unk_1472[0x147F - 0x1472];
    /* 0x147F */ u8 footstep_set;
    /* 0x1480 */ u8 unk_1480[0x1B70 - 0x1480];
    /* 0x1B70 */ s32 sink_jump_count;
    /* 0x1B74 */ u8 unk_1B74[0x25C0 - 0x1B74];
    /* 0x25C0 */ void *moby;
    /* 0x25C4 */ s32 state;
    /* 0x25C8 */ u8 unk_25C8[4];
    /* 0x25CC */ s32 state_type;
    /* 0x25D0 */ u8 unk_25D0[0x25F4 - 0x25D0];
    /* 0x25F4 */ u8 gravity_mode;
} Hero;
extern s32 level_current;
static __inline__ void vec_sub_ba_004EF840(void *d, struct VecSubBaVars *a, struct VecSubBaVars *b) {
    vu0_q qa, qb;
    __asm__("lqc2 %1, %3\n\tlqc2 %0, %2\n\tvsub.xyz %0, %0, %1"
            : "=&j"(qa), "=&j"(qb)
            : "m"(a->velocity), "m"(b->velocity));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(qa));
}
/* Casts down for the ground under the hero and records what it finds: the ground point, height
   above it, normal and slope, material, the moby stood on and the footstep sound set. Then
   updates the gravity-down vector and, when close to the ground, probes either side to get each
   foot's height and tilt. */
void hero_ground_probe(void) {
    extern s32 hero_hand_blocks_firing(void);
    extern void hero_vertical_probe_points(vu0_v4 *, vu0_v4 *, s32, f32, f32);
    extern s32 coll_line(void *, void *, s32, void *, void *);
    extern s32 coll_hit_footstep_set(void);
    extern s32 collision_hit_material(void);
    extern f32 surface_height_at(void *, void *);
    extern s32 moby_is_class_500_to_540(void *);
    extern void *moby_damage_record(void *);
    extern void *moby_moving_collision(void *);
    extern f32 gravity_height_at(void *);
    extern f32 vec_distance(void *, void *);
    extern void func_0012FE98(void *, void *);
    extern f32 hero_frame_angle_from_up(void *);
    extern f32 fast_atan2(f32, f32);
    extern f32 vec3_dot(void *, void *);
    extern s32 hero_was_in_state_within(s32, s32);
    extern void approach_float(f32 *, f32, f32);
    extern void vec_scale(Vec4_3A8 *, Vec4_3A8 *, f32);
    extern void hero_local_tilt_angles(vu0_v4 *, f32 *);
    extern void hero_point_in_front(void *, f32, f32, f32, s32);
    vu0_v4 probe_bottom, probe_top, scratch, side_top, side_bottom, side_angles, side_normal;
    f32 probe_height;
    hero_004EF3A8.air_frames++;
    hero_004EF3A8.frames_off_any++;
    qzero(&hero_004EF3A8.ground_point);
    hero_004EF3A8.ground_normal.x = 0.0f;
    hero_004EF3A8.ground_normal.y = 0.0f;
    hero_004EF3A8.ground_normal.z = 1.0f;
    hero_004EF3A8.ground_slope = 0.0f;
    hero_004EF3A8.ground_z = 0.0f;
    hero_004EF3A8.ground_clearance = 32.0f;
    hero_004EF3A8.on_no_walk_moby = 0;
    hero_004EF3A8.ground_moby = 0;
    if (hero_004EF3A8.in_water_frames != 0)
        hero_004EF3A8.in_water_frames++;
    probe_height = hero_004EF3A8.radius * 2.2f;
    if (hero_004EF3A8.state_type == 2)
        probe_height = hero_004EF3A8.radius * 2.9f;
    if (hero_hand_blocks_firing()) probe_height = 0.0f;
    hero_vertical_probe_points(&probe_top, &probe_bottom, 1, probe_height, -48.0f);
    if (coll_line(&probe_top, &probe_bottom, 2, hero_004EF3A8.body_moby, 0)) {
        hero_004EF3A8.ground_sound_class = coll_hit_footstep_set();
        if (((CollisionHit *)coll_result_3A8)->moby != 0) {
            hero_004EF3A8.ground_sound_class = 0;
            if (level_current == 2) {
                if (((struct Moby *)((CollisionHit *)coll_result_3A8)->moby)->oclass == 0x18C6)
                    hero_004EF3A8.ground_sound_class = 2;
                if (((struct Moby *)((CollisionHit *)coll_result_3A8)->moby)->oclass == 0x18AF)
                    hero_004EF3A8.ground_sound_class = 2;
            }
            if (level_current == 5) {
                if (((struct Moby *)((CollisionHit *)coll_result_3A8)->moby)->oclass == 0x1607)
                    hero_004EF3A8.ground_sound_class = 2;
                if (((struct Moby *)((CollisionHit *)coll_result_3A8)->moby)->oclass == 0x1681)
                    hero_004EF3A8.ground_sound_class = 2;
                if (((struct Moby *)((CollisionHit *)coll_result_3A8)->moby)->oclass == 0x15F7)
                    hero_004EF3A8.ground_sound_class = 2;
                if (((struct Moby *)((CollisionHit *)coll_result_3A8)->moby)->oclass == 0x16BB)
                    hero_004EF3A8.ground_sound_class = 3;
            }
            if (level_current == 8) {
                if (((struct Moby *)((CollisionHit *)coll_result_3A8)->moby)->oclass == 0x1A44)
                    hero_004EF3A8.ground_sound_class = 2;
            }
            if (level_current == 10) {
                if (((struct Moby *)((CollisionHit *)coll_result_3A8)->moby)->oclass == 0x1645)
                    hero_004EF3A8.ground_sound_class = 3;
                if (((struct Moby *)((CollisionHit *)coll_result_3A8)->moby)->oclass == 0x162E)
                    hero_004EF3A8.ground_sound_class = 1;
            }
            if (level_current == 21) {
                if (((struct Moby *)((CollisionHit *)coll_result_3A8)->moby)->oclass == 0x1BA9)
                    hero_004EF3A8.ground_sound_class = 3;
            }
        }
        hero_004EF3A8.ground_type = collision_hit_material();
        if (hero_004EF3A8.ground_type == 0) {
            hero_004EF3A8.water_height = surface_height_at(&((CollisionHit *)coll_result_3A8)->pos, &hero_004EF3A8.water_surface_normal);
            if (hero_004EF3A8.pos.z < hero_004EF3A8.water_height && hero_004EF3A8.in_water_frames <= 0)
                hero_004EF3A8.in_water_frames = 1;
            if (!coll_line(&probe_top, &probe_bottom, 0x24, hero_004EF3A8.body_moby, 0))
                goto after_hit;
            hero_004EF3A8.ground_sound_class = coll_hit_footstep_set();
        }
        if (hero_004EF3A8.ground_type == 13) {
            hero_004EF3A8.water_height = ((CollisionHit *)coll_result_3A8)->pos.z;
            probe_top.z = ((CollisionHit *)coll_result_3A8)->pos.z - 0.01f;
            if (!coll_line(&probe_top, &probe_bottom, 4, hero_004EF3A8.body_moby, 0))
                goto after_hit;
        }
        if (hero_004EF3A8.ground_type == 3) {
            hero_004EF3A8.quicksand_height = ((CollisionHit *)coll_result_3A8)->pos.z;
            probe_top.z = ((CollisionHit *)coll_result_3A8)->pos.z - 0.01f;
            if (!coll_line(&probe_top, &probe_bottom, 4, hero_004EF3A8.body_moby, 0))
                goto after_hit;
        }
        if (hero_004EF3A8.ground_type == 11) {
            hero_004EF3A8.quicksand_height = ((CollisionHit *)coll_result_3A8)->pos.z;
            goto after_hit;
        }
        if (hero_004EF3A8.ground_type == 1) {
            if (hero_004EF3A8.state == 126 || hero_004EF3A8.state == 127)
                goto after_hit;
        }
        if (((CollisionHit *)coll_result_3A8)->moby != 0) {
            struct HeroGroundProbeRecord *p;
            if (moby_is_class_500_to_540(((CollisionHit *)coll_result_3A8)->moby))
                hero_004EF3A8.on_no_walk_moby = 1;
            p = moby_damage_record(((CollisionHit *)coll_result_3A8)->moby);
            if (p != 0 && (p->unk_1E & 8))
                hero_004EF3A8.on_no_walk_moby = 1;
            p = moby_moving_collision(((CollisionHit *)coll_result_3A8)->moby);
            if (p != 0 && (p->unk_3C & 8))
                hero_004EF3A8.on_no_walk_moby = 1;
        }
        if (((CollisionHit *)coll_result_3A8)->surface > 0) {
            *(vu0_q *)&hero_004EF3A8.ground_point = *(vu0_q *)&((CollisionHit *)coll_result_3A8)->pos;
            hero_004EF3A8.ground_z = ((CollisionHit *)coll_result_3A8)->pos.z;
            if (level_custom_gravity)
                hero_004EF3A8.ground_z = gravity_height_at(&((CollisionHit *)coll_result_3A8)->pos);
            hero_004EF3A8.ground_clearance = vec_distance(&hero_004EF3A8.pos, &hero_004EF3A8.ground_point);
            hero_004EF3A8.ground_moby = ((CollisionHit *)coll_result_3A8)->moby;
            func_0012FE98(&hero_004EF3A8.ground_normal, &((CollisionHit *)coll_result_3A8)->normal);
            hero_004EF3A8.ground_slope = hero_frame_angle_from_up(&((CollisionHit *)coll_result_3A8)->normal);
            hero_004EF3A8.downhill_yaw = fast_atan2(((CollisionHit *)coll_result_3A8)->normal.x, ((CollisionHit *)coll_result_3A8)->normal.y);
            vec_sub_ba(&scratch, &hero_004EF3A8.ground_point, &hero_004EF3A8.pos);
            if (vec3_dot(&scratch, &hero_004EF3A8.ground_normal) > 0.0f)
                hero_004EF3A8.ground_clearance = -hero_004EF3A8.ground_clearance;
            if (hero_004EF3A8.ground_clearance < 0.02f) {
                hero_004EF3A8.frames_off_any = 0;
                if (hero_004EF3A8.ground_slope <= 0.87266463f || hero_004EF3A8.gravity_mode != 0) {
                    hero_004EF3A8.air_frames = 0;
                    hero_004EF3A8.last_landed_moby = ((CollisionHit *)coll_result_3A8)->moby;
                }
            }
        }
    }
/* Reached with or without a hit: age the ground record and set up gravity and the feet. */
after_hit:
    if (hero_004EF3A8.pos.z > hero_004EF3A8.water_height)
        hero_004EF3A8.in_water_frames = 0;
    if (hero_004EF3A8.air_frames != 0) {
        hero_004EF3A8.ground_frames = 0;
    } else {
        hero_004EF3A8.ground_frames++;
        hero_004EF3A8.last_ground = hero_004EF3A8.ground_point;
        if (!hero_was_in_state_within(0x38, 100))
            hero_004EF3A8.sink_jump_count = 0;
    }
    qzero(&hero_004EF3A8.down);
    switch (hero_004EF3A8.gravity_mode) {
    case 0:
        hero_004EF3A8.down.z = -1.0f;
        break;
    case 1:
        if (hero_004EF3A8.gravity_dir_override.w != 0.0f) {
            approach_float(&hero_004EF3A8.gravity_dir_override.w, 0.0f, 1.0f);
            *(vu0_q *)&hero_004EF3A8.down = *(vu0_q *)&hero_004EF3A8.gravity_dir_override;
            vec_scale((Vec4_3A8 *)&hero_004EF3A8.ground_normal, (Vec4_3A8 *)&hero_004EF3A8.down, -1.0f);
        } else {
            *(vu0_q *)&hero_004EF3A8.down = *(vu0_q *)&hero_004EF3A8.ground_normal;
            vec_scale((Vec4_3A8 *)&hero_004EF3A8.down, (Vec4_3A8 *)&hero_004EF3A8.down, -1.0f);
        }
        break;
    case 2:
        {
            f32 side_sign = (hero_004EF3A8.gravity_point.w > 0.0f) ? 1.0f : -1.0f;
            vec_sub_ba_004EF840(&hero_004EF3A8.down, &hero_004EF3A8.gravity_point, &hero_004EF3A8.pos);
            vec_set_length(&hero_004EF3A8.down, &hero_004EF3A8.down, side_sign);
        }
        break;
    }
    hero_004EF3A8.ground_pitch = 0.0f;
    hero_004EF3A8.ground_roll = 0.0f;
    hero_004EF3A8.foot_roll_left = 0.0f;
    hero_004EF3A8.foot_roll_right = 0.0f;
    hero_004EF3A8.foot_pitch_left = 0.0f;
    hero_004EF3A8.foot_pitch_right = 0.0f;
    hero_004EF3A8.foot_height_left = 0.0f;
    hero_004EF3A8.foot_height_right = 0.0f;
    if (hero_004EF3A8.ground_clearance < 0.25f) {
        s32 stype = hero_004EF3A8.state_type;
        if (stype == 0 || stype == 12 || stype == 9 || stype == 7 || (stype == 4 && hero_004EF3A8.landed_frames != 0) || stype == 1) {
            s32 i;
            hero_local_tilt_angles(&hero_004EF3A8.ground_normal, (f32 *)&scratch);
            if (scratch.y > -0.7853981852531433f && scratch.y < 0.7853981852531433f)
                hero_004EF3A8.ground_pitch = scratch.y;
            if (scratch.x > -0.7853981852531433f && scratch.x < 0.7853981852531433f)
                hero_004EF3A8.ground_roll = scratch.x;
            /* One probe 0.2 u to each side of him, a quarter turn from his facing. */
            for (i = 0; i < 2; i++) {
                f32 yaw = 1.5707963705062866f;
                if (i == 1) yaw = -yaw;
                hero_point_in_front(&side_top, 0.2f, yaw, 0.45f, 1);
                hero_point_in_front(&side_bottom, 0.2f, yaw, -0.45f, 1);
                if (coll_line(&side_top, &side_bottom, 0x22, hero_004EF3A8.body_moby, 0)) {
                    if (level_custom_gravity)
                        ((Hero *)&hero_004EF3A8)->foot_height[i] = gravity_height_at(&((CollisionHit *)coll_result_3A8)->pos) - gravity_height_at(&hero_004EF3A8.ground_point);
                    else
                        ((Hero *)&hero_004EF3A8)->foot_height[i] = ((CollisionHit *)coll_result_3A8)->pos.z - hero_004EF3A8.ground_z;
                    if (fabs_asm(((Hero *)&hero_004EF3A8)->foot_height[i]) > 0.4f)
                        ((Hero *)&hero_004EF3A8)->foot_height[i] = 0.0f;
                    func_0012FE98(&side_normal, &((CollisionHit *)coll_result_3A8)->normal);
                    hero_local_tilt_angles(&side_normal, (f32 *)&side_angles);
                    if (side_angles.y > -0.7853981852531433f && side_angles.y < 0.7853981852531433f)
                        ((Hero *)&hero_004EF3A8)->foot_pitch[i] = side_angles.y;
                    if (side_angles.x > -0.7853981852531433f && side_angles.x < 0.7853981852531433f)
                        ((Hero *)&hero_004EF3A8)->foot_roll[i] = side_angles.x;
                } else {
                    ((Hero *)&hero_004EF3A8)->foot_height[i] = 0.0f;
                    ((Hero *)&hero_004EF3A8)->foot_pitch[i] = hero_004EF3A8.ground_pitch;
                    ((Hero *)&hero_004EF3A8)->foot_roll[i] = hero_004EF3A8.ground_roll;
                }
            }
        }
    }
}
/* localdecomp:end func_L01_004EF840 */

/* localdecomp:start func_L01_004F02D8 */
#include "vu0.h"
extern struct Hero hero_004F0558;
typedef struct {
    /* 0x000 */ u8 pad[0x364];
    /* 0x364 */ s32 value;
} Clear;
extern f32 hero_position_z[];
extern f32 hero_up_component(void *);
extern f32 vec_distance_xy(void *, void *);
extern void vec_spring(void *, void *, void *, f32, f32, f32);
extern void game_spring(void *, f32, void *, f32, f32, f32);


/* Eases the hero's position onto the ground point while he counts as standing: a vector spring
   toward the point in the other gravity modes, otherwise a spring on z alone. Clears the
   spring's rate when he is not on the ground or above it. */
void hero_ease_to_ground(void) {
    struct Hero *ratchet = (struct Hero *)&hero_004F0558;
    if (ratchet->gravity_mode) {
        if (hero_004F0558.air_frames != 0) goto clear;
        if (ratchet->ground_clearance < 0.0f) {
            if (fabs_asm(ratchet->ground_clearance) < fabs_asm(hero_up_component(&*(u8 *)&ratchet->intended_vel)) + 0.01f) {
                if (!ratchet->wall_hit || vec_distance_xy(&*(u8 *)&ratchet->wall_contact_point, &ratchet->pos) > ratchet->radius * 0.5f) {
                    ratchet->pos = ratchet->ground_point;
                } else {
                    vec_spring(&ratchet->pos, &ratchet->ground_point, &((Clear *)ratchet)->value, 0.07200000435113907f, 0.3024f, 0.10000001f);
                }
            } else {
                vec_spring(&ratchet->pos, &ratchet->ground_point, &((Clear *)ratchet)->value, 0.07200000435113907f, 0.3024f, 0.10000001f);
            }
        } else {
            goto clear;
        }
    } else {
        if (hero_004F0558.air_frames != 0) goto clear;
        if (ratchet->pos.z < ratchet->ground_z) {
            if (fabs_asm(ratchet->pos.z - ratchet->ground_z) < fabs_asm(ratchet->intended_vel.z) + 0.01f) {
                if (!ratchet->wall_hit || vec_distance_xy(&*(u8 *)&ratchet->wall_contact_point, &ratchet->pos) > ratchet->radius * 0.5f) {
                    ratchet->pos.z = ratchet->ground_z;
                } else {
                    game_spring(&ratchet->pos.z, hero_004F0558.ground_z, &((Clear *)ratchet)->value, 0.07200000435113907f, 0.24480001628398895f, 0.10000001f);
                }
            } else {
                if (ratchet->resolved_velocity.z < 0.0f) {
                    ratchet->pos.z -= ratchet->resolved_velocity.z;
                    if (ratchet->pos.z > ratchet->ground_z) ratchet->pos.z = ratchet->ground_z;
                }
                game_spring(hero_position_z, ((HeroPositionZData *)hero_position_z)->rate, (u8 *)hero_position_z + 0x2DC, 0.07200000435113907f, 0.24480001628398895f, 0.10000001f);
            }
        } else {
            goto clear;
        }
    }
    return;
clear:
    hero_004F0558.ground_spring_velocity = 0;
}
/* localdecomp:end func_L01_004F02D8 */

/* localdecomp:start func_L01_004F0558 */
#include "vu0.h"
extern void dir_from_angles(void *, f32, f32, f32);
extern void vec_scale_004F0558(void *, void *, f32);
extern f32 vec_length(void *);

/* Rebuilds the hero's push vector from its stored length, yaw and pitch, scales it by a, then
   shortens it by b, zeroing it if it is no longer than b. */
void hero_push_decay(f32 scale, f32 drag) {
    u8 *push = &hero_004F0558.move_impulse;
    struct Hero *ratchet = (struct Hero *)&hero_004F0558;
    f32 length;

    dir_from_angles(push, ratchet->impulse_speed, ratchet->impulse_yaw, ratchet->impulse_pitch);
    vec_scale_004F0558(push, push, scale);
    length = vec_length(push);
    if (length <= drag) {
        qzero(push);
    } else {
        vec_set_length(push, push, length - drag);
    }
}
/* localdecomp:end func_L01_004F0558 */

/* localdecomp:start func_L01_004F05F0 */
extern void hero_offset_forward(void *, void *, f32);
extern f32 vec3_dot(void *, void *);

/* Returns the dot product of the vector with the unit vector of the hero's facing, that is, how
   much of it points forward. */
f32 hero_forward_dot(vu0_q *vector) {
    vu0_q v[2];

    v[0] = *vector;
    qzero(&v[1]);
    hero_offset_forward(&v[1], &v[1], 1.0f);
    return vec3_dot(&v[0], &v[1]);
}
/* localdecomp:end func_L01_004F05F0 */

/* localdecomp:start func_L01_004F0640 */
extern struct Hero hero_004F0640;
extern vu0_q coll_resolved_position[];
__asm__(".extern D_L01_001D673C, 4");
extern void hero_apply_path_limit(void);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void hero_offset_up(void *, void *, f32);
extern void hero_point_local(void *, s32, f32, f32, f32);
extern s32 coll_sphere_push(f32, void *, s32, void *);
extern s32 hero_probe_capsule(f32, f32, void *, s32, void *);
extern s32 func_L01_003FDCA0(void *, s32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} HeroWallSlideContact;


/* Runs the hero's body collision: pushes a sphere out of the world up to 8 times, moving him and
   recording the contact. Returns 1 normally, or -1 when he ended more than three radii from
   where he started; on attempt 15 that move is also cut down to one radius. */
s32 hero_collide(s32 attempt)
{
    vu0_v4 start_position;
    vu0_v4 center_offset;
    vu0_v4 moved;
    struct Hero *h = (struct Hero *)&hero_004F0640;
    struct Hero *h2;
    struct Hero *h3;
    u8 *pos;
    u8 *contact;
    s32 tilted;
    s32 st;
    s32 i;
    s32 hit;
    f32 probe_height;
    f32 moved_length;
    struct Hero *hp;
    struct Hero *hc;
    void **skip_moby;

    if (h->no_cap_timer != 0) {
        return 1;
    }
    start_position = h->pos;
    qzero(&center_offset);
    if (h->unk_2886 != 0) {
        hero_apply_path_limit();
        h->unk_2886 = 0;
    }
    tilted = 0;
    if (-0.92f < vec3_dot(&*(u8 *)&h->unk_20, &*(u8 *)&h->down)) {
        tilted = 1;
    }
    switch (h->state_type) {
    case 0x11:
        break;
    case 0xF:
        qzero(&center_offset);
        center_offset.z = 0.8f;
        vec_rotate_by_matrix(&center_offset, &center_offset, h->body_moby->matrix);
        break;
    default:
        if (h->gravity_mode != 0 || h->unk_218 != 0 || tilted != 0) {
            hc = (struct Hero *)&hero_004F0640;
            if (hc->body_kind == 2) {
                hero_offset_up(&center_offset, &center_offset, 5.0f);
            } else if (hc->gravity_mode == 1 || hc->unk_218 != 0) {
                hero_point_local(&center_offset, 0, 0.0f, 0.0f, 0.6f);
            } else if (level_custom_gravity != 0) {
                hero_offset_up(&center_offset, &center_offset, 0.77f);
            } else {
                hero_point_local(&center_offset, 0, 0.0f, 0.0f, hc->capsule_bottom);
            }
        } else {
            center_offset.z = h->capsule_bottom;
        }
        break;
    }
    vec_add_ab(&hero_004F0640.pos, &hero_004F0640.pos, &center_offset);
    for (i = 0; i < 8; i++) {
        h2 = (&hero_004F0640);
        skip_moby = (void **)(&h2->body_moby);
        if (h2->state_type == 0x11) {
            if (coll_sphere_push(0.6f, &h2->pos, 0x24, *skip_moby) == 0) {
                break;
            }
        } else if (h2->state_type == 0xF) {
            if (coll_sphere_push(0.54f, &h2->pos, 0x24, *skip_moby) == 0) {
                break;
            }
        } else {
            if (h2->gravity_mode != 0 || tilted != 0) {
                pos = &h2->pos;
                hit = coll_sphere_push(h2->radius, pos, 0x24, *skip_moby);
                if (h2->unk_1E6 == 0) {
                    hit |= func_L01_003FDCA0(pos, 0, h2->radius);
                }
            } else {
                probe_height = h2->capsule_top - h2->capsule_bottom;
                if (probe_height < 0.05f) {
                    probe_height = 0.05f;
                }
                pos = &h2->pos;
                hit = hero_probe_capsule(h2->radius, probe_height, pos, 0x24, *skip_moby);
                if (h2->unk_1E6 == 0) {
                    hit |= func_L01_003FDCA0(pos, 0, h2->radius);
                }
            }
            if (hit == 0) {
                break;
            }
        }
        /* Take the pushed-out position, then the contact's vectors, moby and the wall flag. */
        contact = (u8 *)coll_resolved_position;
        *(vu0_q *)&hero_004F0640.pos = *(vu0_q *)contact;
        *(vu0_q *)&hero_004F0640.wall_contact_normal = ((HeroWallSlideContact *)contact)->unk_10;
        *(vu0_q *)&hero_004F0640.wall_contact_point = *(vu0_q *)(contact - 0x10);
        hp = (struct Hero *)((u8 *)&hero_004F0640);
        hp->wall_hit = 1;
        hp->moby_touched = ((s32 *)contact)[-6];
    }
    vec_sub_ab(&hero_004F0640.pos, &hero_004F0640.pos, &center_offset);
    vec_sub_ab(&moved, &hero_004F0640.pos, &start_position);
    moved_length = vec_length(&moved);
    if (hero_004F0640.radius * 3.0f < moved_length) {
    if (attempt == 0xF) {
    if (moved.x > 512.0f) {
        moved.x = 512.0f;
    } else if (moved.x < -512.0f) {
        moved.x = -512.0f;
    }
    if (moved.y > 512.0f) {
        moved.y = 512.0f;
    } else if (moved.y < -512.0f) {
        moved.y = -512.0f;
    }
    if (moved.z > 512.0f) {
        moved.z = 512.0f;
    } else if (moved.z < -512.0f) {
        moved.z = -512.0f;
    }
    h3 = (struct Hero *)((u8 *)&hero_004F0640);
    vec_set_length(&moved, &moved, h3->radius);
    vec_add_ab(&h3->pos, &start_position, &moved);
    }
    return -1;
    }
    return 1;
}
/* localdecomp:end func_L01_004F0640 */

/* localdecomp:start func_L01_004F0AB0 */


extern struct Hero hero;
extern vu0_q hero_position_history[];
extern s32 hero_collide(s32);

/* Tries the hero's collision test up to 16 times. After each failure, restores the preceding
   position if one remains in the 32-entry history, otherwise reuses the oldest position. */
void hero_collide_with_rewind(void) {
    s32 attempt;

    for (attempt = 0; attempt < 16; attempt++) {
        if (hero_collide(attempt) == 1) {
            return;
        }
        if (hero.pos_history_count > 1) {
            hero.pos_history_count--;
            hero.pos_history_next = (hero.pos_history_next + 31) % 32;
        }
        *(vu0_q *)&hero.pos = hero_position_history[hero.pos_history_next];
    }
}
/* localdecomp:end func_L01_004F0AB0 */

/* localdecomp:start func_L01_004F0B78 */
/* The hero's move for one frame: caps the intended velocity to just under his radius, adds it
   and any push, then runs collision, the ground probe and ground snapping. Afterwards it derives
   the actual velocity, speeds and climb rate, and applies a platform carry as a second collided
   move. */
void hero_move_step(void) {
    extern void hero_platform_carry(s32, void *, void *);
    extern f32 hero_frame_length_xy(void *);
    extern void hero_frame_set_length_xy(void *, void *, f32);
    extern f32 hero_up_component(void *);
    extern void hero_set_up_component(void *, void *, f32);
    extern f32 vec_length(void *);
    extern void vec_scale(Vec4_3A8 *, Vec4_3A8 *, f32);
    extern f32 vec_length_xy(void *);
    extern void set_vector_length_xy(void *, void *, f32);
    extern void vec_set_length(void *, void *, f32);
    extern void hero_collide_with_rewind(void);
    extern void hero_ground_probe(void);
    extern void hero_ease_to_ground(void);
    extern f32 vec3_dot(void *, void *);
    extern void hero_remove_up_component(void *, void *);
    extern f32 hero_forward_dot(vu0_q *);
    vu0_v4 start_position, temp, flat_velocity;
    s32 state;
    f32 length, max_length, dot;
    *(vu0_q *)&start_position = *(vu0_q *)&hero.pos;
    hero_platform_carry(hero.ledge_moby, &hero.carry_accum, &hero.rot);
    state = hero.state;
    if (state == 20 || state == 95 || state == 92 || state == 162 || state == 134) {
        if (hero.no_cap_timer == 0) {
            length = hero_frame_length_xy(&hero.intended_vel);
            max_length = hero.radius - 0.02f;
            if (max_length < length) hero_frame_set_length_xy(&hero.intended_vel, &hero.intended_vel, max_length);
        }
        {
            f32 up_speed = hero_up_component(&hero.intended_vel);
            if (up_speed < 0.0f && up_speed < -hero.ground_clearance) {
                if (up_speed < -hero.ground_clearance - 0.1f)
                    up_speed = -hero.ground_clearance - 0.1f;
                if (up_speed > 0.0f) up_speed = 0.0f;
                hero_set_up_component(&hero.intended_vel, &hero.intended_vel, up_speed);
            }
        }
        if (hero.state == 20) {
            f32 length2 = vec_length(&hero.intended_vel);
            f32 max_length2 = hero.radius - 0.02f;
            if (max_length2 < length2) vec_scale((Vec4_3A8 *)&hero.intended_vel, (Vec4_3A8 *)&hero.intended_vel, max_length2 / length2);
        }
    } else {
        s32 state_type = hero.state_type;
        if (state_type == 15) {
            if (hero.no_cap_timer == 0) {
                length = vec_length_xy(&hero.intended_vel);
                max_length = hero.radius - 0.02f;
                if (max_length < length) set_vector_length_xy(&hero.intended_vel, &hero.intended_vel, max_length);
            }
        } else if (state_type == 13) {
        } else if (state_type == 14) {
        } else if (state != 68 && hero.no_cap_timer == 0) {
            length = vec_length(&hero.intended_vel);
            max_length = hero.radius - 0.02f;
            if (max_length < length) vec_set_length(&hero.intended_vel, &hero.intended_vel, max_length);
        }
    }
    {
        vec_add_ab(&hero.pos, &hero.pos, &hero.intended_vel);
        vec_add_ab(&hero.pos, &hero.pos, &hero.move_impulse);
        qzero(&hero.move_impulse);
        hero.wall_hit = 0;
        hero.moby_touched = 0;
        if (vec_length(&hero.carry_accum) <= 0.00009999999747378752f) {
            hero_collide_with_rewind();
            hero_ground_probe();
            vec_sub_ab(&hero.vel, &hero.pos, &start_position);
            hero_ease_to_ground();
        } else hero_ground_probe();
    }
    {
        vec_sub_ba(&hero.resolved_velocity, &hero.pos, &start_position);
        *(vu0_q *)&hero.level_velocity = *(vu0_q *)&hero.resolved_velocity;
        *(vu0_q *)&hero.vertical_velocity = *(vu0_q *)&hero.resolved_velocity;
        vec_set_length(&hero.resolved_velocity, &hero.resolved_velocity, 1.0f);
        dot = vec3_dot(&hero.resolved_velocity, &hero.intended_vel);
        if (dot < 0.0f) dot = 0.0f;
        vec_set_length(&hero.resolved_velocity, &hero.intended_vel, dot);
        *(vu0_q *)&temp = *(vu0_q *)&hero.intended_vel;
        hero_remove_up_component(&temp, &temp);
        hero_remove_up_component(&hero.level_velocity, &hero.level_velocity);
        vec_set_length(&hero.level_velocity, &hero.level_velocity, 1.0f);
        dot = vec3_dot(&hero.level_velocity, &temp);
        if (dot < 0.0f) dot = 0.0f;
        vec_set_length(&hero.level_velocity, &temp, dot);
        *(vu0_q *)&flat_velocity = *(vu0_q *)&hero.intended_vel;
        hero_frame_set_length_xy(&flat_velocity, &flat_velocity, 0.0f);
        hero_frame_set_length_xy(&hero.vertical_velocity, &hero.vertical_velocity, 0.0f);
        vec_set_length(&hero.vertical_velocity, &hero.vertical_velocity, 1.0f);
        dot = vec3_dot(&hero.vertical_velocity, &flat_velocity);
        if (dot < 0.0f) dot = 0.0f;
        vec_set_length(&hero.vertical_velocity, &flat_velocity, dot);
        hero.speed_own_a = vec_length(&hero.resolved_velocity);
        hero.speed_own_b = hero_frame_length_xy(&hero.resolved_velocity);
        *(vu0_q *)&temp = *(vu0_q *)&hero.resolved_velocity;
        hero.forward_speed = hero_forward_dot((vu0_q *)&temp);
        hero.up_speed = hero_up_component(&hero.resolved_velocity);
        if (hero.forward_speed < 0.0f) hero.forward_speed = 0.0f;
        *(vu0_q *)&temp = *(vu0_q *)&hero.pos;
        /* A platform carry over 0.0001 is a second move, with its own collision. */
        if (vec_length(&hero.carry_accum) > 0.00009999999747378752f) {
            vec_add_ba(&hero.pos, &hero.pos, &hero.carry_accum);
            { f32 saved_w = hero.carry_accum.w;
              qzero(&hero.carry_accum);
              hero.carry_accum.w = saved_w;
            }
            hero_collide_with_rewind();
            hero_ground_probe();
            vec_sub_ab(&hero.vel, &hero.pos, &start_position);
            hero_ease_to_ground();
        }
        vec_sub_ba(&hero.carried, &hero.pos, &temp);
        hero.carried_distance = vec_length(&hero.carried);
        hero.carried.w = hero.carry_accum.w;
        hero.carry_accum.w = 0.0f;
        vec_sub_ba(&hero.vel, &hero.pos, &start_position);
        hero.move_slope = 0.0f;
        if (hero.speed_own_b > 0.004000000189989805f) {
            hero.move_slope = hero.vel.z / hero.speed_own_b;
            if (hero.move_slope > 0.5f) hero.move_slope = 0.5f;
            else if (hero.move_slope < -0.5f) hero.move_slope = -0.5f;
        }
    }
    /* Cap the measured speed at 1.04 units a frame. */
    if (hero.speed_own_a > 1.040000081062317f) {
        vec_scale((Vec4_3A8 *)&hero.vel, (Vec4_3A8 *)&hero.vel, 1.040000081062317f / hero.speed_own_a);
        hero.speed_own_a = 1.040000081062317f;
    }
}
/* localdecomp:end func_L01_004F0B78 */

/* localdecomp:start func_L01_004F1190 */

typedef struct {
    u8 pad0[0x1B4];
    f32 ground_speed;
} Cam4ED3B8;

extern Vec4_3A8 hero_velocity[];
extern void vec_scale(Vec4_3A8 *, Vec4_3A8 *, f32);

/* Scales the hero's motion by the factor: his velocity vectors and ground speed. A factor of 0
   stops him. */
void hero_scale_velocity(f32 factor) {
    Vec4_3A8 *velocity = hero_velocity;
    vec_scale(velocity, velocity, factor);
    vec_scale(velocity + 1, velocity + 1, factor);
    vec_scale(velocity + 2, velocity + 2, factor);
    vec_scale(velocity - 2, velocity - 2, factor);
    vec_scale(velocity + 5, velocity + 5, factor);
    {
        Cam4ED3B8 *ratchet = (Cam4ED3B8 *)(velocity - 17);
        ratchet->ground_speed *= factor;
    }
}
/* localdecomp:end func_L01_004F1190 */

/* localdecomp:start func_L01_004F1220 */
#include "vu0.h"
extern struct Hero hero_004F1220;
extern vu0_v4 hero_intended_velocity_004F1220;
extern vu0_q hero_move_vector;
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 vec_length_xy(void *);
extern void set_vector_length_xy(void *, void *, f32);
extern f32 hero_forward_dot(vu0_q *);
extern void hero_set_up_component(void *, void *, f32);
extern f32 hero_frame_length_xy(void *);
extern void hero_frame_set_length_xy(void *, void *, f32);
extern s32 pad_pressed_within(s32, s32, s32, s32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x50];
    /* 0x050 */ vu0_q unk_50;
    /* 0x060 */ u8 pad_60[0x890];
    /* 0x8F0 */ vu0_q unk_8F0;
} HeroWallSlideVelocity;

/* Steers the horizontal intended velocity toward the stick direction times the target speed, by
   at most accel scaled up to 3 times when turning against the current velocity, then sets the
   ground speed. Gravity modes 1 and 2 do the same in the hero's own frame. */
void hero_air_steer(f32 accel) {
    vu0_v4 change;
    vu0_v4 saved_vector;
    vu0_v4 flat_velocity;
    vu0_v4 *velocity;
    vu0_q *target;
    struct Hero *ratchet;
    f32 move_angle, speed, turn_factor, a, b;
    s32 strafe_locked;
    switch (hero_004F1220.gravity_mode) {
    case 0:
        move_angle = hero_004F1220.move_angle;
        speed = hero_004F1220.speed_target;
        if (hero_004F1220.state_type == 4 && hero_004F1220.jump_blocked_ahead != 0 && hero_004F1220.wall_hit != 0) speed = 0.100000009f;
        if (hero_004F1220.on_no_walk_moby != 0 && hero_004F1220.state == 14 && speed > 0.0200000014f) speed = 0.0200000014f;
        change.x = fast_cos(move_angle) * speed;
        change.y = fast_sin(move_angle) * speed;
        change.z = hero_004F1220.intended_vel.z;
        turn_factor = -(hero_004F1220.intended_vel.x * change.x + hero_004F1220.intended_vel.y * change.y);
        a = vec_length_xy(&change);
        b = vec_length_xy(&hero_004F1220.intended_vel);
        if (a == 0.0f || b == 0.0f) turn_factor = 0.0f;
        else { turn_factor /= a; turn_factor /= b; }
        if (hero_004F1220.state == 176) turn_factor += 0.5f;
        else { turn_factor += 1.0f; turn_factor *= 1.5f; }
        if (turn_factor > 3.0f) turn_factor = 3.0f;
        if (turn_factor < 1.0f) turn_factor = 1.0f;
        velocity = &hero_intended_velocity_004F1220;
        vec_sub_ab(&change, &change, &hero_intended_velocity_004F1220);
        accel *= turn_factor;
        if (accel < vec_length_xy(&change)) set_vector_length_xy(&change, &change, accel);
        vec_add_ab(velocity, velocity, &change);
        ((HeroWallSlideVelocity *)velocity)->unk_50 = *(vu0_q *)velocity;
        *(vu0_q *)&saved_vector = ((HeroWallSlideVelocity *)velocity)->unk_8F0;
        ratchet = (struct Hero *)((u8 *)velocity - 0xF0);
        b = hero_forward_dot((vu0_q *)&saved_vector);
        strafe_locked = ratchet->lockon_strafing;
        ratchet->speed = ratchet->forward_speed - b;
        break;
    case 1:
    case 2:
        target = &hero_move_vector;
        *(vu0_q *)&saved_vector = *target;
        speed = *(f32 *)&((struct Moby *)target)->state;
        hero_set_up_component(&change, &saved_vector, 0.0f);
        target = (vu0_q *)((u8 *)target - 0xA0);
        vec_set_length(&change, &change, speed);
        hero_set_up_component(&flat_velocity, target, 0.0f);
        turn_factor = -vec3_dot(&flat_velocity, &change);
        a = hero_frame_length_xy(&change);
        b = hero_frame_length_xy(target);
        if (a == 0.0f || b == 0.0f) turn_factor = 0.0f;
        else { turn_factor /= a; turn_factor /= b; }
        turn_factor += 1.0f;
        turn_factor *= 1.5f;
        if (turn_factor > 3.0f) turn_factor = 3.0f;
        if (turn_factor < 1.0f) turn_factor = 1.0f;
        vec_sub_ab(&change, &change, &hero_intended_velocity_004F1220);
        hero_set_up_component(&change, &change, 0.0f);
        accel *= turn_factor;
        if (accel < hero_frame_length_xy(&change)) hero_frame_set_length_xy(&change, &change, accel);
        vec_add_ab(&hero_intended_velocity_004F1220, &hero_intended_velocity_004F1220, &change);
        ratchet = (struct Hero *)((u8 *)&hero_intended_velocity_004F1220 - 0xF0);
        strafe_locked = ratchet->lockon_strafing;
        ratchet->speed = ratchet->forward_speed;
        break;
    default:
        return;
    }
    if (strafe_locked != 0 || (ratchet->look_cam_mode == 1 && pad_pressed_within(40, 2, 0, 0) != 0)) ratchet->speed = ratchet->speed_own_b;
}
/* localdecomp:end func_L01_004F1220 */

/* localdecomp:start func_L01_004F1638 */
#include "vu0.h"
extern u8 heli_pack_owned[];
extern u8 sound_slots_base[];
extern struct Pad *hero_pad_004F1638;
extern void hero_set_up_component_004F1638(void *, void *, f32);
extern void hero_lower_along_up(void *, void *, f32);
extern f32 hero_up_component_004F1638(void *);
extern s32 hero_item_in_slot(s32);
extern void hero_loop_sound_start_004F1638(s32, s32, s32);
extern void sound_stop(s32);
extern void hero_point_local_004F1638(void *, f32, f32, f32, s32);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern f32 approach_float(f32 *, f32, f32);
extern s32 pad_button_for(s32, s32);
extern void hero_offset_up_004F1638(void *, void *, f32);
/* Vertical motion of the jumping states for one frame: fall speed cap and gravity, the thruster
   or heli-pack high jump, the higher jump while the button is held, the double-jump push and a
   thrust table. */
void hero_jump_vertical(void) {
    vu0_v4 from_anchor, probe_end, probe_start;
    f32 rise_speed, risen, up_speed, fall_speed;
    s32 has_thruster, not_rising;
    s32 sound;
    struct SoundSlot *slot;
    HeroThrustTable *thrust;

    if (!((hero.state == 0x1B && hero.state_timer < 3) || (hero.state == 0x48 && hero.state_timer < 11))) {
        if (hero.state_timer < hero.jump_push_frames) {
            hero_set_up_component_004F1638(&hero.intended_vel, &hero.intended_vel, 0.0f);
            hero_lower_along_up(&hero.intended_vel, &hero.intended_vel, 0.0192000009f);
        } else if (hero.landed_frames) {
            hero_set_up_component_004F1638(&hero.intended_vel, &hero.intended_vel, 0.0f);
            hero_lower_along_up(&hero.intended_vel, &hero.intended_vel, 0.0216000006f);
        } else {
            hero_lower_along_up(&hero.intended_vel, &hero.intended_vel, hero.air_gravity);
            fall_speed = hero_up_component_004F1638(&hero.intended_vel);
            if (fall_speed < -hero.jump_max_fall) fall_speed = -hero.jump_max_fall;
            hero_set_up_component_004F1638(&hero.intended_vel, &hero.intended_vel, fall_speed);
        }
    }
    if (hero.state == 0xE) {
        rise_speed = 0.140000015f;
        has_thruster = 0;
        if (heli_pack_owned[0] != 0 && hero.pack_moves_locked == 0) has_thruster = hero_item_in_slot(3) == 3;
        vec_sub_ab(&from_anchor, &hero.pos, &hero.takeoff_pos);
        risen = hero_up_component_004F1638(&from_anchor);
        if (has_thruster) {
            if (hero.past_jump_apex == 0) {
                hero_loop_sound_start_004F1638(4, (s32)((struct Hero *)&hero)->body_moby, 0xD);
            } else {
                sound = hero.effect;
                if (sound != -1) {
                    slot = (struct SoundSlot *)(sound_slots_base + sound * 128);
                    if (slot->owner == hero.body_moby && slot->state) sound_stop(sound);
                }
                hero.effect = -1;
            }
        }
        hero_point_local_004F1638(&probe_start, 0.0f, 0.0f, 1.0f, 1);
        hero_point_local_004F1638(&probe_end, 0.0f, 0.0f, 2.70000005f, 1);
        if (coll_line(&probe_start, &probe_end, 2, 0, 0) == 0) {
            if (risen > 2.79999995f) rise_speed *= 0.469999999f;
            else if (risen > 2.20000005f) rise_speed *= 0.699999988f;
        } else {
            if (risen > 2.09999990f) rise_speed *= 0.449999988f;
            else if (risen > 1.70000005f) rise_speed *= 0.699999988f;
        }
        rise_speed *= 1.25f;
        if (hero.state_timer < 7) {
            up_speed = hero_up_component_004F1638(&hero.intended_vel);
            if (up_speed < rise_speed) approach_float(&up_speed, rise_speed, 0.0600000024f);
            hero_set_up_component_004F1638(&hero.intended_vel, &hero.intended_vel, up_speed);
        }
    } else {
        not_rising = 0;
        if (hero.jump_pending == 0.0f && hero.jump_given == 0.0f) not_rising = 1;
        if ((hero_pad_004F1638->held & pad_button_for(0x40, 0)) || not_rising || hero.state == 0x12) {
            if (hero.jump_height < hero.jump_max_height && !(hero.jump_up_frames < hero.state_timer)) {
                hero.jump_height += (hero.jump_max_height - hero.jump_min_height) / (f32)((struct Hero *)&hero)->jump_up_frames;
                if (hero.jump_max_height < hero.jump_height) hero.jump_height = hero.jump_max_height;
                hero.jump_pending += sqrt_asm(2.0f * hero.jump_height * hero.air_gravity) - hero.jump_given - hero.jump_pending;
            }
        }
        if (!(hero.state_timer < hero.jump_push_frames) && 0.0f < hero.jump_pending) {
            hero_offset_up_004F1638(&hero.intended_vel, &hero.intended_vel, hero.jump_pending);
            hero.jump_given += hero.jump_pending;
            hero.jump_pending = 0.0f;
        }
        if (hero.velocity_keys_active && !(hero.state_timer < hero.velocity_keys_start_frame) && hero.state_timer < hero.velocity_keys_end_frame) {
            thrust = &*(HeroThrustTable *)&((struct Hero *)&hero)->velocity_keys_start_frame;
            /* The thrust table: each step lasts n * 5 / 6 frames (rounded), and adds to the
               thrust. */
            thrust->count++;
            while (thrust->idx == -1 || thrust->count >= (thrust->steps[thrust->idx].n * 5 + 2) / 6) {
                thrust->idx++;
                thrust->count = 0;
                if (thrust->steps[thrust->idx].unk_00 != -999999.0f) thrust->value = thrust->steps[thrust->idx].unk_00 * 0.000400000019f;
            }
            if (thrust->count > 0) thrust->value += thrust->steps[thrust->idx].unk_04 * 0.000400000019f;
            hero_offset_up_004F1638(&hero.intended_vel, &hero.intended_vel, thrust->value);
        }
    }
}
/* localdecomp:end func_L01_004F1638 */

/* localdecomp:start func_L01_004F1C88 */


#include "vu0.h"
extern struct Hero hero_004F1C88;


extern char flip_speed[];
extern s32 level_custom_gravity_004F1C88;
extern f32 hero_walk_speed_factor;

extern struct CameraTransform camera_transform_004F1C88;

extern void hero_stick_move_004F1C88(s32, f32);
extern void hero_air_steer(f32);
extern void hero_push_decay_004F1C88(f32, f32);
extern void hero_approach_speed(f32, f32);
extern void hero_turn_towards_004F1C88(s32, f32, f32, f32);
extern void hero_strafe_turn(void);
extern void hero_vertical_probe_points_004F1C88(void *, void *, f32, f32, s32);
extern void hero_set_up_component_004F1C88(void *, void *, f32);
extern void hero_rotate_about_centre(f32, f32, f32);
extern f32 approach_float_004F1C88(f32 *, f32, f32);
extern f32 fast_cos_004F1C88(f32);
extern f32 fast_sin_004F1C88(f32);
extern f32 vec3_dot_004F1C88(void *, void *);
extern s32 pad_pressed_within_004F1C88(s32, s32, s32, s32);
extern f32 angle_between(f32, f32);
extern void vec_set_length_004F1C88(void *, void *, f32);
extern f32 angle_spring_004F1C88(f32 *, f32, void *, f32, f32, f32, s32);
extern f32 angle_sub_004F1C88(f32, f32);
extern s32 collision_hit_material(void);

/* Air control of the jumping states after push-off: turns the hero and steers his horizontal
   velocity, with special handling for some states, among them a long jump that slows when there
   is no ground ahead. */
void hero_air_control(void) {
    vu0_v4 point;
    vu0_v4 near_top;
    vu0_v4 near_bottom;
    vu0_v4 far_top;
    vu0_v4 far_bottom;
    f32 yaw;
    f32 flat_speed;
    s32 state = hero_004F1C88.state;

    if (state == 0xA2) {
        hero_stick_move_004F1C88(0, 0.194f);
        hero_004F1C88.move_angle = hero_004F1C88.rot.z;
        hero_air_steer(0.028f);
        hero_004F1C88.speed = hero_004F1C88.speed_own_b;
    } else if (state == 0xA) {
        hero_push_decay_004F1C88(0.7f, 0.0f);
        hero_004F1C88.momentum = hero_004F1C88.move_impulse;
        hero_004F1C88.speed = hero_004F1C88.speed_own_b;
    } else if (state == 0x10) {
        if (hero_004F1C88.state_timer >= 46) {
            approach_float_004F1C88(&hero_004F1C88.air_gravity, 0.010000001f, 0.0028000001f);
        }
        if (hero_004F1C88.state_timer < 46) {
            hero_004F1C88.speed_target = hero_004F1C88.speed_target2;
        } else {
            hero_004F1C88.speed_target = 0.07000001f;
        }
        hero_approach_speed(0.0176f, 0.018000001f);
        hero_frame_set_length_xy(hero_intended_velocity, hero_intended_velocity, 0.0f);
        hero_offset_forward(hero_intended_velocity, hero_intended_velocity, ((f32 *)(hero_intended_velocity))[0x31]);
    } else if (state == 0x1B) {
        f32 d;

        if (hero_004F1C88.state_timer >= 34) {
            hero_turn_towards_004F1C88(0, 0.057600003f, 0.28800002f, 0.30019665f);
            hero_air_steer(0.008f);
        }
        d = hero_004F1C88.anim_frame;
        if (13.0f <= d && d <= 30.0f) {
            if (d > 27.0f) {
                approach_float_004F1C88(&hero_004F1C88.jump_forward_step, 0.0f, 0.0032000002f);
            } else {
                approach_float_004F1C88(&hero_004F1C88.jump_forward_step, 0.040000003f, 0.0032000002f);
            }
        }
        point.y = 0.0f;
        point.x = hero_004F1C88.jump_forward_step;
        point.z = vec3_dot_004F1C88(&hero_004F1C88.intended_vel, &hero_004F1C88.unk_10[16]);
        vec_rotate_by_matrix(&hero_004F1C88.intended_vel, &point, (&hero_004F1C88));
    } else if (state == 0x48) {
        f32 d;

        d = hero_004F1C88.anim_frame;
        if (5.0f <= d && d <= 18.0f) {
            if (d > 15.0f) {
                approach_float_004F1C88(&hero_004F1C88.jump_forward_step, 0.0f, 0.0032000002f);
            } else {
                approach_float_004F1C88(&hero_004F1C88.jump_forward_step, 0.025000002f, 0.0032000002f);
            }
        }
        point.y = 0.0f;
        point.x = hero_004F1C88.jump_forward_step;
        point.z = vec3_dot_004F1C88(&hero_004F1C88.intended_vel, &hero_004F1C88.unk_10[16]);
        vec_rotate_by_matrix(&hero_004F1C88.intended_vel, &point, (&hero_004F1C88));
    } else if (state == 0xB) {
        s32 no_ground_ahead;

        if (hero_004F1C88.lockon_strafing != 0
            || (hero_004F1C88.look_cam_mode == 1 && pad_pressed_within_004F1C88(0x28, 2, 0, 0) != 0)) {
            hero_strafe_turn();
        } else {
            hero_004F1C88.move_angle = hero_004F1C88.flip_yaw;
            hero_004F1C88.move_dir = hero_004F1C88.flip_facing_vec;
            hero_turn_towards_004F1C88(0, 0.057600003f, 0.28800002f, 0.13962635f);
        }
        if (hero_004F1C88.flip_direction != 3) {
            hero_004F1C88.speed = hero_004F1C88.flip_target_speed;
        } else {
            hero_004F1C88.speed = 0.0f;
        }
        no_ground_ahead = 0;
        if (level_custom_gravity_004F1C88 == 0 && hero_004F1C88.ground_clearance < 3.0f
            && hero_004F1C88.state_timer >= 12) {
            /* Look for ground 0.57 and then 5.5 units along the velocity. */
            set_vector_length_xy(&point, &hero_004F1C88.vel, 0.57f);
            vec_add_ab(&point, &point, &hero_004F1C88.pos);
            point.z = hero_004F1C88.last_ground.z;
            near_top = point;
            near_bottom = point;
            near_top.z += 2.0f;
            near_bottom.z -= 3.0f;
            if (coll_line(&near_top, &near_bottom, 2, 0, 0) == 0) {
                set_vector_length_xy(&point, &hero_004F1C88.vel, 5.5f);
                vec_add_ab(&point, &point, &hero_004F1C88.pos);
                point.z = hero_004F1C88.last_ground.z;
                far_top = point;
                far_bottom = point;
                far_top.z += 2.0f;
                far_bottom.z -= 3.0f;
                if (coll_line(&far_top, &far_bottom, 2, 0, 0) == 0) {
                    hero_004F1C88.flip_drift_speed = 0.0f;
                    no_ground_ahead = 1;
                }
            }
        }
        if (hero_004F1C88.is_strafe_flip != 0) {
            if (no_ground_ahead == 0) {
                f32 wanted_speed = hero_004F1C88.stick_mag * 0.11000001f;
                if (wanted_speed < 0.040000003f) {
                    wanted_speed = 0.040000003f;
                }
                approach_float_004F1C88(&hero_004F1C88.flip_drift_speed, wanted_speed, 0.018800002f);
                hero_004F1C88.speed = hero_004F1C88.speed_own_b;
            }
        } else if (hero_004F1C88.past_jump_apex != 0 && hero_004F1C88.frames_to_land < 10) {
            approach_float_004F1C88(&hero_004F1C88.flip_drift_speed, 0.0f, 0.0032000002f);
        } else if (no_ground_ahead == 0) {
            approach_float_004F1C88((f32 *)flip_speed, 0.084f, 0.0032000002f);
        }
        if (hero_004F1C88.gravity_mode == 0) {
            hero_004F1C88.intended_vel.x = fast_cos_004F1C88(hero_004F1C88.flip_drift_yaw) * hero_004F1C88.flip_drift_speed;
            hero_004F1C88.intended_vel.y = fast_sin_004F1C88(hero_004F1C88.flip_drift_yaw) * hero_004F1C88.flip_drift_speed;
        } else {
            hero_frame_set_length_xy(&point, &hero_004F1C88.flip_move_dir, hero_004F1C88.flip_drift_speed);
            hero_set_up_component_004F1C88(&point, &point, 0.0f);
            hero_frame_set_length_xy(&hero_004F1C88.intended_vel, &hero_004F1C88.intended_vel, 0.0f);
            vec_add_ab(&hero_004F1C88.intended_vel, &hero_004F1C88.intended_vel, &point);
        }
        if (hero_004F1C88.gravity_mode == 0 && hero_004F1C88.is_strafe_flip == 0) {
            f32 s = hero_004F1C88.flip_target_speed
                  * fast_sin_004F1C88(angle_between(hero_004F1C88.flip_yaw, hero_004F1C88.flip_drift_yaw));
            hero_004F1C88.intended_vel.x += fast_cos_004F1C88(hero_004F1C88.flip_yaw) * s;
            hero_004F1C88.intended_vel.y += fast_sin_004F1C88(hero_004F1C88.flip_yaw) * s;
        }
        hero_push_decay_004F1C88(0.7f, 0.0f);
        *(vu0_q *)&hero_004F1C88.momentum = *(vu0_q *)&hero_004F1C88.move_impulse;
    } else if (state == 0x11) {
        char *target = &hero_004F1C88.move_dir;

        hero_004F1C88.move_angle = hero_004F1C88.wall_jump_normal.w;
        hero_004F1C88.move_dir = hero_004F1C88.wall_jump_normal;
        if (hero_004F1C88.state_timer >= 8) {
            hero_turn_towards_004F1C88(-1, 0.060480002f, 0.28800002f, 0.23736478f);
        }
        if (hero_004F1C88.state_timer >= 7) {
            if (hero_004F1C88.gravity_boots_on == 0) {
                hero_004F1C88.intended_vel.x = fast_cos_004F1C88(hero_004F1C88.move_angle) * 0.09800001f;
                hero_004F1C88.intended_vel.y = fast_sin_004F1C88(hero_004F1C88.move_angle) * 0.09800001f;
            } else {
                    hero_frame_set_length_xy(&hero_004F1C88.intended_vel, &hero_004F1C88.intended_vel, 0.0f);
                vec_set_length_004F1C88(&point, target, 0.09800001f);
                vec_add_ab(&hero_004F1C88.intended_vel, &hero_004F1C88.intended_vel, &point);
            }
        }
        hero_004F1C88.speed = hero_004F1C88.speed_own_b;
    } else if (state == 0x86 && level_custom_gravity_004F1C88 == 0) {
        hero_turn_towards_004F1C88(0, 0.057600003f, 0.28800002f, hero_004F1C88.jump_air_turn_cap);
        hero_004F1C88.speed = 0.0f;
    } else {
        f32 accel;

        if (hero_004F1C88.state == 0x2C) {
            f32 r;

            yaw = hero_004F1C88.rot.z;
            hero_004F1C88.turn_left = angle_spring_004F1C88(&yaw, hero_004F1C88.move_angle, &hero_004F1C88.yaw_rate, 0.02592f, 0.28800002f, 0.14660767f, 0);
            r = angle_sub_004F1C88(yaw, hero_004F1C88.rot.z);
            hero_rotate_about_centre(0.0f, 0.0f, r);
        } else {
            f32 a;

            point = hero_004F1C88.move_dir;
            a = hero_004F1C88.move_angle;

            if (hero_004F1C88.lockon_strafing != 0
                || (hero_004F1C88.look_cam_mode == 1 && pad_pressed_within_004F1C88(0x28, 2, 0, 0) != 0)) {
                hero_004F1C88.move_angle = camera_transform_004F1C88.yaw;
                *(vu0_q *)&hero_004F1C88.move_dir = camera_transform_004F1C88.vector;
            }
            hero_turn_towards_004F1C88(0, 0.057600003f, 0.28800002f, hero_004F1C88.jump_air_turn_cap);
            if (hero_004F1C88.lockon_strafing != 0
                || (hero_004F1C88.look_cam_mode == 1 && pad_pressed_within_004F1C88(0x28, 2, 0, 0) != 0)) {
                hero_004F1C88.lockon_strafe_heading = a;
                hero_004F1C88.lockon_strafe_heading_vec = point;
                hero_004F1C88.move_angle = a;
                hero_004F1C88.move_dir = point;
            }
        }
        accel = 0.008f;
        hero_push_decay_004F1C88(0.7f, 0.0f);
        *(vu0_q *)&hero_004F1C88.momentum = *(vu0_q *)&hero_004F1C88.move_impulse;
        if (hero_004F1C88.speed_target < hero_walk_speed_factor * 0.020000001f * 0.2f) {
            if (hero_004F1C88.state_type == 2) {
                f32 rate;

                rate = hero_004F1C88.fall_stickless_decel;
                if (hero_004F1C88.strafe_flag_wade != 0) {
                    rate = 6.8e-05f;
                }
                flat_speed = hero_frame_length_xy(&hero_004F1C88.intended_vel);
                approach_float_004F1C88(&flat_speed, 0.0f, rate);
                hero_frame_set_length_xy(&hero_004F1C88.intended_vel, &hero_004F1C88.intended_vel, flat_speed);
                return;
            }
            if (hero_004F1C88.on_no_walk_moby != 0) {
                accel = 0.0044f;
            } else if (hero_004F1C88.jump_blocked_ahead != 0) {
                accel = 0.00080000004f;
            } else {
                accel = 0.0032000002f;
            }
        }
        if (hero_004F1C88.strafe_flag_wade2 != 0 && hero_004F1C88.strafe_flag_wade != 0) {
            accel = 0.00020000001f;
            if (hero_004F1C88.stick_mag > 0.9f) {
                hero_vertical_probe_points_004F1C88(&point, &near_top, 0.5f, -1.5f, 0);
                point.x += fast_cos_004F1C88(hero_004F1C88.move_angle) * 0.7f;
                point.y += fast_sin_004F1C88(hero_004F1C88.move_angle) * 0.7f;
                near_top.x += fast_cos_004F1C88(hero_004F1C88.move_angle) * 0.7f;
                near_top.y += fast_sin_004F1C88(hero_004F1C88.move_angle) * 0.7f;
                if (coll_line(&point, &near_top, 2, 0, 0) != 0 && collision_hit_material() != 7) {
                    hero_004F1C88.speed_target = 0.10000001f;
                    accel = 0.004f;
                }
            }
            if (hero_004F1C88.state == 0xF) {
                accel = 0.0012f;
                hero_stick_move_004F1C88(0, 0.050000004f);
            }
            if (hero_004F1C88.ground_slope > 0.2617994f) {
                hero_004F1C88.speed_target = 0.0f;
                accel = hero_004F1C88.ground_slope * 0.0036000002f / 0.7853982f;
            }
        }
        hero_air_steer(accel);
    }
}
/* localdecomp:end func_L01_004F1C88 */

/* localdecomp:start func_L01_004F2880 */
#include "vu0.h"
extern s32 pad_pressed_within(s32,s32,s32,s32);
extern void hero_stick_move(s32,f32);
extern void *target_search(f32,f32,f32,f32,void *,s32,s32);
extern f32 fast_atan2(f32,f32);
extern void hero_set_up_component(void *,void *,f32);
/* Picks the attack's target within range, cone and rise, aiming along the stick direction when
   the stick is pushed and there is no strafe lock. Records the target and the direction and yaw
   to attack in, falling back to the aim direction without one. */
void hero_auto_aim(f32 range, f32 cone, f32 max_rise) {
    struct Hero *ratchet=(struct Hero *)&hero;
    vu0_q aim_direction;
    f32 aim_yaw;
    struct Moby *target_moby;
    if (ratchet->heading_locked != 0) return;
    aim_direction=*(vu0_q *)&ratchet->facing_dir;
    aim_yaw=ratchet->rot.z;
    if (ratchet->stick_mag > 0.5f && ratchet->lockon_strafing == 0 &&
        (ratchet->look_cam_mode != 1 || pad_pressed_within(40,2,0,0)==0)) {
        hero_stick_move(0,1.0f);
        aim_direction=*(vu0_q *)&ratchet->move_dir;
        ratchet->heading_locked=1;
        ratchet->melee_target=0;
        aim_yaw=ratchet->move_angle;
    }
    target_moby=target_search(range,aim_yaw,cone,max_rise,&aim_direction,-1,0);
    if (target_moby != 0 && (hero.melee_target == 0 || hero.heading_locked != 0)) {
        hero.attack_target_yaw=fast_atan2(target_moby->position.x-hero.pos.x,target_moby->position.y-hero.pos.y);
        vec_sub_ab(&hero.attack_dir,(u8 *)target_moby+0x10,&hero.pos);
        hero.melee_target=target_moby;
    } else {
        hero.attack_target_yaw=aim_yaw;
        *(vu0_q *)&hero.attack_dir=aim_direction;
    }
    hero_set_up_component(&hero.attack_dir,&hero.attack_dir,0.0f);
}
/* localdecomp:end func_L01_004F2880 */

/* localdecomp:start func_L01_004F2A08 */
typedef struct {
    u8 pad0[0x40];
    u8 matrix[0x40]; /* 0x40: his rotation */
    HeroSlopeLeanView pos; /* 0x80 */
    u8 pad90[0x35C - 0x90];
    s32 ground_moby;
    u8 pad360[0x368 - 0x360];
    s16 on_slope;
    u8 pad36A[0x25C4 - 0x36A];
    s32 state;
    u8 pad25C8[0x25EB - 0x25C8];
    u8 firing_held;
    u8 hold_type; /* 0 none, 1 one hand, 2 both */
    u8 pad25ED[0x25F4 - 0x25ED];
    u8 unk_25F4; /* 1: the clavicles drop near (330, 245, 138) */
    u8 pad25F5[0x2874 - 0x25F5];
    s16 arm_raised;
} H_4F2A08;
extern s32 level_current; /* the level */
extern HeroJointSprings hero_joint_springs;
extern void vec4_transform(f32 *out, void *a, void *b);
extern f32 vec_distance(void *a, void *b);
extern void hero_waist_spring_set_gains(f32 gain, f32 damping);

/*
 * On a slope, not firing a held gun, the waist leans with the ground's tilt (up to 21 deg; 7 deg
 * with a gun), the neck half of it back, the clavicles against it with a gun not raised; the tail
 * too.
 */
void hero_slope_lean(void) {
    HeroSlopeLeanView v; /* the ground's down in his frame, then a spot */
    f32 limit;
    f32 lean;
    f32 tilt;
    f32 tail;
    s32 near;

    if (level_current == 21) {
        return;
    }
    if (hero.gravity_boots_on != 0 && hero.firing_held == 0) {
        v.q = 0;
        v.v.z = -1.0f;
        vec4_transform(&v.v.x, &v, (*(H_4F2A08 *)&hero).matrix);
        hero_waist_spring_set_gains(0.018720001f, 0.432000041f);
        limit = 0.366519153f; /* 21 deg */
        if (hero.state == 0x72) {
            limit = 0.0872664601f; /* 5 deg */
        } else if (hero.state == 0x73 || hero.state == 4) {
            limit = 0.191986218f; /* 11 deg */
        }
        if (hero.hold_type != 0 && limit > 0.122173049f) {
            limit = 0.122173049f; /* 7 deg with a gun */
        }
        if (hero.ground_moby != 0 && limit > 0.157079637f) {
            limit = 0.157079637f; /* 9 deg on a moby */
        }
        if (hero.gun_points_up == 0) {
            lean = v.v.x * 0.698131680f; /* 40 deg */
            if (lean > limit) {
                lean = limit;
            } else if (lean < -limit) {
                lean = -limit;
            }
            hero_joint_springs.waist.target_y = lean;
            hero_joint_springs.neck.target_y = -lean * 0.5f;
            if (hero.hold_type != 0) {
                hero_joint_springs.other_clavicle.target_y = -lean;
                hero_joint_springs.gun_clavicle.target_y = -lean;
            }
        }
        tilt = -v.v.y * 0.698131680f;
        if (tilt > limit) {
            tilt = limit;
        } else if (tilt < -limit) {
            tilt = -limit;
        }
        hero_joint_springs.waist.target_x = tilt;
        hero_joint_springs.neck.target_x = -tilt * 0.25f;
        tail = -v.v.x * 1.22173047f; /* 70 deg */
        if (tail > 0.994837642f) {
            tail = 0.994837642f; /* 57 deg */
        }
        if (tail < -0.122173049f) {
            tail = -0.122173049f;
        }
        if (v.v.z > 0.850000024f) {
            if (tail < 1.39626336f) {
                tail = 1.39626336f; /* 80 deg */
            }
        } else if (v.v.z > 0.5f) {
            if (tail < 1.22173047f) {
                tail = 1.22173047f;
            }
        }
        tilt = v.v.y * 1.22173047f;
        hero_joint_springs.tail[0].target_y = tail * 0.569999993f;
        hero_joint_springs.tail[1].target_y = tail * 0.5f;
        hero_joint_springs.tail[2].target_y = tail * 0.5f;
        hero_joint_springs.tail[3].target_y = tail * 0.349999994f;
        if (tilt > 1.22173047f) {
            tilt = 1.22173047f;
        } else if (tilt < -1.22173047f) {
            tilt = -1.22173047f;
        }
        hero_joint_springs.tail[3].target_x = tilt;
        hero_joint_springs.tail[0].target_x = tilt * 0.699999988f;
        hero_joint_springs.tail[1].target_x = tilt * 0.699999988f;
        hero_joint_springs.tail[2].target_x = tilt * 0.699999988f;
    }
    if (hero.gravity_mode == 1) {
        v.q = 0;
        v.v.x = 330.0f;
        v.v.y = 245.0f;
        v.v.z = 138.0f;
        near = 0;
        if (vec_distance(&(*(H_4F2A08 *)&hero).pos, &v) < 35.0f) {
            near = 1;
        }
        if (hero.hold_type != 0 && near) {
            hero_joint_springs.gun_clavicle.gain = 0.0720000044f;
            hero_joint_springs.gun_clavicle.damping = 0.432000041f;
            hero_joint_springs.gun_clavicle.target_y = -0.226892799f;
            hero_joint_springs.other_clavicle.gain = 0.0720000044f;
            hero_joint_springs.other_clavicle.damping = 0.432000041f;
            hero_joint_springs.other_clavicle.target_y = -0.226892799f;
        }
    }
}
/* localdecomp:end func_L01_004F2A08 */

/* localdecomp:start func_L01_004F2E68 */
#include "vu0.h"

extern void hero_root_spring_set_gains(f32 a, f32 b);
extern void hero_chest_spring_set_gains(f32 a, f32 b);
extern void hero_neck_spring_set_gains(f32 a, f32 b);
extern f32 angle_sub(f32 a, f32 b);
extern f32 angle_add(f32 a, f32 b);
extern f32 fast_sin(f32 a);
extern f32 fast_cos(f32 a);
extern f32 hero_frame_yaw_004F2E68(void *a0, void *a1);

/*
 * Procedural joint offsets on top of the animation. Sideways strafing turns the root by the
 * strafe's angle to the hero's yaw; the walk, the glide and the jumps lean the body by the turn
 * and the yaw rate.
 */
void hero_body_twist(void)
{

    if (hero.lockon_strafing != 0 || (hero.look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
        if (0.150000006f < hero.stick_mag && hero.state != 0x0B && hero.state != 0x66 && hero.state != 0x69
            && hero.lockon_strafe_back == 0) {
            /* sideways strafe: the root turns to the strafe heading, minus the hero's yaw */
            f32 lean;

            hero_joint_springs.root.gain = 0.0532800034f;
            hero_joint_springs.waist.gain = 0.0360000022f;
            hero_joint_springs.root.damping = 0.388800025f;
            hero_joint_springs.waist.damping = 0.388800025f;
            if (hero.gravity_mode != 0) {
                lean = hero_frame_yaw_004F2E68((u8 *)&((struct Hero *)&hero)->lockon_strafe_heading_vec, 0);
            } else {
                lean = angle_sub(hero.lockon_strafe_heading, hero.rot.z);
            }
            hero_joint_springs.root.target_z = lean;
            hero_joint_springs.waist.target_z = -lean;
            return;
        }
    }

    if (hero.state == 2) {
        f32 damping = 0.200000003f;
        f32 gain = 0.0399999991f;
        hero_root_spring_set_gains(gain, damping);
        hero_waist_spring_set_gains(gain, damping);
        hero_chest_spring_set_gains(gain, damping);
        hero_neck_spring_set_gains(0.0199999996f, damping);
        if (hero.substate == 1) {
            f32 lean;
            f32 c;

            lean = hero.yaw_rate * 17.0f;
            if (1.39999998f < lean) {
                lean = 1.39999998f;
            } else if (lean < -1.39999998f) {
                lean = -1.39999998f;
            }
            {
                f32 lim = fabs_asm(hero.turn_left);
                if (lim * 3.0f < lean) {
                    lean = lim * 3.0f;
                } else {
                    lim = -lim;
                    if (lean < lim * 3.0f) {
                        lean = lim * 3.0f;
                    }
                }
            }
            if (hero.skid != 0) {
                if (1.10000002f < lean) {
                    lean = 1.10000002f;
                } else if (lean < -1.10000002f) {
                    lean = -1.10000002f;
                }
                hero_waist_spring_set_gains(0.0791999996f, 0.432000041f);
                hero_neck_spring_set_gains(0.100800008f, 0.432000041f);
                {
                    f32 lim = fabs_asm(hero.turn_left);
                    if (lim < lean) {
                        lean = lim;
                    } else if (lean < -lim) {
                        lean = -lim;
                    }
                }
            }
            c = -lean;
            hero_joint_springs.root.target_x = c * 0.109999999f;
            if (hero.skid != 0) {
                hero_joint_springs.root.target_x = hero_joint_springs.root.target_x * 0.25f;
            }
            {
                f32 speed = hero.speed_own_b / 0.114000008f;
                if (1.0f < speed) {
                    speed = 1.0f;
                }
                if (speed < 0.0f) {
                    speed = 0.0f;
                }
                hero_joint_springs.root.target_x = hero_joint_springs.root.target_x * speed;
            }
            hero_joint_springs.waist.target_z = lean * 0.310000002f;
            if (hero.skid != 0) {
                hero_joint_springs.waist.target_z = 0.0f;
            }
            {
            f32 a = fabs_asm(lean);
            hero_joint_springs.chest.target_x = lean * -0.150000006f;
            hero_joint_springs.neck.target_y = a * -0.150000006f;
            hero_joint_springs.tail[0].target_z = c * 0.349999994f;
            hero_joint_springs.neck.target_z = lean * 0.699999988f;
            hero_joint_springs.tail[1].target_z = c * 0.300000012f;
            hero_joint_springs.neck.target_x = a * 0.159999996f;
            hero_joint_springs.tail[1].target_y = a * 0.200000003f;
            hero_joint_springs.tail[2].target_z = c * 0.300000012f;
            hero_joint_springs.tail[0].target_y = a * 0.349999994f;
            hero_joint_springs.tail[3].target_z = c * 0.300000012f;
            }
            return;
        }
        {
        f32 turn_copy = hero.turn_left;
        f32 step;
        f32 c;

        if (hero.stick_mag < 0.800000012f && hero.state_timer < 33) {
            step = (f32)(33 - hero.state_timer) * 0.0872664601f;
            approach_float(&turn_copy, 0.0f, step);
        }
        c = turn_copy * 0.5f;
        if (0.800000012f < c) {
            c = 0.800000012f;
        } else if (c < -0.800000012f) {
            c = -0.800000012f;
        }
        c = c * fabs_asm(c) * 1.25f;
        hero_joint_springs.waist.target_z = c;
        hero_joint_springs.neck.target_z = c;
        hero_joint_springs.neck.target_y = fabs_asm(c) * 0.25f;
        hero_joint_springs.tail[0].target_z = -c * 0.349999994f;
        hero_joint_springs.tail[1].target_z = -c * 0.300000012f;
        hero_joint_springs.tail[2].target_z = -c * 0.300000012f;
        hero_joint_springs.tail[3].target_z = -c * 0.300000012f;
        }
        return;
    }

    if (hero.state == 8) {
        f32 c;
        f32 a;

        hero_root_spring_set_gains(0.00800000038f, 0.0799999982f);
        hero_waist_spring_set_gains(0.0149999997f, 0.0799999982f);
        hero_chest_spring_set_gains(0.0149999997f, 0.0799999982f);
        hero_neck_spring_set_gains(0.00800000038f, 0.100000001f);
        c = hero.turn_left * 1.60000002f;
        if (1.25f < c) {
            c = 1.25f;
        } else if (c < -1.25f) {
            c = -1.25f;
        }
        hero_joint_springs.root.target_x = -c * 0.519999981f;
        if (0.280000001f < hero_joint_springs.root.target_x) {
            hero_joint_springs.root.target_x = 0.280000001f;
        } else if (hero_joint_springs.root.target_x < -0.280000001f) {
            hero_joint_springs.root.target_x = -0.280000001f;
        }
        hero_joint_springs.neck.target_z = c * 1.20000005f;
        hero_joint_springs.waist.target_z = c * 0.579999983f;
        hero_joint_springs.chest.target_x = c * -0.280000001f;
        if (0.600000024f < hero_joint_springs.neck.target_z) {
            hero_joint_springs.neck.target_z = 0.600000024f;
        } else if (hero_joint_springs.neck.target_z < -0.600000024f) {
            hero_joint_springs.neck.target_z = -0.600000024f;
        }
        hero_joint_springs.neck.target_y = fabs_asm(c) * 0.200000003f;
        if (0.200000003f < hero_joint_springs.neck.target_y) {
            hero_joint_springs.neck.target_y = 0.200000003f;
        } else if (hero_joint_springs.neck.target_y < -0.200000003f) {
            hero_joint_springs.neck.target_y = -0.200000003f;
        }
        hero_joint_springs.neck.target_x = fabs_asm(c) * 0.159999996f;
        hero_joint_springs.tail[0].target_z = -c * 0.349999994f;
        hero_joint_springs.tail[1].target_z = -c * 0.300000012f;
        hero_joint_springs.tail[2].target_z = -c * 0.300000012f;
        hero_joint_springs.tail[3].target_z = -c * 0.300000012f;
        return;
    }

    if (hero.state == 0x87) {
        f32 c;
        f32 a;
        f32 step;
        hero_root_spring_set_gains(0.0170000009f, 0.330000013f);
        hero_waist_spring_set_gains(0.0149999997f, 0.25f);
        hero_chest_spring_set_gains(0.0149999997f, 0.25f);
        hero_neck_spring_set_gains(0.00800000038f, 0.25f);
        c = hero.turn_left * 0.699999988f;
        if (1.20000005f < c) {
            c = 1.20000005f;
        } else if (c < -1.20000005f) {
            c = -1.20000005f;
        }
        hero_joint_springs.root.target_x = -c * 0.519999981f;
        if (0.280000001f < hero_joint_springs.root.target_x) {
            hero_joint_springs.root.target_x = 0.280000001f;
        } else if (hero_joint_springs.root.target_x < -0.280000001f) {
            hero_joint_springs.root.target_x = -0.280000001f;
        }
        hero_joint_springs.neck.target_z = c * 1.20000005f;
        hero_joint_springs.waist.target_z = c * 0.579999983f;
        hero_joint_springs.chest.target_x = c * -0.280000001f;
        if (0.600000024f < hero_joint_springs.neck.target_z) {
            hero_joint_springs.neck.target_z = 0.600000024f;
        } else if (hero_joint_springs.neck.target_z < -0.600000024f) {
            hero_joint_springs.neck.target_z = -0.600000024f;
        }
        hero_joint_springs.neck.target_x = fabs_asm(c) * 0.159999996f;
        hero_joint_springs.root.target_y = angle_add(hero_joint_springs.root.target_y, -0.122173049f);
        if (0.100000001f < hero.stick_mag) {
            a = angle_sub(hero.move_angle, hero.rot.z);
            step = hero.stick_mag * 0.610865235f;
            hero_joint_springs.root.target_x = -fast_sin(a) * step;
            hero_joint_springs.root.target_y = angle_add(hero_joint_springs.root.target_y, fast_cos(a) * step);
            if (0.471238881f < hero_joint_springs.root.target_x) {
                hero_joint_springs.root.target_x = 0.471238881f;
            } else if (hero_joint_springs.root.target_x < -0.471238881f) {
                hero_joint_springs.root.target_x = -0.471238881f;
            }
            if (0.471238881f < hero_joint_springs.root.target_y) {
                hero_joint_springs.root.target_y = 0.471238881f;
            } else if (hero_joint_springs.root.target_y < -0.471238881f) {
                hero_joint_springs.root.target_y = -0.471238881f;
            }
        }
        hero_joint_springs.other_clavicle.gain = 0.0250000004f;
        hero_joint_springs.other_clavicle.damping = 0.370000005f;
        hero_joint_springs.gun_clavicle.gain = 0.0250000004f;
        hero_joint_springs.gun_clavicle.damping = 0.370000005f;
        {
            f32 lean;
            s32 arm_one = 1;
            s32 arm_two = 1;
            if (hero.hold_type == 1) {
                arm_two = 0;
            } else if (hero.hold_type == 2) {
                arm_one = 0;
                arm_two = 0;
            }
            lean = angle_add(hero.vel.z * 5.0f, 0.296705961f);
            if (arm_one != 0) {
                hero_joint_springs.other_clavicle.target_z = -0.34906584f;
                hero_joint_springs.other_clavicle.target_x = -lean;
                if (0.610865235f < -lean) {
                    hero_joint_springs.other_clavicle.target_x = 0.610865235f;
                } else if (-lean < -0.610865235f) {
                    hero_joint_springs.other_clavicle.target_x = -0.610865235f;
                }
            }
            if (arm_two != 0) {
                hero_joint_springs.gun_clavicle.target_x = lean;
                hero_joint_springs.gun_clavicle.target_z = 0.34906584f;
                if (0.610865235f < lean) {
                    hero_joint_springs.gun_clavicle.target_x = 0.610865235f;
                } else if (lean < -0.610865235f) {
                    hero_joint_springs.gun_clavicle.target_x = -0.610865235f;
                }
            }
        }
        hero_joint_springs.neck.target_y = -hero.vel.z * 7.69999981f;
        if (0.645771801f < hero_joint_springs.neck.target_y) {
            hero_joint_springs.neck.target_y = 0.645771801f;
        } else if (hero_joint_springs.neck.target_y < -0.645771801f) {
            hero_joint_springs.neck.target_y = -0.645771801f;
        }
        hero_joint_springs.tail[0].target_z = -c * 0.349999994f;
        hero_joint_springs.tail[1].target_z = -c * 0.300000012f;
        hero_joint_springs.tail[2].target_z = -c * 0.300000012f;
        hero_joint_springs.tail[3].target_z = -c * 0.300000012f;
        return;
    }

    if (hero.state_type == 2 || hero.state_type == 4) {
        f32 c;
        hero_root_spring_set_gains(0.0399999991f, 0.200000003f);
        hero_waist_spring_set_gains(0.0399999991f, 0.200000003f);
        hero_chest_spring_set_gains(0.0399999991f, 0.200000003f);
        hero_neck_spring_set_gains(0.0199999996f, 0.200000003f);
        c = hero.turn_left;
        if (1.39999998f < c) {
            c = 1.39999998f;
        } else if (c < -1.39999998f) {
            c = -1.39999998f;
        }
        hero_joint_springs.waist.target_z = c * 0.289999992f;
        hero_joint_springs.chest.target_x = c * -0.270000011f;
        hero_joint_springs.neck.target_z = c * 0.870000005f;
        hero_joint_springs.tail[0].target_z = -c * 0.349999994f;
        hero_joint_springs.tail[1].target_z = -c * 0.300000012f;
        hero_joint_springs.tail[2].target_z = -c * 0.300000012f;
        hero_joint_springs.tail[3].target_z = -c * 0.300000012f;
    }
}
/* localdecomp:end func_L01_004F2E68 */

/* localdecomp:start func_L01_004F3BE0 */
#include "vu0.h"
extern Springs hero_joint_springs_004F3BE0;
/* Clank's version of the body twist: sets joint spring targets from the yaw rate and speed in
   state 0x40 and from the remaining turn in state 0x4B and state types 2 and 4. */
void hero_body_twist_clank(void) {
    if (hero.state == 0x40) {
        f32 turn = hero.yaw_rate * 9.0f;
        f32 speed_fraction;
        f32 opposite_turn;
        if (turn > 0.7f) turn = 0.7f;
        else if (turn < -0.7f) turn = -0.7f;
        turn = turn * fabs_asm(turn) * 1.25f;
        opposite_turn = -turn;
        hero_joint_springs_004F3BE0.unk_1240 = opposite_turn * 0.2f;
        speed_fraction = hero.speed_own_b / 0.06000000238418579f;
        if (speed_fraction > 1.0f) speed_fraction = 1.0f;
        if (speed_fraction < 0.0f) speed_fraction = 0.0f;
        hero_joint_springs_004F3BE0.unk_1240 *= speed_fraction;
        hero_joint_springs_004F3BE0.unk_10E8 = turn;
        hero_joint_springs_004F3BE0.unk_10E0 = opposite_turn * 0.35f;
        hero_joint_springs_004F3BE0.unk_1198 = turn * 1.35f;
        hero_joint_springs_004F3BE0.unk_1194 = fabs_asm(turn) * 0.25f;
    } else if (hero.state == 0x4B) {
        f32 turn = hero.turn_left * 1.6f;
        if (turn > 1.25f) turn = 1.25f;
        else if (turn < -1.25f) turn = -1.25f;
        hero_joint_springs_004F3BE0.unk_1240 = -turn * 0.52f;
        if (hero_joint_springs_004F3BE0.unk_1240 > 0.28f) hero_joint_springs_004F3BE0.unk_1240 = 0.28f;
        else if (hero_joint_springs_004F3BE0.unk_1240 < -0.28f) hero_joint_springs_004F3BE0.unk_1240 = -0.28f;
        hero_joint_springs_004F3BE0.unk_1198 = turn * 1.7f;
        hero_joint_springs_004F3BE0.unk_10E8 = turn * 0.58f;
        if (hero_joint_springs_004F3BE0.unk_1198 > 0.7f) hero_joint_springs_004F3BE0.unk_1198 = 0.7f;
        else if (hero_joint_springs_004F3BE0.unk_1198 < -0.7f) hero_joint_springs_004F3BE0.unk_1198 = -0.7f;
        hero_joint_springs_004F3BE0.unk_1194 = fabs_asm(turn) * 0.2f;
        if (hero_joint_springs_004F3BE0.unk_1194 > 0.2f) hero_joint_springs_004F3BE0.unk_1194 = 0.2f;
        else if (hero_joint_springs_004F3BE0.unk_1194 < -0.2f) hero_joint_springs_004F3BE0.unk_1194 = -0.2f;
        hero_joint_springs_004F3BE0.unk_1190 = fabs_asm(turn) * 0.16f;
    } else if (hero.state_type == 2 || hero.state_type == 4) {
        f32 turn = hero.turn_left;
        if (turn > 1.4f) turn = 1.4f;
        else if (turn < -1.4f) turn = -1.4f;
        hero_joint_springs_004F3BE0.unk_10E8 = turn * 0.29f;
        hero_joint_springs_004F3BE0.unk_1198 = turn * 0.87f;
    }
}
/* localdecomp:end func_L01_004F3BE0 */

/* localdecomp:start func_L01_004F3F40 */
typedef struct {
    /* 0x000 */ u8 pad0[0xCC8];
    /* 0xCC8 */ f32 lean;
    /* 0xCCC */ u8 padCCC[0xCF8 - 0xCCC];
    /* 0xCF8 */ f32 speed;
    /* 0xCFC */ u8 padCFC[8];
    /* 0xD04 */ f32 gain;
    /* 0xD08 */ f32 damping;
    /* 0xD0C */ f32 reset;
} S_004F3F40;
extern u8 D_001D5464_004F3F40[16] __attribute__((section(".sdata")));
extern f32 big_clank_scale;

/* While Clank is on the hero's back, sets the spring targets that sway him against the turn in
   state 2, scaled by 1024 over his moby's scale. */
void hero_back_clank_sway(void) {
    f32 scale;
    f32 turn_left;
    f32 lean;
    f32 speed;

    if (hero.item_slots[3].moby2 == 0) return;
    if (D_001D5464_004F3F40[12]) {
        ((S_004F3F40 *)&hero_joint_springs)->reset = big_clank_scale;
    }
    scale = 1024.0f / hero.item_slots[3].moby2->scale;
    if (hero.state == 2) {
        turn_left = hero.turn_left;
        ((S_004F3F40 *)&hero_joint_springs)->gain = 0.02f;
        ((S_004F3F40 *)&hero_joint_springs)->damping = 0.35f;
        if (turn_left > 1.4f) turn_left = 1.4f;
        else if (turn_left < -1.4f) turn_left = -1.4f;
        lean = -turn_left * 1.2f;
        if (lean > DEG_TO_RAD(75.0f)) lean = DEG_TO_RAD(75.0f);
        else if (lean < -DEG_TO_RAD(75.0f)) lean = -DEG_TO_RAD(75.0f);
        ((S_004F3F40 *)&hero_joint_springs)->lean = lean;
        speed = 0.1f;
        speed += fabs_asm(turn_left) * speed;
        if (speed > 0.07f) speed = 0.07f;
        ((S_004F3F40 *)&hero_joint_springs)->speed = speed * scale;
    }
}
/* localdecomp:end func_L01_004F3F40 */

/* localdecomp:start func_L01_004F40A8 */
#include "vu0.h"
extern void matrix_from_angles(void *, void *);
extern void matrix_transpose_rotation(void *, void *);
extern f32 fast_atan2(f32 a, f32 b);

/* Takes a vector into the frame of the hero's body moby and writes two angles: the sideways
   tilt, then the negated angle from up toward forward. Used for ground normals. */
void hero_local_tilt_angles(vu0_v4 *normal, f32 *angles) {
    vu0_v4 body_matrix[4];
    vu0_v4 inverse_matrix[4];
    vu0_v4 local;

    local = *normal;
    matrix_from_angles(body_matrix, (u8 *)hero_moby[0] + 0xF0);
    matrix_transpose_rotation(inverse_matrix, body_matrix);
    vec4_transform(&local.x, &local, inverse_matrix);
    angles[0] = fast_atan2(sqrt_asm(local.x * local.x + local.z * local.z), local.y);
    angles[1] = -fast_atan2(local.z, local.x);
}
/* localdecomp:end func_L01_004F40A8 */

/* localdecomp:start func_L01_004F4148 */
#include "vu0.h"
extern u8 hero_tilt_spring_rate[];
extern u8 hero_rotation[];
extern f32 fast_atan2(f32, f32);
extern void vec3_cross(void *, void *, void *);
extern void mat4_from_euler_ee(void *, void *);
extern void mat4_multiply(void *, void *, void *);
extern void vec4_transform(f32 *, void *, void *);
extern f32 angle_spring(f32 *, void *, s32, f32, f32, f32, f32);
extern void matrix_to_angles(void *, void *);
/* Builds into out the hero's matrix tilted so that its up axis turns toward direction. With
   out_angles the whole tilt is applied at once and the angles go there; without it the tilt
   angle is sprung with a, b and c and the angles go to the hero's rotation. */
void hero_tilt_toward_up(void *new_up, vu0_q *out, void *out_angles, f32 gain, f32 damping, f32 cap) {
    vu0_v4 m0[4], m1[4], rotation, axis;
    f32 step_angle = 0.0f;
    f32 dot, tilt_angle, roll, pitch;
    out[0] = ((vu0_q *)&hero)[0];
    out[1] = ((vu0_q *)&hero)[1];
    out[2] = ((vu0_q *)&hero)[2];
    out[3] = ((vu0_q *)&hero)[3];
    dot = vec3_dot(new_up, &out[2]);
    tilt_angle = fast_atan2(dot, sqrt_asm(1.0f - dot * dot));
    vec3_cross(&axis, new_up, &out[2]);
    if (axis.z < 0.99f) {
        roll = fast_atan2(axis.x, axis.y);
        rotation.x = 0.0f;
        rotation.y = 0.0f;
        rotation.z = -roll;
        mat4_from_euler_ee(m1, &rotation);
        mat4_multiply(out, m1, out);
        vec4_transform(&axis.x, &axis, m1);
        pitch = fast_atan2(axis.z, axis.x);
        rotation.x = 0.0f;
        rotation.z = 0.0f;
        rotation.y = -pitch;
        mat4_from_euler_ee(m0, &rotation);
        mat4_multiply(out, m0, out);
        vec4_transform(&axis.x, &axis, m0);
    } else {
        roll = 0.0f;
        pitch = roll;
    }
    if (out_angles) {
        rotation.z = tilt_angle;
        rotation.x = 0;
    } else {
        angle_spring(&step_angle, hero_tilt_spring_rate, 0, tilt_angle, gain, damping, cap);
        rotation.z = step_angle;
        rotation.x = 0;
    }
    rotation.y = 0;
    mat4_from_euler_ee(m1, &rotation);
    mat4_multiply(out, m1, out);
    rotation.y = pitch;
    rotation.z = 0;
    mat4_from_euler_ee(m0, &rotation);
    mat4_multiply(out, m0, out);
    rotation.z = roll;
    rotation.y = 0;
    mat4_from_euler_ee(m1, &rotation);
    mat4_multiply(out, m1, out);
    if (out_angles) matrix_to_angles(out, out_angles);
    else matrix_to_angles(out, hero_rotation);
}
/* localdecomp:end func_L01_004F4148 */

/* localdecomp:start func_L01_004F4410 */
#include "vu0.h"
extern void hero_tilt_toward_up(void *, vu0_q *, void *, f32, f32, f32);
/* Aligns the hero to the ground normal (or against gravity in gravity mode 2), sprung over
   several frames. In mode 1, while airborne, it also shifts him so that a point 0.8 units above
   his feet stays put through the turn. */
void hero_align_to_ground(void) {
    vu0_q matrix[4];
    vu0_v4 up, old_pivot, new_pivot, copy;
    struct Hero *h = (struct Hero *)&hero;
    f32 gain, damping;
    *(vu0_q *)&up = 0;
    *(vu0_q *)&old_pivot = 0;
    *(vu0_q *)&new_pivot = 0;
    up.z = 1.0f;
    new_pivot.z = old_pivot.z = 0.8f;
    vec4_transform(&old_pivot.x, &old_pivot, h);
    gain = 0.05040000379085541f;
    damping = 0.4320000410079956f;
    { s32 mode = h->gravity_mode;
    up = h->ground_normal;
    if (mode == 2) vec_scale((Vec4_3A8 *)&up, (Vec4_3A8 *)&h->down, -1.0f); }
    if (h->gravity_mode == 1 && (h->air_frames < 8 || h->ground_clearance < 1.0f))
        up = h->ground_normal;
    if (hero.air_frames != 0 && hero.unk_218 != 0) gain = damping = 0.001440000138245523f;
    h = (struct Hero *)&hero;
    if (h->look_cam_mode) vec_rotate_by_matrix(&h->look_cam_facing, &h->look_cam_facing, &h->unk_40);
    hero_tilt_toward_up(&up, matrix, 0, gain, damping, 0.0f);
    if (h->look_cam_mode) vec_rotate_by_matrix(&h->look_cam_facing, &h->look_cam_facing, matrix);
    if (h->gravity_mode == 1 && h->air_frames != 0) {
        vec4_transform(&new_pivot.x, &new_pivot, matrix);
        __asm__(
            "lqc2 $vf1, %2\n\t"
            "lqc2 $vf2, %0\n\t"
            "vsub.xyz $vf2, $vf2, $vf1\n\t"
            "lqc2 $vf1, %3\n\t"
            "sqc2 $vf1, %1\n\t"
            "sqc2 $vf2, %0\n\t"
            "lqc2 $vf1, %0\n\t"
            "lqc2 $vf2, %1\n\t"
            "vadd.xyz $vf1, $vf1, $vf2\n\t"
            "sqc2 $vf1, %0"
            : "+m"(h->pos), "=m"(copy)
            : "m"(new_pivot), "m"(old_pivot)
            : "vf1", "vf2");
    }
}
/* localdecomp:end func_L01_004F4410 */

/* localdecomp:start func_L01_004F45F0 */
extern f32 angle_spring_004F45F0(void *, f32, void *, f32, f32, f32, s32);
extern void hero_rotate_by_angles(f32, f32, f32);
extern void hero_align_to_ground(void);
/* Keeps the hero's tilt up to date: in gravity mode 0 it springs his x and y angles back to
   upright (except in a few states), in modes 1 and 2 it aligns him with the ground. */
void hero_update_tilt(void) {
    vu0_q angles;
    struct Hero *ratchet = (struct Hero *)&hero;
    s32 gravity_mode = ratchet->gravity_mode;
    if (ratchet->unk_218) gravity_mode = 1;
    switch (gravity_mode) {
    case 0: {
        s32 state = ratchet->state;
        if (state == 36 || state == 37 || ratchet->state_type == 17 || state == 121 || state == 48 || state == 44 || state == 43) return;
        angles = *(vu0_q *)&ratchet->rot;
        angle_spring_004F45F0(&angles, 0.0f, &ratchet->rot_spring_velocity, 0.02160000056028366f, 0.4320000410079956f, 0.10471975803375244f, 0);
        angle_spring_004F45F0((u8 *)&angles + 4, 0.0f, &ratchet->unk_A4, 0.02160000056028366f, 0.4320000410079956f, 0.10471975803375244f, 0);
        hero_rotate_by_angles(ratchet->rot_spring_velocity, ratchet->unk_A4, 0.0f);
        break;
    }
    case 1:
    case 2:
        ((void (*)(s32))hero_align_to_ground)(gravity_mode);
        break;
    }
}
/* localdecomp:end func_L01_004F45F0 */

/* localdecomp:start func_L01_004F4730 */

/* Shortens the horizontal residual velocity by decel and adds it to the intended velocity; this
   is the short slide after the stick is released. */
void hero_decay_residual(f32 decel) {
    f32 length = hero_frame_length_xy(&*(vu0_q *)&hero.momentum);
    f32 zero;
    f32 new_length;
    if (0.001f < length) {
        zero = 0.0f;
        hero_set_up_component(&*(vu0_q *)&hero.momentum, &*(vu0_q *)&hero.momentum, zero);
        new_length = length - decel;
        if (new_length < zero) {
            new_length = zero;
        }
        hero_frame_set_length_xy(&*(vu0_q *)&hero.momentum, &*(vu0_q *)&hero.momentum, new_length);
        vec_add_ba(&*(vu0_q *)&hero.intended_vel, &*(vu0_q *)&hero.intended_vel, &*(vu0_q *)&hero.momentum);
    } else {
        qzero(&*(vu0_q *)&hero.momentum);
    }
}
/* localdecomp:end func_L01_004F4730 */

/* localdecomp:start func_L01_004F47F0 */
#include "vu0.h"
extern struct Pad *hero_pad;
/* One frame of stick-driven movement on the ground: turns the hero, moves his intended velocity
   toward the stick direction at walking speed (with any push), adds a drift down slopes, slides
   along walls and snaps his height to the ground when close. */
void hero_ground_move(void) {
 extern void hero_stick_move(s32,f32);
 extern s32 pad_pressed_within(s32,s32,s32,s32);
 extern void hero_strafe_walk(void);
 extern void hero_body_twist(void);
 extern void hero_turn_towards(s32,f32,f32,f32);
 extern f32 fast_cos(f32);
 extern f32 fast_sin(f32);
 extern void hero_push_decay(f32,f32);
 extern f32 vec_length_xy(void *);
 extern f32 vec3_dot(void *,void *);
 extern f32 vec_length(void *);
 extern void vec_set_length(void *,void *,f32);
 extern f32 fast_atan2(f32,f32);
 extern void vec_scale(Vec4_3A8 *,Vec4_3A8 *,f32);
 extern void hero_wall_slide(s32);
 vu0_v4 wanted,original,push,delta,slope_change;
 f32 heading,opposing,accel,component,length,rate;
 hero_stick_move(0,1.0f);
 if(hero.lockon_strafing ||
   (hero.look_cam_mode==1 && pad_pressed_within(40,2,0,0))) {
  hero_strafe_walk();
  hero_body_twist();
 } else {
  hero_turn_towards(0,0.028800001367926598f,0.2880000174045563f,0.07330383360385895f);
 }
 if(hero.state==19) {
  if(hero.stick_mag<0.2f)
   hero.move_angle=hero.rot.z;
  hero.speed_target=0.4f;
 } else if(hero.state==21) {
  hero.speed_target=0;
 }
 heading=hero.move_angle;
 if(hero.lockon_strafing ||
   (hero.look_cam_mode==1 && pad_pressed_within(40,2,0,0))) {
  heading=hero.lockon_strafe_heading;
 }
 wanted.x=fast_cos(heading)*(hero.speed_target*0.11800000816583633f);
 wanted.y=fast_sin(heading)*(hero.speed_target*0.11800000816583633f);
 wanted.z=0;
 original=wanted;
 if(hero.impulse_speed>0) {
  hero_push_decay(0.7f,0.0f);
  push=hero.move_impulse;
  vec_add_ba(&wanted,&wanted,&hero.move_impulse);
  qzero(&hero.move_impulse);
 }
 opposing=-(hero.intended_vel.x*wanted.x+
          hero.intended_vel.y*wanted.y);
 if(opposing>0) {
  opposing/=vec_length_xy(&wanted);
  opposing/=vec_length_xy(&hero.intended_vel);
 }
 if(opposing>1) opposing=1;
 if(opposing<0) opposing=0;
 accel=hero.speed_target*0.0009800000116229057f;
 accel+=opposing*0.000800000037997961f;
 if(hero_pad->hands_off_stick) accel=0.00044000003254041076f;
 if(hero.state==19 &&
    hero.state_timer<12 &&
    hero.speed_own_a<0.06000000238418579f) accel=0.004399999976158142f;
 if(hero.speed_own_a>0.11800000816583633f) accel=0.0052000004798173904f;
 if(hero.impulse_speed>0) {
  component=-vec3_dot(&original,&push);
  length=vec_length(&original);
  if(length>0) component/=length;
  length=vec_length_xy(&push);
  rate=(length-component)/length*0.0012000000569969416f;
  if(hero.stick_mag<0.3f && rate<0.0012000000569969416f) rate=0.0012000000569969416f;
  if(rate>accel) accel=rate;
 }
 vec_sub_ab(&delta,&wanted,((u8 *)&hero+0x140));
 delta.z=0;
 if(vec_length(&delta)>accel) vec_set_length(&delta,&delta,accel);
 vec_add_ab(((u8 *)&hero+0xf0),((u8 *)&hero+0x140),&delta);
 /* On slopes over 5 degrees, drift toward the slope's direction. */
 if(hero.ground_slope>0.0872664600610733f) {
  f32 slope_heading,slope_rate,slope_amount;
  slope_heading=fast_atan2(hero.ground_normal.x,hero.ground_normal.y);
  slope_amount=hero.ground_slope*0.1600000113248825f/0.7853981852531433f;
  slope_rate=hero.ground_slope*0.0034000002779066563f/0.7853981852531433f;
  delta.x=fast_cos(slope_heading)*slope_amount;
  delta.y=fast_sin(slope_heading)*slope_amount;
  delta.z=0;
  vec_sub_ba(&slope_change,&delta,((u8 *)&hero+0xf0));
  slope_change.z=0;
  if(vec_length(&slope_change)>slope_rate) vec_set_length(&slope_change,&slope_change,slope_rate);
  vec_add_ab(((u8 *)&hero+0xf0),((u8 *)&hero+0xf0),&slope_change);
 }
 delta=*(vu0_v4 *)&hero.intended_vel;
 delta.z=0;
 hero.unk_3E0=vec3_dot(&delta,&wanted);
 { f32 length=vec_length(&wanted);
 if(length>0) hero.unk_3E0/=length*0.11800000816583633f; }
 hero_wall_slide(0);
 if(hero.last_slope<0.01745329238474369f &&
    hero.ground_pitch>0.0872664600610733f) {
  vec_scale((Vec4_3A8 *)((u8 *)&hero+0xf0),(Vec4_3A8 *)((u8 *)&hero+0xf0),
                fast_cos(hero.ground_pitch));
 }
 hero.last_slope=hero.ground_pitch;
 if(fabs_asm(hero.pos.z-hero.ground_z)<0.15f)
  hero.pos.z=hero.ground_z;
}
/* localdecomp:end func_L01_004F47F0 */

/* localdecomp:start func_L01_004F4E20 */
extern u8 hero_rotation_matrix[];
extern void angle_sub_directed(void *p, f32 a, f32 b);

/* Returns the vector's yaw in the hero's frame; a nonzero direction makes it the angle turned
   that way only. */
void hero_frame_yaw(void *vector, void *direction)
{
    f32 local[4];
    vec4_transform(local, vector, hero_rotation_matrix);
    angle_sub_directed(direction, fast_atan2(local[0], local[1]), 0.0f);
}
/* localdecomp:end func_L01_004F4E20 */

/* localdecomp:start func_L01_004F4E70 */


typedef struct {
    u8 pad0[0x80];
    vu0_q pos;
    u8 pad90[0xBF8 - 0x90];
    HeroWallSlideView *own_moby;
    u8 padBFC[0x25C0 - 0xBFC];
    HeroWallSlideView *body_moby;
    u8 pad25C4[0x25E4 - 0x25C4];
    u8 body_kind;
} S_4F1068;

extern s32 moby_play_sound(s32 a0, s32 a1, HeroWallSlideView *a2);

/* Plays a sound on the hero's body moby, or while disguised on Ratchet's own moby after moving
   it to the hero. Returns the sound slot, or -1 when the disguise case has no moby. */
s32 hero_play_sound(s32 sound, s32 flags) {
    S_4F1068 *ratchet = ((S_4F1068 *)&hero);
    if (ratchet->body_kind == 3) {
        if (ratchet->own_moby != 0) {
            ratchet->own_moby->pos = ratchet->pos;
            return moby_play_sound(sound, flags, ratchet->own_moby);
        }
    } else {
        return moby_play_sound(sound, flags, ratchet->body_moby);
    }
    return -1;
}
/* localdecomp:end func_L01_004F4E70 */

/* localdecomp:start func_L01_004F4ED0 */
extern void class_sounds_stop(s32, s32);
/* Stops the playing sounds with this number on the hero's body moby. */
void hero_sound_stop(s32 sound) {
    class_sounds_stop(sound, hero_moby[0]);
}
/* localdecomp:end func_L01_004F4ED0 */

/* localdecomp:start func_L01_004F4EF8 */
extern void hero_sound_stop(s32);
/* Stops sound 25 on the hero's body moby. */
void hero_wall_slide_sound_stop(void) {
    hero_sound_stop(25);
}
/* localdecomp:end func_L01_004F4EF8 */

/* localdecomp:start func_L01_004F4F18 */

typedef struct {
    u8 pad[10124];
    s32 slot[9];
    s32 id[9];
} SlotMap;


/* Keeps a sound playing in one of the hero's sound slots: starts it on the moby unless that slot
   already holds a live sound of the same moby. */
void hero_loop_sound_start(s32 slot, s32 moby, s32 sound) {
    s32 handle;
    struct SoundSlot *playing;

    handle = (*(SlotMap *)&hero).slot[slot];
    if (handle != -1) {
        playing = (struct SoundSlot *)(sound_slots_base + handle * 128);
        if (playing->owner == moby && playing->state != 0) {
            goto done;
        }
    }
    (*(SlotMap *)&hero).slot[slot] = ((s32 (*)(s32, s32, s32))moby_play_sound)(sound, 4, moby);
done:
    (*(SlotMap *)&hero).id[slot] = moby;
}
/* localdecomp:end func_L01_004F4F18 */

/* localdecomp:start func_L01_004F4FC0 */
typedef struct {
    /* 0x00 */ s16 on;
    /* 0x02 */ s16 a;
    /* 0x04 */ s16 b;
    /* 0x06 */ s16 flags;
} Slot_4F4FC0;
/* Queues a delayed sound in the first free of the hero's 8 entries, to play after delay frames;
   does nothing when all are in use. */
void hero_queue_sound(s32 sound, s32 delay, s32 flags) {
    u8 *ratchet = (u8 *)&hero;
    Slot_4F4FC0 *entry = (Slot_4F4FC0 *)(ratchet + 0x274C);
    s32 i = 0;
    do {
        if (entry->on == 0) {
            entry->on = 1;
            entry->flags = flags;
            entry->b = delay;
            entry->a = sound;
            return;
        }
        i++;
        entry++;
    } while (i < 8);
}
/* localdecomp:end func_L01_004F4FC0 */

/* localdecomp:start func_L01_004F5010 */
extern s32 timer_tick_short(s16 *);
extern void hero_footstep_sound(s32, s32, s32, s32);
typedef struct {
    /* 0x00 */ s16 on;
    /* 0x02 */ s16 sound;
    /* 0x04 */ s16 timer;
    /* 0x06 */ s16 arg;
} HeroDelayedSound;
typedef struct {
    /* 0x0000 */ u8 pad[0x147F];
    /* 0x147F */ u8 ground_sound_class;
    /* 0x1480 */ u8 pad1480[0x274C - 0x1480];
    /* 0x274C */ HeroDelayedSound slot[8];
} Hero_004F5010;

/* Counts down the hero's 8 delayed sounds and plays each one as it expires; sound 0x1B stands
   for a footstep. */
void UpdateDelayedSounds(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (timer_tick_short(&((Hero_004F5010 *)&hero)->slot[i].timer) == 2) {
            ((Hero_004F5010 *)&hero)->slot[i].on = 0;
            if (((Hero_004F5010 *)&hero)->slot[i].sound == 0x1B) {
                hero_footstep_sound(hero.ground_sound_class, 1, 1, 0x32);
            } else {
                hero_play_sound(((Hero_004F5010 *)&hero)->slot[i].sound, ((Hero_004F5010 *)&hero)->slot[i].arg);
            }
        }
    }
}
/* localdecomp:end func_L01_004F5010 */

/* localdecomp:start func_L01_004F50C8 */
#include "vu0.h"
typedef struct {
    /* 0x0000 */ u8 pad0[0x80];
    /* 0x0080 */ vu0_q pos;
    /* 0x0090 */ vu0_v4 rot;
    /* 0x00A0 */ u8 padA0[0x36E - 0xA0];
    /* 0x036E */ s16 active;
    /* 0x0370 */ u8 pad370[0x3C0 - 0x370];
    /* 0x03C0 */ s32 platform;
    /* 0x03C4 */ s32 flags;
    /* 0x03C8 */ u8 pad3C8[0xBF8 - 0x3C8];
    /* 0x0BF8 */ void *own_moby;
    /* 0x0BFC */ u8 padBFC[0x1580 - 0xBFC];
    /* 0x1580 */ f32 look_cam_yaw;
    /* 0x1584 */ u8 pad1584[0x15A0 - 0x1584];
    /* 0x15A0 */ s32 unk_15A0;
    /* 0x15A4 */ u8 pad15A4[0x1630 - 0x15A4];
    /* 0x1630 */ vu0_q look_cam_facing;
    /* 0x1640 */ u8 pad1640[0x16CC - 0x1640];
    /* 0x16CC */ f32 look_eye_height;
    /* 0x16D0 */ u8 unk_16D0[0x4C0];
    /* 0x1B90 */ u8 unk_1B90[0x150];
    /* 0x1CE0 */ u8 unk_1CE0[0x8E0];
    /* 0x25C0 */ u8 *moby;
    /* 0x25C4 */ u8 pad25C4[8];
    /* 0x25CC */ s32 state_type;
    /* 0x25D0 */ u8 pad25D0[0x26F8 - 0x25D0];
    /* 0x26F8 */ s32 pos_history_count;
    /* 0x26FC */ u8 pad26FC[0x27FC - 0x26FC];
    /* 0x27FC */ s32 look_at_list;
    /* 0x2800 */ u8 pad2800[0x2877 - 0x2800];
    /* 0x2877 */ u8 unk_2877;
} Hero_004F50C8;
extern s32 underwater_loop_sound_on[];
extern void pad_history_clear(s32);
extern void mat3_from_euler_vu0(void *, void *);
extern void hero_stop_motion(void);
extern void clear_moby_transform_history(void *);
extern void hero_fire_stop(void);
extern void hero_joint_springs_reset(void);
extern void hero_change_state(s32, s32);
extern void hero_anim_cut(s32, s32);
extern void *hero_item_moby_in_slot(s32);
extern s32 moby_is_wrench(void *);
extern void moby_anim_cut(void *, s32, s32);
extern void hero_ground_probe(void);
extern f32 vec_distance(void *, void *);
extern void camera_reset_follow(s32, s32);
extern void fps_cam_init(void *, void *, void *, f32, f32);
extern void hero_eye_update(void);
extern void environment_apply_nearest_point(void *);
/* Teleports the hero to the position and angles, stops him and his actions, enters the state
   unless it is -1, probes the ground and re-aims the first-person camera. With reset_camera the
   follow camera is reset too. */
void hero_teleport(vu0_q *position, vu0_q *angles, s32 state, s32 reset_camera) {
    Hero_004F50C8 *ratchet;
    Hero_004F50C8 *hero_after;
    void *p;
    vu0_q eye;
    f32 yaw;
    pad_history_clear(0);
    ratchet = (Hero_004F50C8 *)&hero;
    ratchet->pos_history_count = 0;
    ratchet->pos = *position;
    *(vu0_q *)&((struct Moby *)ratchet->moby)->position = *position;
    *(vu0_q *)&ratchet->rot = *angles;
    matrix_from_angles(ratchet, &ratchet->rot);
    mat3_from_euler_vu0(ratchet->moby + 0xC0, &ratchet->rot);
    ratchet->look_cam_yaw = ratchet->rot.z;
    ratchet->look_cam_facing = *(vu0_q *)ratchet;
    ratchet->unk_15A0 = 0;
    hero_stop_motion();
    clear_moby_transform_history(ratchet->unk_1B90);
    clear_moby_transform_history(ratchet->unk_1CE0);
    ratchet->flags &= ~1;
    ratchet->active = 1;
    ratchet->flags &= ~2;
    ratchet->platform = 0;
    ratchet->look_at_list = 0;
    ratchet->unk_2877 = 0;
    hero_fire_stop();
    hero_joint_springs_reset();
    if (state != -1) hero_change_state(state, 2);
    hero_anim_cut(ratchet->moby[0x43], ratchet->moby[0x41]);
    p = hero_item_moby_in_slot(0);
    if (moby_is_wrench(p)) moby_anim_cut(p, 1, 0);
    if (ratchet->state_type == 17) underwater_loop_sound_on[0] = 1;
    else underwater_loop_sound_on[0] = 0;
    hero_ground_probe();
    if (vec_distance(hero_position, (u8 *)hero_position + 0x270) < 1.0f)
        hero_position[0] = hero_position[0x27];
    if (reset_camera) camera_reset_follow(0, 1);
    hero_after = (Hero_004F50C8 *)((u8 *)hero_position - 0x80);
    vec_set_length(&eye, (u8 *)hero_position - 0x60, hero_after->look_eye_height);
    yaw = hero_after->rot.z;
    vec_add_ba(&eye, &eye, hero_position);
    fps_cam_init((u8 *)hero_position + 0x14C0, &eye, hero_after->own_moby, yaw, 0.0f);
    hero_eye_update();
    environment_apply_nearest_point(hero_after->moby);
}
/* localdecomp:end func_L01_004F50C8 */

/* localdecomp:start func_L01_004F52E0 */
#include "vu0.h"
extern struct CollResult coll_result[];
extern f32 hero_frame_angle_from_up(void *);
extern void hero_scale_velocity(f32);
/* Stops a lunge at a drop: looks frames_ahead frames along the velocity for walkable ground just
   below. If there is none it zeroes his motion and returns 1, otherwise 0. */
s32 hero_edge_stop(f32 frames_ahead, f32 min_distance, f32 drop_depth)
{
    Vec4_3A8 probe[2];
    struct Hero *ratchet;
    struct HeroEdgeStopHeroBase2 *hero_base;
    struct Hero *ground;
    struct CollResult *hit;
    s32 should_stop;
    if (hero_frame_length_xy(hero_intended_velocity) == 0.0f) return 0;
    hero_base = (struct HeroEdgeStopHeroBase2 *)(hero_intended_velocity - 0xF0);
    if (hero_base->stick_mag > 0.5f && hero_base->state_type != 6 &&
        hero_base->unk_214 == 0 && hero_base->walk_slow_flag == 0) return 0;
    ground = (struct Hero *)&hero;
    if (ground->air_frames != 0 && ground->state != 0x80) return 0;
    vec_scale(&probe[0], (Vec4_3A8 *)(&*(u8 *)&ground->intended_vel), frames_ahead);
    if (min_distance > 0.0f && hero_frame_length_xy(probe) < min_distance) {
        hero_frame_set_length_xy(probe, probe, 0.0f);
        hero_offset_forward(probe, probe, min_distance);
    }
    hero_set_up_component(probe, probe, 0.0f);
    vec_add_ab(probe, probe, hero_position);
    *(vu0_q *)&probe[1] = *(vu0_q *)&probe[0];
    if (*((u8 *)hero_position + 0x2564) == 5) hero_offset_up(probe, probe, 1.0f);
    else hero_offset_up(probe, probe, 0.3f);
    ratchet = (struct Hero *)&hero;
    drop_depth = -drop_depth;
    if (ratchet->body_kind == 2) drop_depth = -0.7f;
    hero_offset_up(&probe[1], &probe[1], drop_depth);
    should_stop = 1;
    if (coll_line(probe, &probe[1], 4, ratchet->body_moby, 0) &&
        (hit = coll_result)->surface > 0) {
        if (hero_frame_angle_from_up(&hit->normal) <= DEG_TO_RAD(50.0f) ||
            ratchet->state == 0x80) should_stop = 0;
    }
    if (!should_stop) return 0;
    hero_scale_velocity(0.0f);
    return 1;
}
/* localdecomp:end func_L01_004F52E0 */

/* localdecomp:start func_L01_004F5540 */
#include "vu0.h"
/* Spawns 10 orange smoke puffs rising at random spots round the hero, at the liquid surface
   height except on level 6. Probably the smoke from sinking into lava. */
void hero_sink_smoke(void) {
    extern f32 rand_range(f32, f32);
    extern f32 rand_angle(void);
    extern void dir_from_angles(void *, f32, f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern void particle_spawn_smoke_puff(void *, void *, s32, s32, s32, s32, s32, s32);
    struct { vu0_q position, velocity; } v;
    s32 i, size, life;
    f32 speed, angle, elevation, radius;
    vu0_q *base = hero_position;
    struct HeroSinkSmokeRatchet *ratchet = (struct HeroSinkSmokeRatchet *)((u8 *)base - 0x80);
    for (i = 0; i < 10; i++) {
        size = (s32)(rand_range(4200.0f, 7350.0f) / 1000.0f);
        life = (s32)(rand_range(21000.0f, 31500.001953125f) / 1000.0f);
        speed = rand_range(0.00300000026f, 0.014f);
        v.position = *base;
        if (level_current != 6) ((vu0_v4 *) &v.position)->z = ratchet->unk_354;
        do {
            angle = rand_angle();
            elevation = rand_range(0.34906584f, 1.39626336f);
            radius = rand_range(0.05f, ratchet->unk_284 + 0.2f);
        } while (0);
        dir_from_angles(&v.velocity, speed, angle, elevation);
        ((vu0_v4 *) &v.position)->x += fast_cos(angle) * radius;
        ((vu0_v4 *) &v.position)->y += fast_sin(angle) * radius;
        particle_spawn_smoke_puff(&v.position, &v.velocity, 0x7000C0F0, 0x70F0, 0x21, size, life, 1);
    }
}
/* localdecomp:end func_L01_004F5540 */

/* localdecomp:start func_L01_004F5730 */
#include "vu0.h"
extern CameraPose camera_transform;
extern vu0_v4 coll_hit_point_l01;
extern s32 coll_line_004F5730(void *,void *,s32,void *,s32);
extern void hero_point_local(void *,s32,f32,f32,f32);
/* Casts 10 units along the camera's view; on a hit, stores the yaw and pitch from a point in
   front of the hero to the hit point as his aim and returns 1, else returns 0. */
s32 hero_aim_from_camera(void) {
    vu0_v4 ray_end,launch_point,delta;
    struct Hero *ratchet;
    dir_from_angles(&ray_end,10.0f,camera_transform.yaw,-camera_transform.pitch);
    vec_add_ab(&ray_end,&ray_end,&camera_transform.position);
    ratchet=(struct Hero *)&hero;
    if (coll_line_004F5730(&camera_transform,&ray_end,4,ratchet->body_moby,0)) {
    hero_point_local(&launch_point,1,0.5f,0.0f,0.5f);
    vec_sub_ba(&delta,&coll_hit_point_l01,&launch_point);
    ratchet->aim_yaw=fast_atan2(delta.x,delta.y);
    ratchet->aim_pitch=fast_atan2(vec_length_xy(&delta),delta.z);
    return 1;
    } else return 0;
}
/* localdecomp:end func_L01_004F5730 */

/* localdecomp:start func_L01_004F5810 */
extern s32 hero_attack_buffer_ticks __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DBCFC, 4");
extern s32 hero_camera_allowed(void);
extern void matrix_multiply(void *, void *, void *);
extern void initialize_moby_transform_history(void *, void *);
extern void moby_trail_add(void *, s32, s32, f32);
extern void moby_anim_blend(void *, s32, s32, s32);
/* Releases the thrown wrench from the hand, giving it its direction (the camera's aim in first
   person, otherwise the hero's facing) and orientation; also starts its trail when the hero is
   moving slowly. */
void wrench_throw(void)
{
    vu0_v4 rotation, matrix[3], camera[3];
    s32 first_person;
    struct Moby *moby;
    struct WrenchThrowVars *pvars;
    u8 *direction;
    if(hero.item_slots[0].thrown) return;
    hero_attack_buffer_ticks=0;
    first_person=0;
    if(hero.look_cam_mode==2) first_person=1;
    if(hero.state==1 || hero.state==29) {
        first_person=0;
        if(hero.state_timer>=18) first_person=1;
    }

    if(first_person && !hero_aim_from_camera()) {
        hero.aim_yaw=camera_transform.yaw;
        hero.aim_pitch=angle_add(-camera_transform.pitch,0.122173049f);
    }
    moby=hero.item_slots[0].moby;
    if(moby_is_wrench(moby)) {
        hero.item_slots[0].thrown=1;
        if(first_person && hero.item_slots[0].item!=127)
            hero_play_sound(17,0);
        pvars=moby->pvar;
        moby->state=10;
        if(hero_camera_allowed()!=2) {
            if(hero.wall_height<1.2f && hero.wall_normal_pitch>0.663225114f && hero.unk_2A4[0]==0)
                pvars->unk_76=1;
        }
        direction=&pvars->unk_00[64];
        qzero(direction);
        if(!first_person)
            hero_offset_forward(direction,direction,1.0f);
        else
            dir_from_angles(direction,1.0f,hero.aim_yaw,hero.aim_pitch);
        qzero(&rotation);
        mat3_from_euler_vu0(matrix,&rotation);
        if(first_person) {
            rotation.x=camera_transform.pad10;
            rotation.y=camera_transform.pitch;
            rotation.z=camera_transform.yaw;
            mat3_from_euler_vu0(camera,&rotation);
            matrix_multiply(matrix,camera,matrix);
        } else {
            matrix_multiply(matrix,((WrenchThrowHero *)&hero)->moby+0xC0,matrix);
        }
        matrix_to_angles(matrix,(u8 *)moby+0xF0);
        pvars->unk_64=0;
        pvars->unk_60=0.460000038f;
        if(hero.carried_distance<0.400000036f) {
            u8 *sound=((WrenchThrowHero *)&hero)->sound;
            initialize_moby_transform_history(moby,sound);
            moby_trail_add(sound,48,3,0.0f);
            moby_trail_add(sound,23,5,0.0f);
        }
        moby_anim_blend(moby,6,0,4);
    }
}
/* localdecomp:end func_L01_004F5810 */

/* localdecomp:start func_L01_004F5AE8 */
#include "vu0.h"
extern s32 hero_attack_buffer_ticks;
__asm__(".extern D_L01_001DBCFC, 4");
/* The Plasma Whip's throw: takes a round and, on the frame the trigger timer is 127, sends out a
   wrench-class moby along the aim for the whip's end to follow. */
void whip_throw(void) {
    extern void ammo_use(s32, s32);
    extern s32 hero_aim_from_camera(void);
    extern f32 angle_add(f32, f32);
    extern u8 *moby_spawn(s32, s32);
    extern void moby_follow_parent(u8 *, u8 *);
    extern void moby_sounds_stop(u8 *, s32);
    extern void hero_offset_forward(void *, void *, f32);
    extern void dir_from_angles(void *, f32, f32, f32);
    extern void mat3_from_euler_vu0(void *, void *);
    extern void matrix_multiply(void *, void *, void *);
    extern void matrix_to_angles(void *, void *);
    extern void initialize_moby_transform_history(void *, void *);
    extern void moby_trail_add(void *, s32, s32, f32);
    vu0_v4 rotation;
    vu0_v4 matrix[3], view_matrix[3];
    s32 aiming;
    struct WhipThrowVars *pvars;
    struct Moby *moby;
    struct WhipThrowVars *thrown_pvars;
    if (hero.item_slots[0].thrown) return;
    ammo_use(-1, 1);
    hero_attack_buffer_ticks = 0;
    if (hero.look_cam_mode == 2) aiming = 1; else aiming = 0;
    if (hero.state == 1 || hero.state == 29) {
        if (hero.state_timer >= 18) aiming = 1; else aiming = 0;
    }
    if (aiming && !hero_aim_from_camera()) {
        hero.aim_yaw = camera_transform.yaw;
        hero.aim_pitch = angle_add(-camera_transform.pitch, 0.12217304855585098f);
    }
    moby = hero.item_slots[0].moby;
    if (hero.item_slots[0].item == 127) {
        pvars = moby->pvar;
        pvars->child = moby_spawn(71, 0x80);
        moby_follow_parent((u8 *)pvars->child, (u8 *)moby);
        moby = pvars->child;
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop((u8 *)moby, 1);
        hero.item_slots[0].thrown = 1;
        moby->state = 10;
        thrown_pvars = moby->pvar;
        if (hero.wall_height < 1.2f && hero.wall_normal_pitch > 0.6632251143455505f && !hero.unk_2A4[0])
            thrown_pvars->unk_76 = 1;
        {
            u8 *dir = &thrown_pvars->dir;
            qzero(&thrown_pvars->dir);
            if (!aiming) hero_offset_forward(dir, dir, 1.0f);
            else dir_from_angles(dir, 1.0f, hero.aim_yaw, hero.aim_pitch);
        }
        qzero(&rotation);
        mat3_from_euler_vu0(matrix, &rotation);
        if (aiming) {
            rotation.x = camera_transform.pad10;
            rotation.y = camera_transform.pitch;
            rotation.z = camera_transform.yaw;
            mat3_from_euler_vu0(view_matrix, &rotation);
            matrix_multiply(matrix, view_matrix, matrix);
        } else matrix_multiply(matrix, hero.body_moby->matrix, matrix);
        matrix_to_angles(matrix, &moby->rotation);
        thrown_pvars->unk_64 = 0;
        thrown_pvars->unk_60 = 0.46000003814697266f;
        if (hero.carried_distance < 0.40000003576278687f) {
            u8 *sound = ((struct Hero *)&hero)->unk_1CE0;
            initialize_moby_transform_history(moby, sound);
            moby_trail_add(sound, 48, 3, 0.0f);
            moby_trail_add(sound, 23, 5, 0.0f);
        }
    }
}
/* localdecomp:end func_L01_004F5AE8 */

/* localdecomp:start func_L01_004F5DC8 */
typedef int s64_4F1FC0 __attribute__((mode(DI)));

typedef struct {
    u8 pad0[128];
    vu0_q pos;
    vu0_q rot;
    u8 padA0[2908];
    u8 *guise_moby;
    u8 padC00[6592];
    u8 *body_moby;
} S_001A4BE0;

extern u8 moby_class_slots_l01[];
extern s32 moby_class_table[];
extern u8 *moby_spawn(s32, s32);
extern void moby_update_bounds(u8 *);
extern void hero_set_character(s32, s32, u8 *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ u8 pad_3C[0xB4];
    /* 0xF0 */ vu0_q rot;
} HeroWallSlideUnkBFC;

typedef struct {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ s32 unk_38;
} HeroWallSlideUnk25C0;


/* Spawns the Tyhrra-Guise moby at the hero (class 0x1A4E instead of 0x173B when that class is
   loaded) and switches his character to the disguise. */
void hero_guise_spawn(void) {
    s32 moby_class = 5947;
    struct Moby *guise;

    if (moby_class_slots_l01[6734] != 255 && moby_class_table[moby_class_slots_l01[6734]] != 0) {
        moby_class = 6734;
    }
    guise = (struct Moby *)moby_spawn(moby_class, 128);
    ((S_001A4BE0 *)&hero)[0].guise_moby = (u8 *)guise;
    if (guise != 0) {
        *(vu0_q *)&guise->position = ((S_001A4BE0 *)&hero)[0].pos;
        ((HeroWallSlideUnkBFC *)((S_001A4BE0 *)&hero)[0].guise_moby)->rot = ((S_001A4BE0 *)&hero)[0].rot;
        ((struct HeroGuiseSpawnUnkBFC *)((S_001A4BE0 *)&hero)[0].guise_moby)->unk_32 = 64;
        ((S_001A4BE0 *)&hero)[0].guise_moby[49] = 1;
        ((struct HeroGuiseSpawnUnkBFC *)((S_001A4BE0 *)&hero)[0].guise_moby)->unk_78 = 0;
        *(s64_4F1FC0 *)&((HeroWallSlideUnkBFC *)((S_001A4BE0 *)&hero)[0].guise_moby)->unk_38 = *(s64_4F1FC0 *)&((HeroWallSlideUnk25C0 *)((S_001A4BE0 *)&hero)[0].body_moby)->unk_38;
        moby_update_bounds(((S_001A4BE0 *)&hero)[0].guise_moby);
        hero_set_character(3, 81, ((S_001A4BE0 *)&hero)[0].guise_moby);
    }
}
/* localdecomp:end func_L01_004F5DC8 */
