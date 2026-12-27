#include "common.h"
#include "names/levels/data_08.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "structs/aquatos_records.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"

typedef struct LaunchState {
    /* 0x00 */ f32 velocity[4];
    /* 0x10 */ u8 pad10[8];
    /* 0x18 */ f32 horizontal_speed;
    /* 0x1C */ f32 vertical_speed;
    /* 0x20 */ u8 pad20[4];
    /* 0x24 */ s32 flags;
    /* 0x28 */ u8 pad28[4];
    /* 0x2C */ s16 lifetime;
    /* 0x2E */ u8 pad2E[0x0E];
    /* 0x3C */ u8 active;
    /* 0x3D */ u8 pad3D;
    /* 0x3E */ s16 phase;
    /* 0x40 */ f32 target_yaw;
    /* 0x44 */ s32 turn_rate;
} LaunchState;

/* localdecomp:start func_L08_0042CC70 */
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 angle_add(f32, f32);
extern s32 moby_damage_record(struct Moby *);
extern void moby_anim_blend_flags(struct Moby *, s32, s32, s32, s32);
extern void moby_anim_blend(struct Moby *, s32, s32, s32);

/* Starts a moby flying through the air: sets its velocity from the launch angle and the stored
   horizontal and vertical speeds, resets the launch phase and starts the animation. A moby with
   no health left also loses its collision. */
void launch_start(struct Moby *moby, LaunchState *launch, s32 animation, s32 ticks, s32 keyframe, f32 angle)
{
    s32 damage_record;
    s32 active;
    launch->velocity[0] = fast_cos(angle) * launch->horizontal_speed;
    launch->velocity[1] = fast_sin(angle) * launch->horizontal_speed;
    launch->velocity[2] = launch->vertical_speed;
    launch->velocity[3] = 1.0f;
    {
        f32 heading = angle_add(angle, 3.1415927f);
        s16 lifetime = 250;
        active = 1;
        launch->turn_rate = 0;
        launch->phase = 0;
        launch->target_yaw = heading;
        launch->lifetime = lifetime;
        launch->active = active;
    }
    damage_record = moby_damage_record(moby);
    if (damage_record && *(f32 *)damage_record == 0.0f) {
        launch->flags |= 0x20;
        moby->collision = 0;
    }
    if (launch->flags & 2)
        moby_anim_blend_flags(moby, animation, keyframe, ticks, active);
    else
        moby_anim_blend(moby, animation, keyframe, ticks);
}
/* localdecomp:end func_L08_0042CC70 */

/* localdecomp:start func_L08_0042CDA8 */
extern struct CollResult coll_result;
extern u8 *ball_touched_mobys[];
extern void moby_volume_flames(void *, void *, s32);
extern void moby_volume_spray_textured(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);
extern void moby_volume_spray(void *, void *, s32, s32, s32, s32);
extern void moby_burn_particles_tinted(void *, void *, s32);
extern f32 vec_length_xy(void *);
extern f32 vec_length(void *);
extern f32 approach_float(f32 *, f32, f32);
extern void set_vector_length_xy(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern s32 collision_hit_material(void);
extern void fx_ring_spawn_level(void *, s32, f32, f32);
extern f32 ground_height_under(void *);
extern f32 moby_anim_frame_number(void *);
extern s32 quadratic_solve(f32 *, f32 *, f32, f32, f32);
extern void moby_yaw_turn_towards(void *, void *, f32, f32, f32, f32);
extern s32 ball_damage(void *, s32, void *, void *, f32);
extern s32 moby_is_class_500_to_540(void *);
extern void damage_queue_add(void *, void *, s32, void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 coll_sphere_push(void *, s32, void *, f32);

/* Steps a launched moby by one frame: gravity, drag, water splash, animation timing, turning,
   damage to what it hits and bouncing off the world. Returns flags: 1 landed, 2 touched the
   world, 0x40 animation flag set, 0x100 out of bounds. */
s32 launch_step(struct Moby *moby, struct LaunchStepRecord *launch) {
    s32 flags = 0;
    vu0_v4 old_center, v20, v30, v40, normal, correction;
    f32 ground_speed, speed, fall_time, t78;
    f32 ground_z;
    f32 ahead_z;
    f32 frames_left, radius_scale;
    f32 impact;
    f32 tmp;
    f32 sub;
    s32 hit_count;
    vu0_v4 *line_hit, *pushed_center;

    launch->drift.z -= launch->max_step;
    if (launch->unk_2E == 1 && launch->mask != 0) moby_volume_flames(moby, launch, launch->mask);
    if (launch->unk_2E == 2 && launch->mask != 0) moby_volume_spray_textured(moby, launch, launch->mask, 0x4F804020, 10, 16, 94, 0, 0, 1.2f);
    if (launch->unk_2E == 3 && launch->mask != 0) moby_volume_spray(moby, launch, launch->mask, 0x4F804020, 2, 3);
    if (launch->unk_2E == 4 && launch->mask != 0) moby_burn_particles_tinted(moby, launch, launch->mask);
    ground_speed = vec_length_xy(launch);
    {
        f32 ka = launch->state == 2 ? 0.0f : launch->unk_4C;
        f32 kb = launch->unk_14;
        approach_float(&ground_speed, ka, kb);
    }
    set_vector_length_xy(launch, launch, ground_speed);
    if (launch->drift_z < launch->drift.z) launch->drift.z = launch->drift_z;
    v20 = moby->position;
    v20.z += launch->unk_28;
    ground_z = raycast_down_height_front(&v20, 0, 0, 0.5f);
    if (collision_hit_material() == 0) {
        if (launch->unk_5C == 0.0f && ground_z <= v20.z && v20.z + launch->drift.z < ground_z) {
            launch->unk_5C = 1.0f;
            v20.z = ground_z;
            fx_ring_spawn_level(&v20, 3, 3.0f, 1.025f);
        }
        ground_z = ground_height_under(&moby->position);
    } else {
        if (!(launch->unk_24 & 0x10) && launch->state != 2) goto after;
        vec_add_ab(&v30, &moby->position, launch);
        ahead_z = ground_height_under(&v30);
        if (ahead_z < ground_z - 0.25f) set_vector_length_xy(launch, launch, 0.0f);
    }
after:
    if (launch->unk_5C != 0.0f) {
        if (launch->unk_5C < 4.0f) vec_scale(launch, launch, 0.7f);
        if (launch->unk_5C < 7.0f) {
            launch->unk_5C += 1.0f;
            launch->max_step *= 0.75f;
        }
    }
    if (moby->position.x < 2.0f || 1021.0f < moby->position.x || moby->position.y < 2.0f ||
        1021.0f < moby->position.y || moby->position.z < 2.0f || 1021.0f < moby->position.z) {
        flags = 0x100;
    }
    if (launch->unk_54 != -1.0f && launch->unk_50 != -1.0f) {
        switch (launch->state) {
        case 0:
            frames_left = fabs_asm(launch->drift.z / launch->max_step);
            if (2.0f < frames_left) {
                f32 q = (launch->unk_50 - moby_anim_frame_number(moby)) / frames_left;
                if (0.0f < q) approach_float(&moby->anim_speed, q, 0.120000005f);
            }
            break;
        case 1:
            if (launch->unk_54 <= moby_anim_frame_number(moby)) {
                *(s32 *)&moby->anim_speed = 0;
            } else {
                f32 a = launch->max_step * -0.5f;
                f32 q;
                frames_left = 60.0f;
                if (quadratic_solve(&fall_time, &t78, a, launch->drift.z - a, moby->position.z - ground_z) > 0) {
                    if (0.0f < fall_time && fall_time < frames_left) frames_left = fall_time;
                }
                if (frames_left < 0.0001f) frames_left = 0.0001f;
                q = (launch->unk_54 - moby_anim_frame_number(moby)) / frames_left;
                if (q > 2.0f) q = 2.0f;
                else if (q < 0.0f) q = 0.0f;
                approach_float(&moby->anim_speed, q, 0.120000005f);
            }
            break;
        case 2:
            moby->anim_speed = 1.0f;
            break;
        }
    }
    if (moby->anim_flags & 2) flags |= 0x40;
    if (!(launch->unk_24 & 4)) {
        moby_yaw_turn_towards(moby, launch->rate, launch->target, 0.02f, 0.3f, launch->limit);
    }
    old_center = moby->position;
    old_center.z += launch->unk_28;
    vec_add_ab(&moby->position, &moby->position, launch);
    v30 = moby->position;
    v30.z += launch->unk_28;
    vec_add_ab(&v40, &v30, launch);
    hit_count = ball_damage(&v40, 0x10, moby, 0, (f32)launch->unk_20 * 0.0010742188f);
    if (hit_count > 0) {
        u8 **hit_list = ball_touched_mobys;
        s32 i = hit_count;
        do {
            if (moby_is_class_500_to_540(*hit_list) != 0) damage_queue_add(*hit_list, moby, 0x10000, &moby->position, launch, 1.0f);
            i--;
            hit_list++;
        } while (i != 0);
    }
    radius_scale = 0.0009765625f;
    if (vec_length(launch) > (f32)launch->unk_20 * radius_scale) {
        coll_line(&old_center, &v30, 0x24, moby, 0);
        line_hit = &coll_result.pos;
        v30 = *line_hit;
    }
    if (coll_sphere_push(&v30, 0x24, moby, (f32)launch->unk_20 * radius_scale) != 0) {
        pushed_center = &coll_result.corrected;
        moby->position = *pushed_center;
        flags |= 2;
        sub = launch->unk_28;
        tmp = moby->position.z - sub;
        moby->position.z = tmp;
        vec_set_length(&normal, pushed_center + 1, 1.0f);
        if (0.707f <= normal.z) {
            impact = vec3_dot(launch, &normal);
            if (impact < 0.0f) {
                if (coll_result.moby == 0 || coll_result.surface > 0) {
                    flags |= 1;
                    launch->state = 2;
                }
                vec_set_length(&correction, &normal, impact);
                vec_sub_ab(launch, launch, &correction);
                if (launch->state == 2) {
                    speed = vec_length(launch);
                    approach_float(&speed, 0.0f, launch->max_step);
                    vec_set_length(launch, launch, speed);
                }
            }
        } else {
            tmp = vec3_dot(launch, &normal);
            if (tmp < 0.0f) {
                vec_set_length(&correction, &normal, tmp * -(launch->unk_30 + 1.0f));
                vec_add_ab(launch, launch, &correction);
            }
        }
    }
    if (launch->state == 0 && launch->drift.z < 0.0f) launch->state = 1;
    return flags;
}
/* localdecomp:end func_L08_0042CDA8 */
