#include "common.h"
#include "names/levels/data_22.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_22.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L22_00343800 */
extern vu0_v4 guise_talk_camera_points;
extern u8 zero_vector[8];
extern u8 *D_L22_0021FFAC[];
extern f32 fast_atan2(f32, f32);
extern f32 rand_range(f32, f32);
extern void gravity_direction(void *, void *, s32);
extern void vec_scale(void *, void *, f32);
extern f32 rand_range_signed(f32, f32);
extern u8 *particle_spawn_smoke(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern f32 angle_add(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern u8 *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 rand_below(s32);

/* Spawns an explosion burst of 20 smoke puffs and ember sparks at pos, thrown away from a fixed
   target; with big set to 1 it also adds two glare sprites. */
void projectile_l22_impact_burst(vu0_v4 *pos, s32 unused, s32 big) {
    vu0_v4 away;
    vu0_v4 vel;
    vu0_v4 jitter_dir;
    vu0_v4 spawn_pos;
    f32 heading;
    f32 speed;
    f32 size;
    f32 tilt;
    f32 yaw;
    s32 color_seed;
    s32 i;
    u8 *particle;
    u8 *particle_data;

    vec_sub_ab(&away, &guise_talk_camera_points, pos);
    heading = fast_atan2(away.x, away.y);
    for (i = 0; i < 20; i++) {
        speed = rand_range(0.2f, 3.0f);
        gravity_direction(pos, &jitter_dir, 1);
        vec_scale(&vel, &jitter_dir, -(speed * 0.020000001f));
        color_seed = rand_range_signed(1.0f, 2.0f);
        size = rand_range(0.3f, 0.75f) * 210000.0f;
        spawn_pos.x = pos->x + rand_range_signed(0.0f, 0.2f);
        spawn_pos.y = pos->y + rand_range_signed(0.0f, 0.2f);
        spawn_pos.z = pos->z + rand_range_signed(0.0f, 0.2f);
        particle = particle_spawn_smoke(&spawn_pos, 0.0f, 1.0f, 1.01f, size, color_seed, &vel, 0x7F202020, 1);
        if (particle != 0) {
            particle[3] = 0x44;
            *(s16 *)(particle + 0xA) = 0x4B;
            particle[9] = 0x44;
            particle_data = particle + 0x20;
            *(f32 *)(particle_data + 0x1C) = 4.0f;
            *(s32 *)(particle_data + 4) = 3;
            particle_data[0xA] = 0x30;
            particle_data[0xB] = particle[0xA];
        }
        speed = rand_range(1.0f, 2.0f);
        tilt = rand_range(0.0f, 1.3962634f);
        yaw = angle_add(heading, rand_range_signed(0.0f, 1.3962634f));
        dir_from_angles(&vel, speed * 0.020000001f, yaw, tilt);
        spawn_pos.x = pos->x + rand_range_signed(0.0f, 0.1f);
        spawn_pos.y = pos->y + rand_range_signed(0.0f, 0.1f);
        spawn_pos.z = pos->z + rand_range_signed(0.0f, 0.1f);
        particle_spawn_ember(&spawn_pos, &vel, 0x19, 0x7F, 0x7F7F7F, color_seed, rand_range(0.1f, 0.5f) * 210000.0f, 500.0f, 1.0f, 0.0f, 1.0f);
    }
    if (big == 1) {
        color_seed = rand_below(0xFF);
        particle = particle_spawn_ember(pos, zero_vector, 4, 0x7F, 0x207080, color_seed, 525000.0f, 0.0f, 1.0f, 0.0f, 1.0f);
        if (particle != 0) {
            particle[2] = *D_L22_0021FFAC[0];
        }
        particle = particle_spawn_ember(pos, zero_vector, 4, 0x7F, 0x207080, (color_seed + 0x80) & 0xFF, 525000.0f, 0.0f, 1.0f, 0.0f, 1.0f);
        if (particle != 0) {
            particle[2] = *D_L22_0021FFAC[0];
        }
    }
}
/* localdecomp:end func_L22_00343800 */

/* localdecomp:start func_L22_00343C18 */
typedef struct {
    vu0_v4 vel;
    u16 lifetime;
    s16 trail_length;
    void *owner;
    s32 damage;
    s32 color;
    f32 particle_scale;
    u8 *target;
    f32 turn_rate;
} S_343C18v;

extern u8 zero_vector[8];
extern u8 *coll_hit_moby[];
extern vu0_v4 coll_hit_point_mylon[];
extern void projectile_l22_impact_burst(vu0_v4 *, s32, s32);
extern u8 *moby_damage_record(s32);
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern f32 fast_asin(f32);
extern f32 angle_wrap_front(f32);
extern void math_lerp_vec4(void *, void *, void *, f32);
extern f32 vec_length(void *);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern void moby_sounds_stop(void *, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 timer_tick_short(void *);
extern void vec_scale(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern void vec_random_direction_length(void *, f32, f32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void moby_remove(void *);

/* Update of a homing projectile: turns toward its target (dropped once dead), sweeps a collision
   line to the new position and trails flame particles. On a hit or timeout it goes to state 1,
   which removes it after a short countdown. */
void homing_projectile_update(u8 *moby) {
    vu0_v4 new_pos;
    vu0_v4 v10;
    vu0_v4 dir;
    u8 damage_info[0x30];
    vu0_v4 v60;
    S_343C18v *pvars;
    u8 *target;
    u8 *hit_moby;
    void *owner;
    u8 *damage_record;
    f32 angle;
    f32 blend;
    f32 sz;
    s32 hit;
    s32 n;
    s32 i;

    pvars = *(S_343C18v **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        *(u16 *)(moby + 0x96) += 1;
        target = pvars->target;
        if (target != 0) {
            damage_record = moby_damage_record((s32)target);
            if (target[0x20] == 0xFE) {
                pvars->target = 0;
            } else if (target[0x20] == 0xFD) {
                pvars->target = 0;
            } else if (damage_record != 0 && *(f32 *)damage_record <= 0.0f) {
                pvars->target = 0;
            } else if (*(u16 *)(moby + 0x96) >= 5) {
                dir = *(vu0_v4 *)(target + 0x10);
                dir.z += *(f32 *)(target + 0xC) * 0.0009765625f;
                vec_sub_ba(&dir, &dir, moby + 0x10);
                vec_set_length(&dir, &dir, 1.0f);
                vec_set_length(&v10, pvars, 1.0f);
                angle = angle_wrap_front(fast_asin(vec3_dot(&dir, &v10)) + 1.5707964f);
                blend = 1.0f;
                if (pvars->turn_rate < angle) {
                    blend = pvars->turn_rate / angle;
                }
                math_lerp_vec4(&dir, &v10, &dir, blend);
                vec_set_length(pvars, &dir, vec_length(pvars));
            }
        }
        vec_add_ba(&new_pos, moby + 0x10, pvars);
        if (pvars->trail_length < 12) {
            pvars->trail_length++;
        }
        damage_info_fill(damage_info, moby, 0x10001, pvars->damage, zero_vector);
        owner = pvars->owner;
        moby_list_coll_on();
        hit = coll_line(moby + 0x10, &new_pos, 0, owner, damage_info);
        if (hit != 0) {
            hit_moby = coll_hit_moby[0];
            /* Hitting a Holo Shield (class 0x186D) puts it in its hit reaction state. */
            if (hit_moby != 0 && *(s16 *)(hit_moby + 0xAA) == 0x186D && hit_moby[0x20] != 2 && hit_moby[0x20] != 5) {
                hit_moby[0x20] = 4;
            }
        }
        moby_list_coll_off();
        if (hit != 0) {
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
            moby_set_state(moby, 1, -1);
            projectile_l22_impact_burst(coll_hit_point_mylon, 0xA, 1);
        } else if (timer_tick_short(&pvars->lifetime) != 0) {
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
            moby_set_state(moby, 1, -1);
        } else {
            v10 = *(vu0_v4 *)(moby + 0x10);
            vec_scale(&dir, pvars, 0.2f);
            for (i = 0; i < 5; i++) {
                sz = rand_range(0.1f, 0.3f) * pvars->particle_scale;
                n = rand_below(0xFF);
                vec_random_direction_length(&v60, 0.0f, 0.1f);
                vec_add_ba(&v60, &v60, &v10);
                particle_spawn_flame(&v60, zero_vector, 0xC, pvars->color, n, 0x20, 0, sz * 210000.0f, sz * 0.2f * 210000.0f, 0.0f, 0);
                vec_add_ab(&v10, &v10, &dir);
            }
        }
        *(vu0_v4 *)(moby + 0x10) = new_pos;
        break;
    case 1:
        if (--pvars->trail_length == -1) {
            moby_remove(moby);
        }
        break;
    }
}
/* localdecomp:end func_L22_00343C18 */

/* localdecomp:start func_L22_00344050 */
typedef int u128_t __attribute__((mode(TI)));
extern u8 *moby_spawn(s32, s32);
extern void moby_follow_parent(void *, s32);
extern f32 fast_atan2(f32, f32);
extern f32 vec_length_xy(f32 *);
extern u8 *moby_damage_record(s32);
extern f32 homing_projectile_default_scale_factor;
__asm__(".extern D_L22_001DD0BC, 4");
/* Spawns a homing projectile (class 0xA72) from parent at a position, aimed along a velocity,
   with the given damage, flame color, target, scale and turn rate. Returns it, or 0. */
u8 *homing_projectile_spawn(s32 parent, u128_t *position, f32 *velocity, s32 damage, s32 color, s32 target, f32 scale, f32 turn_rate) {
    u8 *moby = moby_spawn(0xA72, 0x80);
    u8 *pvars;
    u8 *damage_record;
    if (moby != 0) {
        pvars = *(u8 **)(moby + 0x68);
        moby_follow_parent(moby, parent);
        *(u128_t *)(moby + 0x10) = *position;
        *(f32 *)(moby + 0xF8) = fast_atan2(velocity[0], velocity[1]);
        *(f32 *)(moby + 0xF4) = -fast_atan2(vec_length_xy(velocity), velocity[2]);
        *(u128_t *)pvars = *(u128_t *)velocity;
        *(u16 *)(pvars + 0x10) = 0x4B;
        *(s32 *)(pvars + 0x14) = parent;
        *(s32 *)(pvars + 0x18) = damage;
        *(s32 *)(pvars + 0x1C) = color;
        *(f32 *)(pvars + 0x28) = turn_rate;
        *(u16 *)(pvars + 0x12) = 0;
        *(f32 *)(pvars + 0x20) = scale;
        if (target != 0) {
            damage_record = moby_damage_record(target);
            if (damage_record != 0) {
                *(u16 *)(damage_record + 0x1E) = *(u16 *)(damage_record + 0x1E) | 0x80;
                if (damage_record[0xB] != 0) {
                    *(s32 *)(pvars + 0x24) = 0;
                } else {
                    *(s32 *)(pvars + 0x24) = target;
                }
            } else {
                *(s32 *)(pvars + 0x24) = target;
            }
        }
        if (scale == 1.0f) {
            *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * homing_projectile_default_scale_factor;
        } else {
            *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * scale;
        }
    }
    return moby;
}
/* localdecomp:end func_L22_00344050 */
