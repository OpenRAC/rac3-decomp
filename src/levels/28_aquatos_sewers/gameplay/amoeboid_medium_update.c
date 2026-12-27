#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_28.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/level_28.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/aquatos_sewers_records.h"
#include "structs/aquatos_records.h"

/* KEPT: these accesses go through a type of their own; the named field moves instructions. */
#define FLD(base, T, off) (((struct { u8 pad[off]; T v; } *)(base))->v)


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
extern struct Hero hero;

extern s32 amoeboid_medium_take_hit(struct Moby *);
extern void amoeboid_medium_split(struct Moby *);
extern void amoeboid_medium_tick(struct Moby *);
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
extern void ball_damage_pushed_at_joint(struct Moby *, s32, f32, s32, f32, f32, s32, s32, s32);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void ball_damage_pushed(struct Moby *, void *, s32, s32, s32, s32, f32, f32, f32);
extern void vec_jitter(void *, f32);
extern s32 colour_lerp(f32, u32, u32);
extern void particle_spawn_cold_splash(void *, void *, s32, s32, s16, u8, f32);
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

/* Update of the medium amoeboid (the enemy that splits when killed; the identification is
   probable). States: 1 dormant until its conditions are met, 2 emerging (grows to size over 25
   frames), 3 idle, 4 wandering to a random point near its home, 5 a pause after being alerted, 6
   closing on its target and attacking, 7 finishing an animation, 8 knocked back, spraying
   particles, 9 bursting. On bursting it splits into two small ones. */
void amoeboid_medium_update(struct Moby *self) {
    vu0_v4 v;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    vu0_v4 n;
    struct HeroTransitionsAquatosRec *pvars = self->pvar;
    struct Moby *linked;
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
    switch (self->state) {
    case 1:
        if (pvars->unk_1CC == 2) {
            moby_set_state(self, 2, -1);
            break;
        }
        linked_index = pvars->linked_index;
        if (linked_index != -1) {
            linked = moby_table_base_aquatos_sewers + (linked_index << 8);
            if (linked == 0 || linked->state == 0xFE || linked->state == 0xFD) {
                if (rand_below(0x32) == 0) {
                    moby_set_state(self, 2, -1);
                    break;
                }
            }
        } else if (FLD(pvars, s32, 0x1C8) != linked_index) {
            linked = moby_table_base_aquatos_sewers + (FLD(pvars, s32, 0x1C8) << 8);
            if (linked == 0 || linked->state == 0xFE || linked->state == 0xFD) {
                if (rand_below(0x32) == 0) {
                    moby_set_state(self, 2, -1);
                    break;
                }
            }
        } else if (pvars->target_valid == 1) {
            if (rand_below(0x32) == 0) {
                moby_set_state(self, 2, -1);
                break;
            }
        }
        break;
    case 2:
        if (moby_state_entered(self) != 0) {
            struct MobyClass *class_data = self->pclass;
            self->mode_flags &= ~0x41;
            self->mode_flags |= class_data->mode_flags & 0x1000;
            self->collision = class_data->collision;
            if (self->cur_seq != 2) {
                moby_anim_blend(self, 2, 0, 8);
            }
            pvars->hit_delay = 0x21;
            self->matrix[0].x = 1.0f;
            *(s32 *)&((struct Moby *)self)->matrix[0].y = 0;
            *(s32 *)&((struct Moby *)self)->matrix[0].z = 0;
            vec_sub_ba(&v, &pvars->unk_130[48], &self->position);
            vec_set_length(&v, &v, 1.0f);
            if (abs_asm(vec3_dot(&v, &self->matrix[2]) < 0.9f)) {
                self->matrix[0] = v;
            }
            vec3_cross(&self->matrix[1], &self->matrix[2], self->matrix);
            vec_set_length(&self->matrix[1], &self->matrix[1], 1.0f);
            vec3_cross(self->matrix, &self->matrix[1], &self->matrix[2]);
            vec_set_length(self->matrix, self->matrix, 1.0f);
            pvars->scale2 = self->scale;
            moby_play_sound(6, 0, self);
        }
        walker_frame_move_to(self, &self->position);
        self->scale = fmin2_0039D530(pvars->scale2 * (f32)self->state_time / 25.0f, pvars->scale2);
        if (self->anim_flags & 2) {
            moby_set_state(self, 3, -1);
            if (self->cur_seq != 1) {
                moby_anim_blend(self, 1, 0, 8);
            }
            self->scale = pvars->scale2;
        }
        break;
    case 3:
        if (moby_state_entered(self) != 0) {
            if (self->prev_seq != 1 && self->cur_seq != 1) {
                moby_anim_blend(self, 1, 0, 8);
            }
        }
        walker_frame_move_to(self, &self->position);
        if (pvars->target_valid == 1 && (rand_below(0x32) == 0 || self->state_time > 0x32)) {
            moby_set_state(self, 6, -1);
            break;
        }
        if (pvars->unk_1D0 != 0 && (rand_below(0x19) == 0 || self->state_time > 0x19)) {
            moby_set_state(self, 5, -1);
            pvars->unk_1D0 = 0;
        }
        break;
    case 4:
        if (moby_state_entered(self) != 0) {
            f32 wander_angle, wander_radius;
            if (self->prev_seq != 0 && self->cur_seq != 0) {
                moby_anim_blend(self, 0, 0, 8);
            }
            wander_angle = rand_angle();
            wander_radius = rand_range(4.0f, 8.0f);
            qzero(&pvars->unk_1B0);
            pvars->unk_1B0 = fast_cos(wander_angle) * wander_radius;
            pvars->unk_1B4 = fast_sin(wander_angle) * wander_radius;
            vec_add_ab(&pvars->unk_1B0, &pvars->unk_1B0, &pvars->unk_1A0);
            walker_set_params(self, amoeboid_medium_walk_accel * 0.5f * 0.00040000002f, amoeboid_medium_walk_speed * 0.5f * 0.020000001f,
                              0.010053097f, 0.25132743f);
        }
        vec_set_length(&a, self->matrix, 3.0f);
        vec_add_ba(&v, &self->position, &a);
        walker_frame_move_to(self, &v);
        heading = fast_atan2(pvars->unk_1B0 - self->position.x, pvars->unk_1B4 - self->position.y);
        if (angle_between(self->rotation.z, heading) > 0.17453292f) {
            vec_rotate_axis(self->matrix, self->matrix, &self->matrix[2], 0.09075713f);
            vec_rotate_axis(&self->matrix[1], &self->matrix[1], &self->matrix[2], 0.09075713f);
            self->rotation.z = fast_atan2(self->matrix[0].x, self->matrix[0].y);
        }
        if (vec_distance_xy(&self->position, &pvars->unk_1B0) < 0.75f) {
            moby_set_state(self, 4, -1);
        }
        if (pvars->target_valid == 1 || FRAMES(amoeboid_medium_wander_time_limit) < self->state_time) {
            moby_set_state(self, 3, -1);
        }
        break;
    case 5:
        if (moby_state_entered(self) != 0) {
            if (self->prev_seq != 1 && self->cur_seq != 1) {
                moby_anim_blend(self, 1, 0, 8);
            }
        }
        walker_frame_move_to(self, &self->position);
        if (pvars->target_valid == 1) {
            moby_set_state(self, 6, -1);
            break;
        }
        if (FRAMES(amoeboid_medium_alert_pause_time) < self->state_time && rand_below(0x53) == 0) {
            moby_set_state(self, 3, -1);
        }
        break;
    case 6:
        if (moby_state_entered(self) != 0) {
            if (self->cur_seq != 0) {
                moby_anim_blend(self, 0, 0, 8);
            }
            self->class_byte = 0;
            walker_set_params(self, amoeboid_medium_walk_accel * 0.00040000002f, amoeboid_medium_walk_speed * 0.020000001f, 0.010053097f,
                              0.25132743f);
        }
        if (self->class_byte == 0) {
            walker_frame_move_to(self, &pvars->unk_130[48]);
            self->rotation.z = fast_atan2(self->matrix[0].x, self->matrix[0].y);
            if (rand_below(FRAMES(amoeboid_medium_lunge_give_up_odds)) == 0) {
                moby_set_state(self, 7, -1);
            }
            vec_sub_ba(&v, &pvars->unk_130[48], &self->position);
            vec_set_length(&v, &v, 1.0f);
            facing_dot = vec3_dot(&v, self->matrix);
            if (vec_distance_xy(&self->position, &pvars->unk_130[48]) < amoeboid_medium_lunge_range && amoeboid_medium_lunge_min_facing < facing_dot) {
                self->class_byte = 1;
                if (self->cur_seq != 4) {
                    moby_anim_blend(self, 4, 0, 8);
                }
                walker_set_params(self, amoeboid_medium_lunge_accel * 0.00040000002f, amoeboid_medium_lunge_speed * 0.020000001f,
                                  0.010053097f, 0.25132743f);
            }
        } else if (self->class_byte == 1) {
            if (moby_anim_frame_number(self) > 11.0f && moby_anim_frame_number(self) < 18.0f && self->prev_seq == 4 &&
                vec_distance_xy(&self->position, &pvars->unk_130[48]) > 1.75f) {
                saved_a4 = pvars->stop_distance;
                FLD(pvars, s32, 0xA4) = 0;
                for (step = 0; step < amoeboid_medium_lunge_substeps; step++) {
                    vec_sub_ba(&v, &pvars->unk_130[48], &self->position);
                    vec_scale(&v, &v, 1.0f / (f32)amoeboid_medium_lunge_substeps);
                    vec_add_ba(&a, &self->position, &v);
                    walker_frame_move_to(self, &a);
                    pvars->last_frame = level_frame_count - 1;
                }
                pvars->stop_distance = saved_a4;
                {
                    struct Hero *hero_data = &hero;
                    ball_damage_pushed_at_joint(self, 0, 1.1f, pvars->target_moby == hero_data->body_moby ? 1 : 0x10001, 7.0f, 1.5f, 0, 1, 0);
                }
            }
            if (self->anim_flags & 2) {
                if (D_001A73E8[0] == self) {
                    moby_set_state(self, 7, -1);
                } else {
                    moby_set_state(self, 6, -1);
                }
            }
        }
        if (pvars->target_valid != 1) {
            moby_set_state(self, 4, -1);
        }
        break;
    case 7:
        if (moby_state_entered(self) != 0 && self->cur_seq != 3) {
            moby_anim_blend(self, 3, 0, 5);
        }
        walker_frame_move_to(self, &self->position);
        if (self->anim_flags & 2) {
            moby_set_state(self, self->prev_state, -1);
        }
        break;
    case 8:
        if (moby_state_entered(self) != 0) {
            if (self->cur_seq != 3) {
                moby_anim_blend(self, 3, 0, 2);
            }
            walker_set_params(self, amoeboid_medium_knockback_accel * 0.00040000002f, amoeboid_medium_knockback_speed * 0.020000001f, 0.010053097f,
                              0.25132743f);
            pvars->walker_flags |= 0x10;
            self->anim_speed = amoeboid_medium_knockback_anim_speed;
            v = *(vu0_v4 *)&self->matrix[2];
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
                vec_add_ba(&a, &a, &self->position);
                vec_jitter(&a, amoeboid_medium_spray_position_jitter);
                vec_jitter(&c, amoeboid_medium_spray_velocity_jitter * 0.020000001f);
                start_color = colour_lerp(rand_range(0.0f, 1.0f), amoeboid_medium_spray_start_color_a, amoeboid_medium_spray_start_color_b);
                end_color = colour_lerp(rand_range(0.0f, 1.0f), amoeboid_medium_spray_end_color_a, amoeboid_medium_spray_end_color_b);
                lifetime = rand_range((f32)amoeboid_medium_spray_fade_out_min, (f32)amoeboid_medium_spray_fade_out_max);
                particle_spawn_three_phase(&a, &b, &c, start_color, end_color, FRAMES(amoeboid_medium_spray_fade_in_time), FRAMES(amoeboid_medium_spray_blend_time),
                                  (s32)((lifetime * 5.0f + 2.0f) / 6.0f), -1);
            }
        }
        vec_set_length(&a, self->matrix, -3.0f);
        vec_add_ba(&v, &self->position, &a);
        walker_frame_move_to(self, &v);
        vec_set_length(&b, &self->matrix[2], amoeboid_medium_knockback_probe_height);
        vec_add_ab(&b, &b, &self->position);
        if (coll_sphere_push(&b, 0, self, amoeboid_medium_knockback_probe_radius) != 0) {
            pvars->walker_flags &= ~0x10;
            ball_damage_pushed(self, &b, 0x10000, 0, 1, 0, amoeboid_medium_knockback_probe_radius, 5.0f, 1.0f);
            if (pvars->health < 0.0f) {
                moby_set_state(self, 9, -1);
            } else if (coll_hit_moby[0] == 0) {
                moby_set_state(self, 6, -1);
            }
        }
        if ((self->anim_flags & 2) ||
            (self->state_time > 2 && rand_below((s32)((60.0f / amoeboid_medium_knockback_anim_speed * 5.0f + 2.0f) / 6.0f)) == 0)) {
            pvars->walker_flags &= ~0x10;
            if (pvars->health < 0.0f) {
                moby_set_state(self, 9, -1);
            } else {
                moby_set_state(self, 6, -1);
            }
        }
        break;
    case 9:
        amoeboid_medium_split(self);
        v = *(vu0_v4 *)&self->matrix[2];
        for (i = 0; i < amoeboid_medium_splash_count; i++) {
            vec_set_length(&a, &v, rand_range(amoeboid_medium_splash_speed_min, amoeboid_medium_splash_speed_max) * 0.020000001f);
            vec_jitter(&a, amoeboid_medium_splash_velocity_jitter * 0.020000001f);
            vec_set_length(&b, &v, amoeboid_medium_splash_height);
            vec_add_ab(&b, &b, &self->position);
            vec_jitter(&b, amoeboid_medium_splash_position_jitter);
            splash_size = rand_range(amoeboid_medium_splash_size_min, amoeboid_medium_splash_size_max) * 210000.0f;
            particle_spawn_cold_splash(&b, &a, amoeboid_medium_splash_start_color, amoeboid_medium_splash_end_color, FRAMES(rand_int(0x78, 0xF0)), 0, splash_size);
        }
        for (j = 0; j < amoeboid_medium_burst_puff_count; j++) {
            f32 angle, speed, rise;
            a = *(vu0_v4 *)&self->position;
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
extern s32 amoeboid_medium_init(void *);
extern u8 *damage_queue_get(void *, s32, s32);
extern s32 timer_tick_short(void *);
extern u8 moby_weapon_item(void *);
extern void moby_group_flag_same_class(void *);
extern s32 enemy_infection_update(void *, void *, s32);
extern void moby_colour_pulse_update(void *, void *);
extern void moby_hit_flash_start_front(void *, void *);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
/* Hit and infection handling for the medium amoeboid: a hit takes its damage from the health at
   pvars +0x30, flashes the moby and knocks it back (state 8); a hit on itself, or running out of
   health, bursts it (state 9). Returns 1 if the caller should stop: the moby was removed or
   split here, or pvars +0x3E is 2. */
s32 amoeboid_medium_take_hit(struct Moby *moby) {
    struct AmoeboidMediumTakeHitVars *pvars = moby->pvar;
    struct AmoeboidMediumTakeHitAttack *attack;
    s32 state;
    vu0_v4 knock_dir;
    if (moby->state == 0) {
        if (amoeboid_medium_init(moby) != 0) return 1;
    }
    if (moby->position.z < pvars->unk_1A8 - 200.0f) {
        moby_remove(moby);
        return 1;
    }
    moby_colour_pulse_update(moby, &pvars->unk_60[288]);
    attack = damage_queue_get(moby, 0x10000, 0);
    if (timer_tick_short(&pvars->hit_delay) == 0) attack = 0;
    if (attack != 0) {
        pvars->health -= attack->unk_2C;
        if (attack->moby != moby) goto chase;
    } else {
        if (!(pvars->health <= 0.0f)) goto done;
        if (moby->state == 8) goto done;
        if (moby->state == 9) goto done;
    }
    moby_set_state(moby, 9, -1);
    goto hit;
chase:
            pvars->weapon = moby_weapon_item(attack->moby);
            vec_set_length(&knock_dir, &attack->unk_00[16], -1.0f);
            if (abs_asm(vec3_dot(&knock_dir, &moby->matrix[2]) < 0.9f)) moby->matrix[0] = knock_dir;
            vec3_cross(&moby->matrix[1], &moby->matrix[2], moby->matrix);
            vec_set_length(&moby->matrix[1], &moby->matrix[1], 1.0f);
            vec3_cross(moby->matrix, &moby->matrix[1], &moby->matrix[2]);
            vec_set_length(moby->matrix, moby->matrix, 1.0f);
            pvars->hit_delay = 0x11;
            moby_hit_flash_start_front(moby, &pvars->unk_60[288]);
            moby_set_state(moby, 8, -1);
hit:
    moby_group_flag_same_class(moby);
done:
    moby->hit = 0xFF;
    enemy_infection_update(moby, &pvars->health, 0);
    if (pvars->swallowed != 0) {
        amoeboid_medium_split(moby);
        return 1;
    }
    if (pvars->life_state == 2) return 1;
    if (pvars->infected != 0) {
        enemy_roster_add(moby, 5);
        state = moby->state;
        if ((u32)(state - 3) < 2 || state == 1) {
            enemy_find_target(moby, pvars->zone, 0, 0, 0, 0, 3, 0, 0, 0, pvars->scale, 10.0f, 1.0f);
        } else {
            enemy_find_target(moby, pvars->zone2, 0, 0, 0, 0, 3, 0, 0, 0, pvars->scale2, 10.0f, 1.0f);
        }
    } else {
        enemy_roster_add(moby, 3);
        state = moby->state;
        if ((u32)(state - 3) < 2 || state == 1) {
            enemy_find_target(moby, pvars->zone, 0, 0, 0, 0, 1, 0, 0, 0, pvars->scale, 10.0f, 1.0f);
        } else {
            enemy_find_target(moby, pvars->zone2, 0, 0, 0, 0, 1, 0, 0, 0, pvars->scale2, 10.0f, 1.0f);
        }
    }
    return 0;
}
/* localdecomp:end func_L28_0039E820 */

/* localdecomp:start func_L28_0039EBC8 */
/* stores to 0x34 and 0xB8 go through a struct so sched1 sees them as not aliasing the $gp scalars */

extern u8 D_L28_001DDF30;
__asm__(".extern D_L28_001DDF00, 4");
__asm__(".extern D_L28_001DDF04, 4");
__asm__(".extern D_L28_001DDF30, 1");
extern void moby_sounds_stop(void *, s32);
extern void refresh_moby_spatial_bounds_from_basis(void *);
/* Sets up a medium amoeboid: saves its home position, movement and collision settings and 10
   health (unless already set), and starts it idle (state 3), or hidden and dormant (state 1) if
   it is waiting on linked mobys. Returns 0. */
s32 amoeboid_medium_init(void *self) {
    struct Moby *moby = self;
    f32 walk_accel, walk_speed;
    struct AmoeboidMediumVars2 *pvars = moby->pvar;
    pvars->position = moby->position;
    if ((s16)moby->uid == 0) {
        pvars->linked_index = -1;
        pvars->unk_1C8 = -1;
    }
    moby->opacity = 0x70;
    moby->mode_flags |= 0x2100;
    moby->parent = 0;
    walk_accel = amoeboid_medium_walk_accel * 0.00040000002f;
    walk_speed = amoeboid_medium_walk_speed * 0.020000001f;
    pvars->walker.flags |= 5;
    pvars->walker.step_up = 2.0f;
    pvars->walker.radius = 0.75f;
    pvars->walker.clearance = 0.15000001f;
    pvars->walker.step_down = 2.0f;
    pvars->walker.max_slope = 12.566371f;
    pvars->walker.turn_limit = 0.34906584f;
    pvars->walker.gravity = 0.00392f;
    walker_set_params(moby, walk_accel, walk_speed, 0.010053097f, 0.25132743f);
    pvars->damage.look_distance = 0x14;
    pvars->damage.look_height = 0xE;
    if (pvars->damage.max_health == 0) {
        pvars->damage.max_health = 10;
        pvars->damage.health = 10.0f;
    }
    pvars->damage.aim_height = 0.25f;
    pvars->damage.hit_sound = D_L28_001DDF30;
    pvars->damage.riftable = 1;
    pvars->damage.life_state = 1;
    pvars->damage.suckable = 0;
    moby_set_state(moby, 3, -1);
    if (moby->cur_seq != 1) moby_anim_blend(moby, 1, 0, 0);
    if (pvars->linked_index != -1 || *(unsigned long *)&pvars->unk_1C8 != 0xFFFFFFFFUL) {
        moby_set_state(moby, 1, -1);
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby->collision = 0;
        moby_sounds_stop(moby, 1);
    }
    refresh_moby_spatial_bounds_from_basis(moby);
    return 0;
}
/* localdecomp:end func_L28_0039EBC8 */

/* localdecomp:start func_L28_0039EDB8 */
extern struct Moby *moby_spawn(s32, s32);
extern void moby_follow_parent(struct Moby *, u8 *);
extern void moby_lights_from_hero(struct Moby *);
extern s32 amoeboid_small_init(void *);
extern void moby_killed(struct Moby *, s32, s32);
/* Spawns one small amoeboid from a splitting one, offset `side` units sideways and a little
   upward, with the parent's orientation and target settings, and initializes it. */
static __inline__ void spawn_0039EDB8(struct Moby *self, struct Spawn0039EDB8Vars *pvars, f32 side) {
    vu0_v4 side_offset, up_offset;
    struct Moby *piece;
    struct Spawn0039EDB8PiecePvars *piece_pvars;
    piece = moby_spawn(0x1B5D, 0x200);
    if (piece != 0) {
        moby_follow_parent(piece, self);
        piece->mode_flags |= 0x20;
        moby_lights_from_hero(piece);
        piece_pvars = piece->pvar;
        piece_pvars->unk_180 = pvars->unk_190;
        piece_pvars->unk_188 = pvars->unk_198;
        piece_pvars->unk_18C = pvars->unk_19C;
        piece_pvars->unk_184 = pvars->unk_194;
        piece_pvars->unk_1C = piece_pvars->unk_70;
        piece_pvars->unk_0C = piece_pvars->unk_160;
        piece_pvars->unk_00 = piece_pvars->unk_30;
        piece_pvars->unk_36 = 0x1E;
        piece_pvars->unk_1BC = 2;
        vec_set_length(&side_offset, &self->matrix[1], side);
        vec_add_ab(&piece->position, &side_offset, &self->position);
        vec_set_length(&up_offset, &self->matrix[2], 0.6f);
        vec_add_ab(&piece->position, &up_offset, &piece->position);
        piece->matrix[0] = self->matrix[0];
        piece->matrix[1] = self->matrix[1];
        piece->matrix[2] = self->matrix[2];
        piece->xp = 0x14;
        amoeboid_small_init(piece);
    }
}
/* Death of a medium amoeboid: plays two sounds, spawns two small ones to its left and right,
   records the kill and clears flag 0x20. */
void amoeboid_medium_split(struct Moby *self) {
    u8 *pvars = self->pvar;
    moby_play_sound(0, 0, self);
    moby_play_sound(1, 0, self);
    spawn_0039EDB8(self, pvars, 0.5f);
    spawn_0039EDB8(self, pvars, -0.5f);
    moby_killed(self, 0, 3);
    self->mode_flags &= 0xFFDF;
}
/* localdecomp:end func_L28_0039EDB8 */

/* localdecomp:start func_L28_0039F010 */
extern u8 camera_position[];
extern void draw_callback2_add(void *, void *);
extern void splitter_medium_glows_draw(void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern f32 angle_add(f32, f32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x1DC];
    /* 0x1DC */ f32 pulse_phase;
} AmoeboidMediumUpdatePvars;

/*
 * Per-frame upkeep of the medium amoeboid: counts frames in the state, probes the ground when
 * visible and within 32 units of the point at `camera_position` (probably the camera), queues its
 * extra draw callback unless dormant, and pulses its color.
 */
void amoeboid_medium_tick(struct Moby *moby) {
    AmoeboidMediumUpdatePvars *pvars = moby->pvar;
    f32 pulse_phase;
    if (moby->state_time <= 0xFFFE) moby->state_time = moby->state_time + 1;
    if (moby->in_view != 0) {
        if (vec_distance_squared(camera_position, &moby->position) < 1024.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 0x1E;
        }
    }
    if (moby->state != 1 && moby->in_view != 0) draw_callback2_add(splitter_medium_glows_draw, moby);
    pulse_phase = angle_add(pvars->pulse_phase, 0.15358898f);
    pvars->pulse_phase = pulse_phase;
    moby->glow_color = colour_lerp((fast_sin(pulse_phase) + 1.0f) * 0.5f, 0x8000A0A0, 0x80005050);
}
/* localdecomp:end func_L28_0039F010 */
