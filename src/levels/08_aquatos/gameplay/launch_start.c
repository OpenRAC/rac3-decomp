#include "common.h"
#include "names/levels/data_08.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "vu0.h"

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
extern s32 moby_damage_record(u8 *);
extern void moby_anim_blend_flags(u8 *, s32, s32, s32, s32);
extern void moby_anim_blend(u8 *, s32, s32, s32);

/* Starts a moby flying through the air: sets its velocity from the launch angle and the stored
   horizontal and vertical speeds, resets the launch phase and starts the animation. A moby with
   no health left also loses its collision. */
void launch_start(u8 *moby, LaunchState *launch, s32 animation, s32 ticks, s32 keyframe, f32 angle)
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
        *(s32 *)(moby + 0x98) = 0;
    }
    if (launch->flags & 2)
        moby_anim_blend_flags(moby, animation, keyframe, ticks, active);
    else
        moby_anim_blend(moby, animation, keyframe, ticks);
}
/* localdecomp:end func_L08_0042CC70 */

/* localdecomp:start func_L08_0042CDA8 */
typedef struct { u8 p0[0x18]; s32 w18; s32 w1C; vu0_v4 v20; vu0_v4 v30; vu0_v4 v40; } CollResultAquatos;
extern CollResultAquatos coll_result;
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
s32 launch_step(u8 *moby, u8 *launch) {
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

    *(f32 *)(launch + 8) -= *(f32 *)(launch + 0x10);
    if (launch[0x2E] == 1 && launch[0x2F] != 0) moby_volume_flames(moby, launch, launch[0x2F]);
    if (launch[0x2E] == 2 && launch[0x2F] != 0) moby_volume_spray_textured(moby, launch, launch[0x2F], 0x4F804020, 10, 16, 94, 0, 0, 1.2f);
    if (launch[0x2E] == 3 && launch[0x2F] != 0) moby_volume_spray(moby, launch, launch[0x2F], 0x4F804020, 2, 3);
    if (launch[0x2E] == 4 && launch[0x2F] != 0) moby_burn_particles_tinted(moby, launch, launch[0x2F]);
    ground_speed = vec_length_xy(launch);
    {
        f32 ka = *(s16 *)(launch + 0x3E) == 2 ? 0.0f : *(f32 *)(launch + 0x4C);
        f32 kb = *(f32 *)(launch + 0x14);
        approach_float(&ground_speed, ka, kb);
    }
    set_vector_length_xy(launch, launch, ground_speed);
    if (*(f32 *)(launch + 0x1C) < *(f32 *)(launch + 8)) *(f32 *)(launch + 8) = *(f32 *)(launch + 0x1C);
    v20 = *(vu0_v4 *)(moby + 0x10);
    v20.z += *(f32 *)(launch + 0x28);
    ground_z = raycast_down_height_front(&v20, 0, 0, 0.5f);
    if (collision_hit_material() == 0) {
        if (*(f32 *)(launch + 0x5C) == 0.0f && ground_z <= v20.z && v20.z + *(f32 *)(launch + 8) < ground_z) {
            *(f32 *)(launch + 0x5C) = 1.0f;
            v20.z = ground_z;
            fx_ring_spawn_level(&v20, 3, 3.0f, 1.025f);
        }
        ground_z = ground_height_under(moby + 0x10);
    } else {
        if (!(*(u32 *)(launch + 0x24) & 0x10) && *(s16 *)(launch + 0x3E) != 2) goto after;
        vec_add_ab(&v30, moby + 0x10, launch);
        ahead_z = ground_height_under(&v30);
        if (ahead_z < ground_z - 0.25f) set_vector_length_xy(launch, launch, 0.0f);
    }
after:
    if (*(f32 *)(launch + 0x5C) != 0.0f) {
        if (*(f32 *)(launch + 0x5C) < 4.0f) vec_scale(launch, launch, 0.7f);
        if (*(f32 *)(launch + 0x5C) < 7.0f) {
            *(f32 *)(launch + 0x5C) += 1.0f;
            *(f32 *)(launch + 0x10) *= 0.75f;
        }
    }
    if (*(f32 *)(moby + 0x10) < 2.0f || 1021.0f < *(f32 *)(moby + 0x10) || *(f32 *)(moby + 0x14) < 2.0f ||
        1021.0f < *(f32 *)(moby + 0x14) || *(f32 *)(moby + 0x18) < 2.0f || 1021.0f < *(f32 *)(moby + 0x18)) {
        flags = 0x100;
    }
    if (*(f32 *)(launch + 0x54) != -1.0f && *(f32 *)(launch + 0x50) != -1.0f) {
        switch (*(s16 *)(launch + 0x3E)) {
        case 0:
            frames_left = fabs_asm(*(f32 *)(launch + 8) / *(f32 *)(launch + 0x10));
            if (2.0f < frames_left) {
                f32 q = (*(f32 *)(launch + 0x50) - moby_anim_frame_number(moby)) / frames_left;
                if (0.0f < q) approach_float((f32 *)(moby + 0x48), q, 0.120000005f);
            }
            break;
        case 1:
            if (*(f32 *)(launch + 0x54) <= moby_anim_frame_number(moby)) {
                *(s32 *)(moby + 0x48) = 0;
            } else {
                f32 a = *(f32 *)(launch + 0x10) * -0.5f;
                f32 q;
                frames_left = 60.0f;
                if (quadratic_solve(&fall_time, &t78, a, *(f32 *)(launch + 8) - a, *(f32 *)(moby + 0x18) - ground_z) > 0) {
                    if (0.0f < fall_time && fall_time < frames_left) frames_left = fall_time;
                }
                if (frames_left < 0.0001f) frames_left = 0.0001f;
                q = (*(f32 *)(launch + 0x54) - moby_anim_frame_number(moby)) / frames_left;
                if (q > 2.0f) q = 2.0f;
                else if (q < 0.0f) q = 0.0f;
                approach_float((f32 *)(moby + 0x48), q, 0.120000005f);
            }
            break;
        case 2:
            *(f32 *)(moby + 0x48) = 1.0f;
            break;
        }
    }
    if (moby[0x60] & 2) flags |= 0x40;
    if (!(*(u32 *)(launch + 0x24) & 4)) {
        moby_yaw_turn_towards(moby, launch + 0x44, *(f32 *)(launch + 0x40), 0.02f, 0.3f, *(f32 *)(launch + 0x48));
    }
    old_center = *(vu0_v4 *)(moby + 0x10);
    old_center.z += *(f32 *)(launch + 0x28);
    vec_add_ab(moby + 0x10, moby + 0x10, launch);
    v30 = *(vu0_v4 *)(moby + 0x10);
    v30.z += *(f32 *)(launch + 0x28);
    vec_add_ab(&v40, &v30, launch);
    hit_count = ball_damage(&v40, 0x10, moby, 0, (f32)*(s32 *)(launch + 0x20) * 0.0010742188f);
    if (hit_count > 0) {
        u8 **hit_list = ball_touched_mobys;
        s32 i = hit_count;
        do {
            if (moby_is_class_500_to_540(*hit_list) != 0) damage_queue_add(*hit_list, moby, 0x10000, moby + 0x10, launch, 1.0f);
            i--;
            hit_list++;
        } while (i != 0);
    }
    radius_scale = 0.0009765625f;
    if (vec_length(launch) > (f32)*(s32 *)(launch + 0x20) * radius_scale) {
        coll_line(&old_center, &v30, 0x24, moby, 0);
        line_hit = &coll_result.v20;
        v30 = *line_hit;
    }
    if (coll_sphere_push(&v30, 0x24, moby, (f32)*(s32 *)(launch + 0x20) * radius_scale) != 0) {
        pushed_center = &coll_result.v30;
        *(vu0_v4 *)(moby + 0x10) = *pushed_center;
        flags |= 2;
        sub = *(f32 *)(launch + 0x28);
        tmp = *(f32 *)(moby + 0x18) - sub;
        *(f32 *)(moby + 0x18) = tmp;
        vec_set_length(&normal, pushed_center + 1, 1.0f);
        if (0.707f <= normal.z) {
            impact = vec3_dot(launch, &normal);
            if (impact < 0.0f) {
                if (coll_result.w18 == 0 || coll_result.w1C > 0) {
                    flags |= 1;
                    *(s16 *)(launch + 0x3E) = 2;
                }
                vec_set_length(&correction, &normal, impact);
                vec_sub_ab(launch, launch, &correction);
                if (*(s16 *)(launch + 0x3E) == 2) {
                    speed = vec_length(launch);
                    approach_float(&speed, 0.0f, *(f32 *)(launch + 0x10));
                    vec_set_length(launch, launch, speed);
                }
            }
        } else {
            tmp = vec3_dot(launch, &normal);
            if (tmp < 0.0f) {
                vec_set_length(&correction, &normal, tmp * -(*(f32 *)(launch + 0x30) + 1.0f));
                vec_add_ab(launch, launch, &correction);
            }
        }
    }
    if (*(s16 *)(launch + 0x3E) == 0 && *(f32 *)(launch + 8) < 0.0f) *(s16 *)(launch + 0x3E) = 1;
    return flags;
}
/* localdecomp:end func_L08_0042CDA8 */
