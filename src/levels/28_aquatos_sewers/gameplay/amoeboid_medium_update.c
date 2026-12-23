#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_28.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/level_28.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef int q_0039D530 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0039D530;

/* localdecomp:start func_L28_0039D530 */
extern f32 amoeboid_medium_walk_speed;
__asm__(".extern D_L28_001DDF00, 4");
extern f32 amoeboid_medium_walk_accel;
__asm__(".extern D_L28_001DDF04, 4");
extern f32 amoeboid_medium_lunge_range;
__asm__(".extern D_L28_001DDF08, 4");
extern f32 amoeboid_medium_lunge_min_facing;
__asm__(".extern D_L28_001DDF0C, 4");
extern f32 amoeboid_medium_lunge_speed;
__asm__(".extern D_L28_001DDF10, 4");
extern f32 amoeboid_medium_lunge_accel;
__asm__(".extern D_L28_001DDF14, 4");
extern s32 amoeboid_medium_lunge_substeps;
__asm__(".extern D_L28_001DDF18, 4");
extern f32 amoeboid_medium_knockback_anim_speed;
__asm__(".extern D_L28_001DDF1C, 4");
extern f32 amoeboid_medium_knockback_speed;
__asm__(".extern D_L28_001DDF20, 4");
extern f32 amoeboid_medium_knockback_accel;
__asm__(".extern D_L28_001DDF24, 4");
extern f32 amoeboid_medium_knockback_probe_radius;
__asm__(".extern D_L28_001DDF28, 4");
extern f32 amoeboid_medium_knockback_probe_height;
__asm__(".extern D_L28_001DDF2C, 4");
extern s32 amoeboid_medium_wander_time_limit;
__asm__(".extern D_L28_001DDF34, 4");
extern s32 amoeboid_medium_alert_pause_time;
__asm__(".extern D_L28_001DDF38, 4");
extern s32 amoeboid_medium_lunge_give_up_odds;
__asm__(".extern D_L28_001DDF3C, 4");
extern s32 amoeboid_medium_spray_count;
__asm__(".extern D_L28_001DDF40, 4");
extern f32 amoeboid_medium_spray_height;
__asm__(".extern D_L28_001DDF44, 4");
extern f32 amoeboid_medium_spray_position_jitter;
__asm__(".extern D_L28_001DDF48, 4");
extern f32 amoeboid_medium_spray_velocity_jitter;
__asm__(".extern D_L28_001DDF4C, 4");
extern f32 amoeboid_medium_spray_speed_min;
__asm__(".extern D_L28_001DDF50, 4");
extern f32 amoeboid_medium_spray_speed_max;
__asm__(".extern D_L28_001DDF54, 4");
extern f32 amoeboid_medium_spray_rise_min;
__asm__(".extern D_L28_001DDF58, 4");
extern f32 amoeboid_medium_spray_rise_max;
__asm__(".extern D_L28_001DDF5C, 4");
extern f32 amoeboid_medium_spray_gravity;
__asm__(".extern D_L28_001DDF60, 4");
extern f32 amoeboid_medium_spray_start_size;
__asm__(".extern D_L28_001DDF64, 4");
extern f32 amoeboid_medium_spray_end_size;
__asm__(".extern D_L28_001DDF68, 4");
extern s32 amoeboid_medium_spray_start_color_a;
__asm__(".extern D_L28_001DDF6C, 4");
extern s32 amoeboid_medium_spray_end_color_a;
__asm__(".extern D_L28_001DDF70, 4");
extern s32 amoeboid_medium_spray_start_color_b;
__asm__(".extern D_L28_001DDF74, 4");
extern s32 amoeboid_medium_spray_end_color_b;
__asm__(".extern D_L28_001DDF78, 4");
extern s32 amoeboid_medium_spray_fade_in_time;
__asm__(".extern D_L28_001DDF7C, 4");
extern s32 amoeboid_medium_spray_blend_time;
__asm__(".extern D_L28_001DDF80, 4");
extern s32 amoeboid_medium_spray_fade_out_min;
__asm__(".extern D_L28_001DDF84, 4");
extern s32 amoeboid_medium_spray_fade_out_max;
__asm__(".extern D_L28_001DDF88, 4");
extern s32 amoeboid_medium_burst_puff_count;
__asm__(".extern D_L28_001DDF8C, 4");
extern s32 amoeboid_medium_burst_puff_particles;
__asm__(".extern D_L28_001DDF90, 4");
extern f32 amoeboid_medium_burst_puff_spread;
__asm__(".extern D_L28_001DDF94, 4");
extern f32 amoeboid_medium_burst_position_jitter;
__asm__(".extern D_L28_001DDF98, 4");
extern f32 amoeboid_medium_burst_velocity_jitter;
__asm__(".extern D_L28_001DDF9C, 4");
extern f32 amoeboid_medium_burst_speed_min;
__asm__(".extern D_L28_001DDFA0, 4");
extern f32 amoeboid_medium_burst_speed_max;
__asm__(".extern D_L28_001DDFA4, 4");
extern f32 amoeboid_medium_burst_rise_min;
__asm__(".extern D_L28_001DDFA8, 4");
extern f32 amoeboid_medium_burst_rise_max;
__asm__(".extern D_L28_001DDFAC, 4");
extern f32 amoeboid_medium_burst_gravity;
__asm__(".extern D_L28_001DDFB0, 4");
extern f32 amoeboid_medium_burst_start_size;
__asm__(".extern D_L28_001DDFB4, 4");
extern f32 amoeboid_medium_burst_end_size;
__asm__(".extern D_L28_001DDFB8, 4");
extern s32 amoeboid_medium_burst_start_color_a;
__asm__(".extern D_L28_001DDFBC, 4");
extern s32 amoeboid_medium_burst_end_color_a;
__asm__(".extern D_L28_001DDFC0, 4");
extern s32 amoeboid_medium_burst_start_color_b;
__asm__(".extern D_L28_001DDFC4, 4");
extern s32 amoeboid_medium_burst_end_color_b;
__asm__(".extern D_L28_001DDFC8, 4");
extern s32 amoeboid_medium_burst_fade_in_time;
__asm__(".extern D_L28_001DDFCC, 4");
extern s32 amoeboid_medium_burst_blend_time;
__asm__(".extern D_L28_001DDFD0, 4");
extern s32 amoeboid_medium_burst_fade_out_time;
__asm__(".extern D_L28_001DDFD4, 4");
extern s32 amoeboid_medium_splash_count;
__asm__(".extern D_L28_001DDFD8, 4");
extern f32 amoeboid_medium_splash_height;
__asm__(".extern D_L28_001DDFDC, 4");
extern s32 amoeboid_medium_splash_start_color;
__asm__(".extern D_L28_001DDFE0, 4");
extern s32 amoeboid_medium_splash_end_color;
__asm__(".extern D_L28_001DDFE4, 4");
extern f32 amoeboid_medium_splash_speed_min;
__asm__(".extern D_L28_001DDFE8, 4");
extern f32 amoeboid_medium_splash_speed_max;
__asm__(".extern D_L28_001DDFEC, 4");
extern f32 amoeboid_medium_splash_size_min;
__asm__(".extern D_L28_001DDFF0, 4");
extern f32 amoeboid_medium_splash_size_max;
__asm__(".extern D_L28_001DDFF4, 4");
extern f32 amoeboid_medium_splash_position_jitter;
__asm__(".extern D_L28_001DDFF8, 4");
extern f32 amoeboid_medium_splash_velocity_jitter;
__asm__(".extern D_L28_001DDFFC, 4");


extern u8 *moby_table_base_aquatos_sewers;
__asm__(".extern D_L28_001DEC9C, 16");
extern s32 level_frame_count;
extern s32 coll_hit_moby[];
extern u8 *D_001A73E8[];
extern u8 hero[];

extern s32 amoeboid_medium_take_hit(u8 *);
extern void amoeboid_medium_split(u8 *);
extern void amoeboid_medium_tick(u8 *);
extern void moby_remove(void *);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 walker_frame_move_to(void *, void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern void vec3_cross(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 vec_distance_xy(void *, void *);
extern s32 moby_play_sound(s32, s32, void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern f32 moby_anim_frame_number(void *);
extern void ball_damage_pushed_at_joint(u8 *, s32, f32, s32, f32, f32, s32, s32, s32);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void ball_damage_pushed(u8 *, void *, s32, s32, s32, s32, f32, f32, f32);
extern void vec_jitter(void *, f32);
extern s32 colour_lerp(f32, u32, u32);
extern void func_L01_004739D8(void *, void *, s32, s32, s16, u8, f32);
extern s32 particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);

/* Returns the smaller of two floats. */
static inline f32 fmin_0039D530(f32 a, f32 b) {
    if (a < b) return a;
    return b;
}
/* Returns the smaller of two floats. */
static inline f32 fmin2_0039D530(f32 a, f32 b) {
    return a < b ? a : b;
}
#define FRAMES(x) (((x) * 5 + 2) / 6)
#define U8(p, o) (((struct { u8 _p[o]; u8 v; } *)(p))->v)
#define U16(p, o) (((struct { u8 _p[o]; u16 v; } *)(p))->v)
#define S16(p, o) (((struct { u8 _p[o]; s16 v; } *)(p))->v)
#define S32(p, o) (((struct { u8 _p[o]; s32 v; } *)(p))->v)
#define F32(p, o) (((struct { u8 _p[o]; f32 v; } *)(p))->v)

/* Update of the medium amoeboid (the enemy that splits when killed; the identification is
   probable). States: 1 dormant until its conditions are met, 2 emerging (grows to size over 25
   frames), 3 idle, 4 wandering to a random point near its home, 5 a pause after being alerted, 6
   closing on its target and attacking, 7 finishing an animation, 8 knocked back, spraying
   particles, 9 bursting. On bursting it splits into two small ones. */
void amoeboid_medium_update(u8 *self) {
    V4_0039D530 v;
    V4_0039D530 a;
    V4_0039D530 b;
    V4_0039D530 c;
    V4_0039D530 n;
    u8 *pvars = *(u8 **)(self + 0x68);
    u8 *linked;
    s32 linked_index;
    s32 i, j, k, step, n8;
    f32 heading, lifetime, facing_dot, splash_size, saved_a4;

    if (amoeboid_medium_take_hit(self) != 0) {
        amoeboid_medium_split(self);
        moby_remove(self);
        return;
    }

    /* a, b and c are scratch vectors; in the particle loops a is the position and b and c the
       start and end velocities. */
    switch (self[0x20]) {
    case 1:
        if (S32(pvars, 0x1CC) == 2) {
            moby_set_state(self, 2, -1);
            break;
        }
        linked_index = S32(pvars, 0x1C0);
        if (linked_index != -1) {
            linked = moby_table_base_aquatos_sewers + (linked_index << 8);
            if (linked == 0 || linked[0x20] == 0xFE || linked[0x20] == 0xFD) {
                if (rand_below(0x32) == 0) {
                    moby_set_state(self, 2, -1);
                    break;
                }
            }
        } else if (S32(pvars, 0x1C8) != linked_index) {
            linked = moby_table_base_aquatos_sewers + (S32(pvars, 0x1C8) << 8);
            if (linked == 0 || linked[0x20] == 0xFE || linked[0x20] == 0xFD) {
                if (rand_below(0x32) == 0) {
                    moby_set_state(self, 2, -1);
                    break;
                }
            }
        } else if (S16(pvars, 0x174) == 1) {
            if (rand_below(0x32) == 0) {
                moby_set_state(self, 2, -1);
                break;
            }
        }
        break;
    case 2:
        if (moby_state_entered(self) != 0) {
            u8 *class_data = *(u8 **)(self + 0x24);
            U16(self, 0x34) &= ~0x41;
            U16(self, 0x34) |= U16(class_data, 0x44) & 0x1000;
            S32(self, 0x98) = S32(class_data, 0x10);
            if (self[0x43] != 2) {
                moby_anim_blend(self, 2, 0, 8);
            }
            S16(pvars, 0x36) = 0x21;
            F32(self, 0xC0) = 1.0f;
            S32(self, 0xC4) = 0;
            S32(self, 0xC8) = 0;
            vec_sub_ba(&v, pvars + 0x160, self + 0x10);
            vec_set_length(&v, &v, 1.0f);
            if (abs_asm(vec3_dot(&v, self + 0xE0) < 0.9f)) {
                *(q_0039D530 *)(self + 0xC0) = *(q_0039D530 *)&v;
            }
            vec3_cross(self + 0xD0, self + 0xE0, self + 0xC0);
            vec_set_length(self + 0xD0, self + 0xD0, 1.0f);
            vec3_cross(self + 0xC0, self + 0xD0, self + 0xE0);
            vec_set_length(self + 0xC0, self + 0xC0, 1.0f);
            F32(pvars, 0x1D8) = F32(self, 0x2C);
            moby_play_sound(6, 0, self);
        }
        walker_frame_move_to(self, self + 0x10);
        F32(self, 0x2C) = fmin2_0039D530(F32(pvars, 0x1D8) * (f32)U16(self, 0x96) / 25.0f, F32(pvars, 0x1D8));
        if (self[0x60] & 2) {
            moby_set_state(self, 3, -1);
            if (self[0x43] != 1) {
                moby_anim_blend(self, 1, 0, 8);
            }
            F32(self, 0x2C) = F32(pvars, 0x1D8);
        }
        break;
    case 3:
        if (moby_state_entered(self) != 0) {
            if (self[0x42] != 1 && self[0x43] != 1) {
                moby_anim_blend(self, 1, 0, 8);
            }
        }
        walker_frame_move_to(self, self + 0x10);
        if (S16(pvars, 0x174) == 1 && (rand_below(0x32) == 0 || U16(self, 0x96) > 0x32)) {
            moby_set_state(self, 6, -1);
            break;
        }
        if (S32(pvars, 0x1D0) != 0 && (rand_below(0x19) == 0 || U16(self, 0x96) > 0x19)) {
            moby_set_state(self, 5, -1);
            S32(pvars, 0x1D0) = 0;
        }
        break;
    case 4:
        if (moby_state_entered(self) != 0) {
            f32 wander_angle, wander_radius;
            if (self[0x42] != 0 && self[0x43] != 0) {
                moby_anim_blend(self, 0, 0, 8);
            }
            wander_angle = rand_angle();
            wander_radius = rand_range(4.0f, 8.0f);
            qzero(pvars + 0x1B0);
            F32(pvars, 0x1B0) = fast_cos(wander_angle) * wander_radius;
            F32(pvars, 0x1B4) = fast_sin(wander_angle) * wander_radius;
            vec_add_ab(pvars + 0x1B0, pvars + 0x1B0, pvars + 0x1A0);
            walker_set_params(self, amoeboid_medium_walk_accel * 0.5f * 0.00040000002f, amoeboid_medium_walk_speed * 0.5f * 0.020000001f,
                              0.010053097f, 0.25132743f);
        }
        vec_set_length(&a, self + 0xC0, 3.0f);
        vec_add_ba(&v, self + 0x10, &a);
        walker_frame_move_to(self, &v);
        heading = fast_atan2(F32(pvars, 0x1B0) - F32(self, 0x10), F32(pvars, 0x1B4) - F32(self, 0x14));
        if (angle_between(F32(self, 0xF8), heading) > 0.17453292f) {
            vec_rotate_axis(self + 0xC0, self + 0xC0, self + 0xE0, 0.09075713f);
            vec_rotate_axis(self + 0xD0, self + 0xD0, self + 0xE0, 0.09075713f);
            F32(self, 0xF8) = fast_atan2(F32(self, 0xC0), F32(self, 0xC4));
        }
        if (vec_distance_xy(self + 0x10, pvars + 0x1B0) < 0.75f) {
            moby_set_state(self, 4, -1);
        }
        if (S16(pvars, 0x174) == 1 || FRAMES(amoeboid_medium_wander_time_limit) < U16(self, 0x96)) {
            moby_set_state(self, 3, -1);
        }
        break;
    case 5:
        if (moby_state_entered(self) != 0) {
            if (self[0x42] != 1 && self[0x43] != 1) {
                moby_anim_blend(self, 1, 0, 8);
            }
        }
        walker_frame_move_to(self, self + 0x10);
        if (S16(pvars, 0x174) == 1) {
            moby_set_state(self, 6, -1);
            break;
        }
        if (FRAMES(amoeboid_medium_alert_pause_time) < U16(self, 0x96) && rand_below(0x53) == 0) {
            moby_set_state(self, 3, -1);
        }
        break;
    case 6:
        if (moby_state_entered(self) != 0) {
            if (self[0x43] != 0) {
                moby_anim_blend(self, 0, 0, 8);
            }
            self[0xBC] = 0;
            walker_set_params(self, amoeboid_medium_walk_accel * 0.00040000002f, amoeboid_medium_walk_speed * 0.020000001f, 0.010053097f,
                              0.25132743f);
        }
        if (self[0xBC] == 0) {
            walker_frame_move_to(self, pvars + 0x160);
            F32(self, 0xF8) = fast_atan2(F32(self, 0xC0), F32(self, 0xC4));
            if (rand_below(FRAMES(amoeboid_medium_lunge_give_up_odds)) == 0) {
                moby_set_state(self, 7, -1);
            }
            vec_sub_ba(&v, pvars + 0x160, self + 0x10);
            vec_set_length(&v, &v, 1.0f);
            facing_dot = vec3_dot(&v, self + 0xC0);
            if (vec_distance_xy(self + 0x10, pvars + 0x160) < amoeboid_medium_lunge_range && amoeboid_medium_lunge_min_facing < facing_dot) {
                self[0xBC] = 1;
                if (self[0x43] != 4) {
                    moby_anim_blend(self, 4, 0, 8);
                }
                walker_set_params(self, amoeboid_medium_lunge_accel * 0.00040000002f, amoeboid_medium_lunge_speed * 0.020000001f,
                                  0.010053097f, 0.25132743f);
            }
        } else if (self[0xBC] == 1) {
            if (moby_anim_frame_number(self) > 11.0f && moby_anim_frame_number(self) < 18.0f && self[0x42] == 4 &&
                vec_distance_xy(self + 0x10, pvars + 0x160) > 1.75f) {
                saved_a4 = F32(pvars, 0xA4);
                S32(pvars, 0xA4) = 0;
                for (step = 0; step < amoeboid_medium_lunge_substeps; step++) {
                    vec_sub_ba(&v, pvars + 0x160, self + 0x10);
                    vec_scale(&v, &v, 1.0f / (f32)amoeboid_medium_lunge_substeps);
                    vec_add_ba(&a, self + 0x10, &v);
                    walker_frame_move_to(self, &a);
                    S32(pvars, 0x12C) = level_frame_count - 1;
                }
                F32(pvars, 0xA4) = saved_a4;
                {
                    u8 *hero_data = hero;
                    ball_damage_pushed_at_joint(self, 0, 1.1f, S32(pvars, 0x170) == S32(hero_data, 0x25C0) ? 1 : 0x10001, 7.0f, 1.5f, 0, 1, 0);
                }
            }
            if (self[0x60] & 2) {
                if (D_001A73E8[0] == self) {
                    moby_set_state(self, 7, -1);
                } else {
                    moby_set_state(self, 6, -1);
                }
            }
        }
        if (S16(pvars, 0x174) != 1) {
            moby_set_state(self, 4, -1);
        }
        break;
    case 7:
        if (moby_state_entered(self) != 0 && self[0x43] != 3) {
            moby_anim_blend(self, 3, 0, 5);
        }
        walker_frame_move_to(self, self + 0x10);
        if (self[0x60] & 2) {
            moby_set_state(self, self[0x94], -1);
        }
        break;
    case 8:
        if (moby_state_entered(self) != 0) {
            if (self[0x43] != 3) {
                moby_anim_blend(self, 3, 0, 2);
            }
            walker_set_params(self, amoeboid_medium_knockback_accel * 0.00040000002f, amoeboid_medium_knockback_speed * 0.020000001f, 0.010053097f,
                              0.25132743f);
            S32(pvars, 0xA8) |= 0x10;
            F32(self, 0x48) = amoeboid_medium_knockback_anim_speed;
            v = *(V4_0039D530 *)(self + 0xE0);
            for (n8 = 0; n8 < amoeboid_medium_spray_count; n8++) {
                f32 angle, speed, rise, size_scale, lifetime;
                s32 start_color, end_color;
                angle = rand_angle();
                speed = rand_range(amoeboid_medium_spray_speed_min, amoeboid_medium_spray_speed_max);
                rise = rand_range(amoeboid_medium_spray_rise_min, amoeboid_medium_spray_rise_max);
                qzero(&b);
                b.x += fast_cos(angle) * (speed * 0.020000001f);
                b.y += fast_sin(angle) * (speed * 0.020000001f);
                vec_set_length(&n, &v, rise * 0.020000001f);
                vec_add_ba(&b, &b, &n);
                c = b;
                vec_set_length(&n, &v, -(amoeboid_medium_spray_gravity * 0.00040000002f) * (f32)FRAMES(amoeboid_medium_spray_blend_time));
                vec_add_ab(&c, &c, &n);
                size_scale = rand_range(0.5f, 1.5f);
                b.w = size_scale * amoeboid_medium_spray_start_size;
                c.w = size_scale * amoeboid_medium_spray_end_size;
                vec_set_length(&a, &v, amoeboid_medium_spray_height);
                vec_add_ba(&a, &a, self + 0x10);
                vec_jitter(&a, amoeboid_medium_spray_position_jitter);
                vec_jitter(&c, amoeboid_medium_spray_velocity_jitter * 0.020000001f);
                start_color = colour_lerp(rand_range(0.0f, 1.0f), amoeboid_medium_spray_start_color_a, amoeboid_medium_spray_start_color_b);
                end_color = colour_lerp(rand_range(0.0f, 1.0f), amoeboid_medium_spray_end_color_a, amoeboid_medium_spray_end_color_b);
                lifetime = rand_range((f32)amoeboid_medium_spray_fade_out_min, (f32)amoeboid_medium_spray_fade_out_max);
                particle_spawn_three_phase(&a, &b, &c, start_color, end_color, FRAMES(amoeboid_medium_spray_fade_in_time), FRAMES(amoeboid_medium_spray_blend_time),
                                  (s32)((lifetime * 5.0f + 2.0f) / 6.0f), -1);
            }
        }
        vec_set_length(&a, self + 0xC0, -3.0f);
        vec_add_ba(&v, self + 0x10, &a);
        walker_frame_move_to(self, &v);
        vec_set_length(&b, self + 0xE0, amoeboid_medium_knockback_probe_height);
        vec_add_ab(&b, &b, self + 0x10);
        if (coll_sphere_push(&b, 0, self, amoeboid_medium_knockback_probe_radius) != 0) {
            S32(pvars, 0xA8) &= ~0x10;
            ball_damage_pushed(self, &b, 0x10000, 0, 1, 0, amoeboid_medium_knockback_probe_radius, 5.0f, 1.0f);
            if (F32(pvars, 0x30) < 0.0f) {
                moby_set_state(self, 9, -1);
            } else if (coll_hit_moby[0] == 0) {
                moby_set_state(self, 6, -1);
            }
        }
        if ((self[0x60] & 2) ||
            (U16(self, 0x96) > 2 && rand_below((s32)((60.0f / amoeboid_medium_knockback_anim_speed * 5.0f + 2.0f) / 6.0f)) == 0)) {
            S32(pvars, 0xA8) &= ~0x10;
            if (F32(pvars, 0x30) < 0.0f) {
                moby_set_state(self, 9, -1);
            } else {
                moby_set_state(self, 6, -1);
            }
        }
        break;
    case 9:
        amoeboid_medium_split(self);
        v = *(V4_0039D530 *)(self + 0xE0);
        for (i = 0; i < amoeboid_medium_splash_count; i++) {
            vec_set_length(&a, &v, rand_range(amoeboid_medium_splash_speed_min, amoeboid_medium_splash_speed_max) * 0.020000001f);
            vec_jitter(&a, amoeboid_medium_splash_velocity_jitter * 0.020000001f);
            vec_set_length(&b, &v, amoeboid_medium_splash_height);
            vec_add_ab(&b, &b, self + 0x10);
            vec_jitter(&b, amoeboid_medium_splash_position_jitter);
            splash_size = rand_range(amoeboid_medium_splash_size_min, amoeboid_medium_splash_size_max) * 210000.0f;
            func_L01_004739D8(&b, &a, amoeboid_medium_splash_start_color, amoeboid_medium_splash_end_color, FRAMES(rand_int(0x78, 0xF0)), 0, splash_size);
        }
        for (j = 0; j < amoeboid_medium_burst_puff_count; j++) {
            f32 angle, speed, rise;
            a = *(V4_0039D530 *)(self + 0x10);
            vec_jitter(&a, amoeboid_medium_burst_puff_spread);
            angle = rand_angle();
            speed = rand_range(amoeboid_medium_burst_speed_min, amoeboid_medium_burst_speed_max);
            rise = rand_range(amoeboid_medium_burst_rise_min, amoeboid_medium_burst_rise_max);
            qzero(&b);
            b.x += fast_cos(angle) * (speed * 0.020000001f);
            b.y += fast_sin(angle) * (speed * 0.020000001f);
            b.z += rise * 0.020000001f;
            c = b;
            c.z -= amoeboid_medium_burst_gravity * 0.00040000002f * (f32)FRAMES(amoeboid_medium_burst_blend_time);
            for (k = 0; k < amoeboid_medium_burst_puff_particles; k++) {
                f32 size_scale, lifetime;
                s32 start_color, end_color;
                size_scale = rand_range(0.5f, 1.5f);
                b.w = size_scale * amoeboid_medium_burst_start_size;
                c.w = size_scale * amoeboid_medium_burst_end_size;
                vec_jitter(&a, amoeboid_medium_burst_position_jitter);
                vec_jitter(&c, amoeboid_medium_burst_velocity_jitter * 0.020000001f);
                start_color = colour_lerp(rand_range(0.0f, 1.0f), amoeboid_medium_burst_start_color_a, amoeboid_medium_burst_start_color_b);
                end_color = colour_lerp(rand_range(0.0f, 1.0f), amoeboid_medium_burst_end_color_a, amoeboid_medium_burst_end_color_b);
                lifetime = (f32)amoeboid_medium_burst_fade_out_time;
                lifetime = rand_range(lifetime * 0.5f, lifetime * 2.5f);
                particle_spawn_three_phase(&a, &b, &c, start_color, end_color, FRAMES(amoeboid_medium_burst_fade_in_time), FRAMES(amoeboid_medium_burst_blend_time),
                                  (s32)((lifetime * 5.0f + 2.0f) / 6.0f), -1);
            }
        }
        moby_remove(self);
        return;
    }
    amoeboid_medium_tick(self);
}
/* localdecomp:end func_L28_0039D530 */

/* localdecomp:start func_L28_0039E820 */
typedef int q_0039E820 __attribute__((mode(TI)));
extern s32 amoeboid_medium_init(void *);
extern void moby_remove(void *);
extern u8 *damage_queue_get(void *, s32, s32);
extern s32 timer_tick_short(void *);
extern void moby_set_state(void *, s32, s32);
extern u8 moby_weapon_item(void *);
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern void vec3_cross(void *, void *, void *);
extern void moby_group_flag_same_class(void *);
extern s32 enemy_infection_update(void *, void *, s32);
extern void amoeboid_medium_split(u8 *);
extern void moby_colour_pulse_update(void *, void *);
extern void moby_hit_flash_start_front(void *, void *);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
/* Hit and infection handling for the medium amoeboid: a hit takes its damage from the health at
   pvars +0x30, flashes the moby and knocks it back (state 8); a hit on itself, or running out of
   health, bursts it (state 9). Returns 1 if the caller should stop: the moby was removed or
   split here, or pvars +0x3E is 2. */
s32 amoeboid_medium_take_hit(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *attack;
    s32 state;
    vu0_v4 knock_dir;
    if (moby[0x20] == 0) {
        if (amoeboid_medium_init(moby) != 0) return 1;
    }
    if (*(f32 *)(moby + 0x18) < *(f32 *)(pvars + 0x1A8) - 200.0f) {
        moby_remove(moby);
        return 1;
    }
    moby_colour_pulse_update(moby, pvars + 0x180);
    attack = damage_queue_get(moby, 0x10000, 0);
    if (timer_tick_short(pvars + 0x36) == 0) attack = 0;
    if (attack != 0) {
        *(f32 *)(pvars + 0x30) -= *(f32 *)(attack + 0x2C);
        if (*(u8 **)(attack + 0x20) != moby) goto chase;
    } else {
        if (!(*(f32 *)(pvars + 0x30) <= 0.0f)) goto done;
        if (moby[0x20] == 8) goto done;
        if (moby[0x20] == 9) goto done;
    }
    moby_set_state(moby, 9, -1);
    goto hit;
chase:
            pvars[0x47] = moby_weapon_item(*(u8 **)(attack + 0x20));
            vec_set_length(&knock_dir, attack + 0x10, -1.0f);
            if (abs_asm(vec3_dot(&knock_dir, moby + 0xE0) < 0.9f)) *(q_0039E820 *)(moby + 0xC0) = *(q_0039E820 *)&knock_dir;
            vec3_cross(moby + 0xD0, moby + 0xE0, moby + 0xC0);
            vec_set_length(moby + 0xD0, moby + 0xD0, 1.0f);
            vec3_cross(moby + 0xC0, moby + 0xD0, moby + 0xE0);
            vec_set_length(moby + 0xC0, moby + 0xC0, 1.0f);
            *(s16 *)(pvars + 0x36) = 0x11;
            moby_hit_flash_start_front(moby, pvars + 0x180);
            moby_set_state(moby, 8, -1);
hit:
    moby_group_flag_same_class(moby);
done:
    moby[0xA8] = 0xFF;
    enemy_infection_update(moby, pvars + 0x30, 0);
    if (pvars[0x5E] != 0) {
        amoeboid_medium_split(moby);
        return 1;
    }
    if (pvars[0x3E] == 2) return 1;
    if (pvars[0x5F] != 0) {
        enemy_roster_add(moby, 5);
        state = moby[0x20];
        if ((u32)(state - 3) < 2 || state == 1) {
            enemy_find_target(moby, *(s32 *)(pvars + 0x190), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(pvars + 0x194), 10.0f, 1.0f);
        } else {
            enemy_find_target(moby, *(s32 *)(pvars + 0x198), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(pvars + 0x19C), 10.0f, 1.0f);
        }
    } else {
        enemy_roster_add(moby, 3);
        state = moby[0x20];
        if ((u32)(state - 3) < 2 || state == 1) {
            enemy_find_target(moby, *(s32 *)(pvars + 0x190), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(pvars + 0x194), 10.0f, 1.0f);
        } else {
            enemy_find_target(moby, *(s32 *)(pvars + 0x198), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(pvars + 0x19C), 10.0f, 1.0f);
        }
    }
    return 0;
}
/* localdecomp:end func_L28_0039E820 */

/* localdecomp:start func_L28_0039EBC8 */
/* stores to 0x34 and 0xB8 go through a struct so sched1 sees them as not aliasing the $gp scalars */

typedef int u128_0039EBC8 __attribute__((mode(TI)));
extern f32 amoeboid_medium_walk_speed;
extern f32 amoeboid_medium_walk_accel;
extern u8 D_L28_001DDF30;
__asm__(".extern D_L28_001DDF00, 4");
__asm__(".extern D_L28_001DDF04, 4");
__asm__(".extern D_L28_001DDF30, 1");
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_sounds_stop(void *, s32);
extern void refresh_moby_spatial_bounds_from_basis(void *);
typedef struct { u8 pad[0x23]; u8 f23; u8 pad2[0x10]; u16 f34; u8 pad3[0x82]; s32 fB8; } AmoeboidMediumMobyView;
/* Sets up a medium amoeboid: saves its home position, movement and collision settings and 10
   health (unless already set), and starts it idle (state 3), or hidden and dormant (state 1) if
   it is waiting on linked mobys. Returns 0. */
s32 amoeboid_medium_init(void *self) {
    u8 *moby = self;
    f32 walk_accel, walk_speed;
    u8 *pvars = *(u8 **)(moby + 0x68);
    *(u128_0039EBC8 *)(pvars + 0x1A0) = *(u128_0039EBC8 *)(moby + 0x10);
    if (*(s16 *)(moby + 0xB2) == 0) {
        *(s32 *)(pvars + 0x1C0) = -1;
        *(s32 *)(pvars + 0x1C8) = -1;
    }
    moby[0x23] = 0x70;
    ((AmoeboidMediumMobyView *)moby)->f34 |= 0x2100;
    ((AmoeboidMediumMobyView *)moby)->fB8 = 0;
    walk_accel = amoeboid_medium_walk_accel * 0.00040000002f;
    walk_speed = amoeboid_medium_walk_speed * 0.020000001f;
    *(s32 *)(pvars + 0xA8) |= 5;
    *(f32 *)(pvars + 0x78) = 2.0f;
    *(f32 *)(pvars + 0x70) = 0.75f;
    *(f32 *)(pvars + 0x74) = 0.15000001f;
    *(f32 *)(pvars + 0x7C) = 2.0f;
    *(f32 *)(pvars + 0x80) = 12.566371f;
    *(f32 *)(pvars + 0xA0) = 0.34906584f;
    *(f32 *)(pvars + 0x9C) = 0.00392f;
    walker_set_params(moby, walk_accel, walk_speed, 0.010053097f, 0.25132743f);
    pvars[0x58] = 0x14;
    pvars[0x5A] = 0xE;
    if (*(s16 *)(pvars + 0x34) == 0) {
        *(s16 *)(pvars + 0x34) = 10;
        *(f32 *)(pvars + 0x30) = 10.0f;
    }
    *(f32 *)(pvars + 0x40) = 0.25f;
    pvars[0x39] = D_L28_001DDF30;
    pvars[0x64] = 1;
    pvars[0x3E] = 1;
    pvars[0x3F] = 0;
    moby_set_state(moby, 3, -1);
    if (moby[0x43] != 1) moby_anim_blend(moby, 1, 0, 0);
    if (*(s32 *)(pvars + 0x1C0) != -1 || *(unsigned long *)(pvars + 0x1C8) != 0xFFFFFFFFUL) {
        moby_set_state(moby, 1, -1);
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        *(s32 *)(moby + 0x98) = 0;
        moby_sounds_stop(moby, 1);
    }
    refresh_moby_spatial_bounds_from_basis(moby);
    return 0;
}
/* localdecomp:end func_L28_0039EBC8 */

/* localdecomp:start func_L28_0039EDB8 */
extern s32 moby_play_sound(s32, s32, void *);
extern u8 *moby_spawn(s32, s32);
extern void moby_follow_parent(u8 *, u8 *);
extern void moby_lights_from_hero(u8 *);
extern void vec_set_length(void *, void *, f32);
extern s32 amoeboid_small_init(void *);
extern void moby_killed(u8 *, s32, s32);
typedef int q_0039EDB8 __attribute__((mode(TI)));
/* Spawns one small amoeboid from a splitting one, offset `side` units sideways and a little
   upward, with the parent's orientation and target settings, and initializes it. */
static __inline__ void spawn_0039EDB8(u8 *self, u8 *pvars, f32 side) {
    vu0_v4 side_offset, up_offset;
    u8 *piece;
    u8 *piece_pvars;
    piece = moby_spawn(0x1B5D, 0x200);
    if (piece != 0) {
        moby_follow_parent(piece, self);
        *(u16 *)(piece + 0x34) |= 0x20;
        moby_lights_from_hero(piece);
        piece_pvars = *(u8 **)(piece + 0x68);
        *(s32 *)(piece_pvars + 0x180) = *(s32 *)(pvars + 0x190);
        *(s32 *)(piece_pvars + 0x188) = *(s32 *)(pvars + 0x198);
        *(f32 *)(piece_pvars + 0x18C) = *(f32 *)(pvars + 0x19C);
        *(f32 *)(piece_pvars + 0x184) = *(f32 *)(pvars + 0x194);
        *(u8 **)(piece_pvars + 0x1C) = piece_pvars + 0x70;
        *(u8 **)(piece_pvars + 0xC) = piece_pvars + 0x160;
        *(u8 **)(piece_pvars + 0x0) = piece_pvars + 0x30;
        *(s16 *)(piece_pvars + 0x36) = 0x1E;
        *(s32 *)(piece_pvars + 0x1BC) = 2;
        vec_set_length(&side_offset, self + 0xD0, side);
        vec_add_ab(piece + 0x10, &side_offset, self + 0x10);
        vec_set_length(&up_offset, self + 0xE0, 0.6f);
        vec_add_ab(piece + 0x10, &up_offset, piece + 0x10);
        *(q_0039EDB8 *)(piece + 0xC0) = *(q_0039EDB8 *)(self + 0xC0);
        *(q_0039EDB8 *)(piece + 0xD0) = *(q_0039EDB8 *)(self + 0xD0);
        *(q_0039EDB8 *)(piece + 0xE0) = *(q_0039EDB8 *)(self + 0xE0);
        *(s16 *)(piece + 0xB6) = 0x14;
        amoeboid_small_init(piece);
    }
}
/* Death of a medium amoeboid: plays two sounds, spawns two small ones to its left and right,
   records the kill and clears flag 0x20. */
void amoeboid_medium_split(u8 *self) {
    u8 *pvars = *(u8 **)(self + 0x68);
    moby_play_sound(0, 0, self);
    moby_play_sound(1, 0, self);
    spawn_0039EDB8(self, pvars, 0.5f);
    spawn_0039EDB8(self, pvars, -0.5f);
    moby_killed(self, 0, 3);
    *(u16 *)(self + 0x34) &= 0xFFDF;
}
/* localdecomp:end func_L28_0039EDB8 */

/* localdecomp:start func_L28_0039F010 */
extern u8 camera_position[];
extern void draw_callback2_add(void *, void *);
extern void splitter_medium_glows_draw(void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern s32 colour_lerp(f32, u32, u32);
/* Per-frame upkeep of the medium amoeboid: counts frames in the state (+0x96), probes the ground
   when visible and within 32 units of the point at `camera_position` (probably the camera), queues
   its extra draw callback unless dormant, and pulses its color. */
void amoeboid_medium_tick(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 pulse_phase;
    if (*(u16 *)(moby + 0x96) <= 0xFFFE) *(u16 *)(moby + 0x96) = *(u16 *)(moby + 0x96) + 1;
    if (moby[0x31] != 0) {
        if (vec_distance_squared(camera_position, moby + 0x10) < 1024.0f) {
            moby_ground_probe(moby);
            moby[0x6F] = 0x1E;
        }
    }
    if (moby[0x20] != 1 && moby[0x31] != 0) draw_callback2_add(splitter_medium_glows_draw, moby);
    pulse_phase = angle_add(*(f32 *)(pvars + 0x1DC), 0.15358898f);
    *(f32 *)(pvars + 0x1DC) = pulse_phase;
    *(s32 *)(moby + 0x78) = colour_lerp((fast_sin(pulse_phase) + 1.0f) * 0.5f, 0x8000A0A0, 0x80005050);
}
/* localdecomp:end func_L28_0039F010 */
