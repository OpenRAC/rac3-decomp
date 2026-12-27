#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_28.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_28.h"
#include "names/levels/shared.h"
#include "names/variants/levels/28_aquatos_sewers/gameplay/amoeboid_small_update.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/aquatos_sewers_records.h"
#include "structs/aquatos_records.h"

/* KEPT: these accesses go through a type of their own; the named field moves instructions. */
#define FLD(base, T, off) (((struct { u8 pad[off]; T v; } *)(base))->v)


/* localdecomp:start func_L28_0039B910 */
extern u8 story_flags[];
extern s16 D_001A4DC0[];
extern s32 level_frame_count;
extern s32 help_record_97_flags[];
extern s32 level_current;
__asm__(".extern D_001D545C_0039B910, 16");
extern void hero_teleport(void *, void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void help_show(s32, s32);
/* Once, while the byte +0x73 of `story_flags` is clear, moves the hero to a fixed position in this
   level and sets the moby to state 1. In state 1, after the level's frame counter passes 15000,
   asks for help message 0xC9E unless this level's bit in `help_record_97_flags` is set. */
void aquatos_sewers_arrival_update(struct Moby *moby) {
    u8 *level_flags = story_flags;
    f32 position[4];
    f32 angles[4];
    s32 level_bit, shown_bits;
    if (level_flags[0x73] == 0) {
        if (moby->state == 0) {
            moby->update_dist = 0xFF;
            position[0] = 474.54998779f;
            position[1] = 445.32998657f;
            position[2] = 972.21997070f;
            /* Only the third angle is set; the other two are left as they were on the stack. */
            angles[2] = -3.11999988f;
            hero_teleport(position, angles, 0, 1);
            level_flags[0x73] = 1;
            D_001A4DC0[0] = 200;
            moby_set_state(moby, 1, -1);
        }
    }
    if (moby->state == 1) {
        if (level_frame_count > 0x3A98) {
            shown_bits = help_record_97_flags[0];
            level_bit = 1 << level_current;
            if ((shown_bits & level_bit) == 0) {
                help_show(0xC9E, 0x61);
            }
        }
    }
}
/* localdecomp:end func_L28_0039B910 */

/* localdecomp:start func_L28_0039BA28 */
extern f32 amoeboid_small_walk_speed;
__asm__(".extern D_L28_001DDDC0, 4");
extern f32 amoeboid_small_walk_accel;
__asm__(".extern D_L28_001DDDC4, 4");
extern f32 amoeboid_small_lunge_range;
__asm__(".extern D_L28_001DDDC8, 4");
extern f32 amoeboid_small_lunge_min_facing;
__asm__(".extern D_L28_001DDDCC, 4");
extern f32 amoeboid_small_lunge_speed;
__asm__(".extern D_L28_001DDDD0, 4");
extern f32 amoeboid_small_lunge_accel;
__asm__(".extern D_L28_001DDDD4, 4");
extern s32 amoeboid_small_lunge_substeps;
__asm__(".extern D_L28_001DDDD8, 4");
extern f32 amoeboid_small_knockback_anim_speed;
__asm__(".extern D_L28_001DDDDC, 4");
extern f32 amoeboid_small_knockback_speed;
__asm__(".extern D_L28_001DDDE0, 4");
extern f32 amoeboid_small_knockback_accel;
__asm__(".extern D_L28_001DDDE4, 4");
extern f32 amoeboid_small_knockback_probe_radius;
__asm__(".extern D_L28_001DDDE8, 4");
extern f32 amoeboid_small_knockback_probe_height;
__asm__(".extern D_L28_001DDDEC, 4");
extern s32 amoeboid_small_wander_time_limit;
__asm__(".extern D_L28_001DDDF4, 4");
extern s32 amoeboid_small_alert_pause_time;
__asm__(".extern D_L28_001DDDF8, 4");
extern s32 amoeboid_small_lunge_give_up_odds;
__asm__(".extern D_L28_001DDDFC, 4");
extern s32 amoeboid_small_spray_count;
__asm__(".extern D_L28_001DDE00, 4");
extern f32 amoeboid_small_spray_height;
__asm__(".extern D_L28_001DDE04, 4");
extern f32 amoeboid_small_spray_position_jitter;
__asm__(".extern D_L28_001DDE08, 4");
extern f32 amoeboid_small_spray_velocity_jitter;
__asm__(".extern D_L28_001DDE0C, 4");
extern f32 amoeboid_small_spray_speed_min;
__asm__(".extern D_L28_001DDE10, 4");
extern f32 amoeboid_small_spray_speed_max;
__asm__(".extern D_L28_001DDE14, 4");
extern f32 amoeboid_small_spray_rise_min;
__asm__(".extern D_L28_001DDE18, 4");
extern f32 amoeboid_small_spray_rise_max;
__asm__(".extern D_L28_001DDE1C, 4");
extern f32 amoeboid_small_spray_gravity;
__asm__(".extern D_L28_001DDE20, 4");
extern f32 amoeboid_small_spray_start_size;
__asm__(".extern D_L28_001DDE24, 4");
extern f32 amoeboid_small_spray_end_size;
__asm__(".extern D_L28_001DDE28, 4");
extern s32 amoeboid_small_spray_start_color_a;
__asm__(".extern D_L28_001DDE2C, 4");
extern s32 amoeboid_small_spray_end_color_a;
__asm__(".extern D_L28_001DDE30, 4");
extern s32 amoeboid_small_spray_start_color_b;
__asm__(".extern D_L28_001DDE34, 4");
extern s32 amoeboid_small_spray_end_color_b;
__asm__(".extern D_L28_001DDE38, 4");
extern s32 amoeboid_small_spray_fade_in_time;
__asm__(".extern D_L28_001DDE3C, 4");
extern s32 amoeboid_small_spray_blend_time;
__asm__(".extern D_L28_001DDE40, 4");
extern s32 amoeboid_small_spray_fade_out_min;
__asm__(".extern D_L28_001DDE44, 4");
extern s32 amoeboid_small_spray_fade_out_max;
__asm__(".extern D_L28_001DDE48, 4");
extern s32 amoeboid_small_burst_puff_count;
__asm__(".extern D_L28_001DDE4C, 4");
extern s32 amoeboid_small_burst_puff_particles;
__asm__(".extern D_L28_001DDE50, 4");
extern f32 amoeboid_small_burst_puff_spread;
__asm__(".extern D_L28_001DDE54, 4");
extern f32 amoeboid_small_burst_position_jitter;
__asm__(".extern D_L28_001DDE58, 4");
extern f32 amoeboid_small_burst_velocity_jitter;
__asm__(".extern D_L28_001DDE5C, 4");
extern f32 amoeboid_small_burst_speed_min;
__asm__(".extern D_L28_001DDE60, 4");
extern f32 amoeboid_small_burst_speed_max;
__asm__(".extern D_L28_001DDE64, 4");
extern f32 amoeboid_small_burst_rise_min;
__asm__(".extern D_L28_001DDE68, 4");
extern f32 amoeboid_small_burst_rise_max;
__asm__(".extern D_L28_001DDE6C, 4");
extern f32 amoeboid_small_burst_gravity;
__asm__(".extern D_L28_001DDE70, 4");
extern f32 amoeboid_small_burst_start_size;
__asm__(".extern D_L28_001DDE74, 4");
extern f32 amoeboid_small_burst_end_size;
__asm__(".extern D_L28_001DDE78, 4");
extern s32 amoeboid_small_burst_start_color_a;
__asm__(".extern D_L28_001DDE7C, 4");
extern s32 amoeboid_small_burst_end_color_a;
__asm__(".extern D_L28_001DDE80, 4");
extern s32 amoeboid_small_burst_start_color_b;
__asm__(".extern D_L28_001DDE84, 4");
extern s32 amoeboid_small_burst_end_color_b;
__asm__(".extern D_L28_001DDE88, 4");
extern s32 amoeboid_small_burst_fade_in_time;
__asm__(".extern D_L28_001DDE8C, 4");
extern s32 amoeboid_small_burst_blend_time;
__asm__(".extern D_L28_001DDE90, 4");
extern s32 amoeboid_small_burst_fade_out_time;
__asm__(".extern D_L28_001DDE94, 4");
extern s32 amoeboid_small_splash_count;
__asm__(".extern D_L28_001DDE98, 4");
extern f32 amoeboid_small_splash_height;
__asm__(".extern D_L28_001DDE9C, 4");
extern s32 amoeboid_small_splash_start_color;
__asm__(".extern D_L28_001DDEA0, 4");
extern s32 amoeboid_small_splash_end_color;
__asm__(".extern D_L28_001DDEA4, 4");
extern f32 amoeboid_small_splash_speed_min;
__asm__(".extern D_L28_001DDEA8, 4");
extern f32 amoeboid_small_splash_speed_max;
__asm__(".extern D_L28_001DDEAC, 4");
extern f32 amoeboid_small_splash_size_min;
__asm__(".extern D_L28_001DDEB0, 4");
extern f32 amoeboid_small_splash_size_max;
__asm__(".extern D_L28_001DDEB4, 4");
extern f32 amoeboid_small_splash_position_jitter;
__asm__(".extern D_L28_001DDEB8, 4");
extern f32 amoeboid_small_splash_velocity_jitter;
__asm__(".extern D_L28_001DDEBC, 4");


extern u8 *moby_table_base_aquatos_sewers;
__asm__(".extern D_L28_001DEC9C, 16");
extern u8 *D_001A73E8[];
extern struct Hero hero;

extern s32 amoeboid_small_take_hit(struct Moby *);
extern void splitter_small_die(void *);
extern void amoeboid_small_tick(struct Moby *);
extern void moby_remove(void *);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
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
static inline f32 fmin_0039BA28(f32 a, f32 b) {
    if (a < b) return a;
    return b;
}
/* Returns the smaller of two floats. */
static inline f32 fmin2_0039BA28(f32 a, f32 b) {
    return a < b ? a : b;
}
#define FRAMES(x) (((x) * 5 + 2) / 6)

/* Update of the small amoeboid (the enemy that splits when killed; the identification is
   probable). States: 1 dormant until its conditions are met, 2 emerging (grows to size over 25
   frames), 3 idle, 4 wandering to a random point near its home, 5 a pause after being alerted, 6
   closing on its target and attacking, 7 finishing an animation, 8 knocked back, spraying
   particles, 9 bursting. This size bursts without splitting. */
void amoeboid_small_update(struct Moby *self) {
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

    if (amoeboid_small_take_hit(self) != 0) {
        splitter_small_die(self);
        moby_remove(self);
        return;
    }

    /* a, b and c are scratch vectors; in the particle loops a is the position and b and c the
       start and end velocities. */
    switch (self->state) {
    case 1:
        if (pvars->unk_1BC == 2) {
            moby_set_state(self, 2, -1);
            break;
        }
        linked_index = FLD(pvars, s32, 0x1B0);
        if (linked_index != -1) {
            linked = moby_table_base_aquatos_sewers + (linked_index << 8);
            if (linked == 0 || linked->state == 0xFE || linked->state == 0xFD) {
                if (rand_below(0x32) == 0) {
                    moby_set_state(self, 2, -1);
                    break;
                }
            }
        } else if (pvars->moby_index != linked_index) {
            linked = moby_table_base_aquatos_sewers + (pvars->moby_index << 8);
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
            pvars->scale = self->scale;
            moby_play_sound(6, 0, self);
        }
        walker_frame_move_to(self, &self->position);
        self->scale = fmin2_0039BA28(pvars->scale * (f32)self->state_time / 25.0f, pvars->scale);
        if (self->anim_flags & 2) {
            moby_set_state(self, 3, -1);
            if (self->cur_seq != 1) {
                moby_anim_blend(self, 1, 0, 8);
            }
            self->scale = pvars->scale;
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
        if (pvars->linked_index != 0 && (rand_below(0x19) == 0 || self->state_time > 0x19)) {
            moby_set_state(self, 5, -1);
            pvars->linked_index = 0;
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
            qzero(&pvars->unk_1A0);
            pvars->unk_1A0 = fast_cos(wander_angle) * wander_radius;
            pvars->unk_1A4 = fast_sin(wander_angle) * wander_radius;
            vec_add_ab(&pvars->unk_1A0, &pvars->unk_1A0, &pvars->unk_176[26]);
            walker_set_params(self, amoeboid_small_walk_accel * 0.5f * 0.00040000002f, amoeboid_small_walk_speed * 0.5f * 0.020000001f,
                              0.010053097f, 0.25132743f);
        }
        vec_set_length(&a, self->matrix, 3.0f);
        vec_add_ba(&v, &self->position, &a);
        walker_frame_move_to(self, &v);
        heading = fast_atan2(pvars->unk_1A0 - self->position.x, pvars->unk_1A4 - self->position.y);
        if (angle_between(self->rotation.z, heading) > 0.17453292f) {
            vec_rotate_axis(self->matrix, self->matrix, &self->matrix[2], 0.09075713f);
            vec_rotate_axis(&self->matrix[1], &self->matrix[1], &self->matrix[2], 0.09075713f);
            self->rotation.z = fast_atan2(self->matrix[0].x, self->matrix[0].y);
        }
        if (vec_distance_xy(&self->position, &pvars->unk_1A0) < 0.75f) {
            moby_set_state(self, 4, -1);
        }
        if (pvars->target_valid == 1 || FRAMES(amoeboid_small_wander_time_limit) < self->state_time) {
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
        if (FRAMES(amoeboid_small_alert_pause_time) < self->state_time && rand_below(0x53) == 0) {
            moby_set_state(self, 3, -1);
        }
        break;
    case 6:
        if (moby_state_entered(self) != 0) {
            if (self->cur_seq != 0) {
                moby_anim_blend(self, 0, 0, 8);
            }
            self->class_byte = 0;
            walker_set_params(self, amoeboid_small_walk_accel * 0.00040000002f, amoeboid_small_walk_speed * 0.020000001f, 0.010053097f,
                              0.25132743f);
        }
        if (self->class_byte == 0) {
            walker_frame_move_to(self, &pvars->unk_130[48]);
            self->rotation.z = fast_atan2(self->matrix[0].x, self->matrix[0].y);
            if (rand_below(FRAMES(amoeboid_small_lunge_give_up_odds)) == 0) {
                moby_set_state(self, 7, -1);
            }
            vec_sub_ba(&v, &pvars->unk_130[48], &self->position);
            vec_set_length(&v, &v, 1.0f);
            facing_dot = vec3_dot(&v, self->matrix);
            if (vec_distance_xy(&self->position, &pvars->unk_130[48]) < amoeboid_small_lunge_range && amoeboid_small_lunge_min_facing < facing_dot) {
                self->class_byte = 1;
                if (self->cur_seq != 4) {
                    moby_anim_blend(self, 4, 0, 8);
                }
                walker_set_params(self, amoeboid_small_lunge_accel * 0.00040000002f, amoeboid_small_lunge_speed * 0.020000001f,
                                  0.010053097f, 0.25132743f);
            }
        } else if (self->class_byte == 1) {
            if (moby_anim_frame_number(self) > 11.0f && moby_anim_frame_number(self) < 18.0f && self->prev_seq == 4 &&
                vec_distance_xy(&self->position, &pvars->unk_130[48]) > 1.75f) {
                saved_a4 = pvars->stop_distance;
                FLD(pvars, s32, 0xA4) = 0;
                for (step = 0; step < amoeboid_small_lunge_substeps; step++) {
                    vec_sub_ba(&v, &pvars->unk_130[48], &self->position);
                    vec_scale(&v, &v, 1.0f / (f32)amoeboid_small_lunge_substeps);
                    vec_add_ba(&a, &self->position, &v);
                    walker_frame_move_to(self, &a);
                    pvars->last_frame = level_frame_count - 1;
                }
                pvars->stop_distance = saved_a4;
                {
                    struct Hero *hero_data = &hero;
                    ball_damage_pushed_at_joint(self, 0, 1.1f, pvars->target_moby == hero_data->body_moby ? 1 : 0x10001, 3.0f, 1.5f, 0, 1, 0);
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
            moby_anim_blend(self, 3, 7, 5);
        }
        walker_frame_move_to(self, &self->position);
        if (self->anim_flags & 2) {
            moby_set_state(self, self->prev_state, -1);
        }
        break;
    case 8:
        if (moby_state_entered(self) != 0) {
            if (self->cur_seq != 3) {
                moby_anim_blend(self, 3, 6, 2);
            }
            walker_set_params(self, amoeboid_small_knockback_accel * 0.00040000002f, amoeboid_small_knockback_speed * 0.020000001f, 0.010053097f,
                              0.25132743f);
            pvars->walker_flags |= 0x10;
            self->anim_speed = amoeboid_small_knockback_anim_speed;
            v = *(vu0_v4 *)&self->matrix[2];
            for (n8 = 0; n8 < amoeboid_small_spray_count; n8++) {
                f32 angle, speed, rise, size_scale, lifetime;
                s32 start_color, end_color;
                angle = rand_angle();
                speed = rand_range(amoeboid_small_spray_speed_min, amoeboid_small_spray_speed_max);
                rise = rand_range(amoeboid_small_spray_rise_min, amoeboid_small_spray_rise_max);
                qzero(&b);
                b.x += fast_cos(angle) * (speed * 0.020000001f);
                b.y += fast_sin(angle) * (speed * 0.020000001f);
                vec_set_length(&n, &v, rise * 0.020000001f);
                vec_add_ba(&b, &b, &n);
                c = b;
                vec_set_length(&n, &v, -(amoeboid_small_spray_gravity * 0.00040000002f) * (f32)FRAMES(amoeboid_small_spray_blend_time));
                vec_add_ab(&c, &c, &n);
                size_scale = rand_range(0.5f, 1.5f);
                b.w = size_scale * amoeboid_small_spray_start_size;
                c.w = size_scale * amoeboid_small_spray_end_size;
                vec_set_length(&a, &v, amoeboid_small_spray_height);
                vec_add_ba(&a, &a, &self->position);
                vec_jitter(&a, amoeboid_small_spray_position_jitter);
                vec_jitter(&c, amoeboid_small_spray_velocity_jitter * 0.020000001f);
                start_color = colour_lerp(rand_range(0.0f, 1.0f), amoeboid_small_spray_start_color_a, amoeboid_small_spray_start_color_b);
                end_color = colour_lerp(rand_range(0.0f, 1.0f), amoeboid_small_spray_end_color_a, amoeboid_small_spray_end_color_b);
                lifetime = rand_range((f32)amoeboid_small_spray_fade_out_min, (f32)amoeboid_small_spray_fade_out_max);
                particle_spawn_three_phase(&a, &b, &c, start_color, end_color, FRAMES(amoeboid_small_spray_fade_in_time), FRAMES(amoeboid_small_spray_blend_time),
                                  (s32)((lifetime * 5.0f + 2.0f) / 6.0f), -1);
            }
        }
        vec_set_length(&a, self->matrix, -3.0f);
        vec_add_ba(&v, &self->position, &a);
        walker_frame_move_to(self, &v);
        vec_set_length(&b, &self->matrix[2], amoeboid_small_knockback_probe_height);
        vec_add_ab(&b, &b, &self->position);
        if (coll_sphere_push(&b, 0, self, amoeboid_small_knockback_probe_radius) != 0) {
            pvars->walker_flags &= ~0x10;
            ball_damage_pushed(self, &b, 0x10000, 0, 1, 0, amoeboid_small_knockback_probe_radius, 5.0f, 1.0f);
            moby_set_state(self, 9, -1);
        }
        if ((self->anim_flags & 2) || rand_below((s32)((60.0f / amoeboid_small_knockback_anim_speed * 5.0f + 2.0f) / 6.0f)) == 0) {
            pvars->walker_flags &= ~0x10;
            moby_set_state(self, 9, -1);
        }
        break;
    case 9:
        splitter_small_die(self);
        v = *(vu0_v4 *)&self->matrix[2];
        for (i = 0; i < amoeboid_small_splash_count; i++) {
            vec_set_length(&a, &v, rand_range(amoeboid_small_splash_speed_min, amoeboid_small_splash_speed_max) * 0.020000001f);
            vec_jitter(&a, amoeboid_small_splash_velocity_jitter * 0.020000001f);
            vec_set_length(&b, &v, amoeboid_small_splash_height);
            vec_add_ab(&b, &b, &self->position);
            vec_jitter(&b, amoeboid_small_splash_position_jitter);
            splash_size = rand_range(amoeboid_small_splash_size_min, amoeboid_small_splash_size_max) * 210000.0f;
            particle_spawn_cold_splash(&b, &a, amoeboid_small_splash_start_color, amoeboid_small_splash_end_color, FRAMES(rand_int(0x78, 0xF0)), 0, splash_size);
        }
        for (j = 0; j < amoeboid_small_burst_puff_count; j++) {
            f32 angle, speed, rise;
            a = *(vu0_v4 *)&self->position;
            vec_jitter(&a, amoeboid_small_burst_puff_spread);
            angle = rand_angle();
            speed = rand_range(amoeboid_small_burst_speed_min, amoeboid_small_burst_speed_max);
            rise = rand_range(amoeboid_small_burst_rise_min, amoeboid_small_burst_rise_max);
            qzero(&b);
            b.x += fast_cos(angle) * (speed * 0.020000001f);
            b.y += fast_sin(angle) * (speed * 0.020000001f);
            b.z += rise * 0.020000001f;
            c = b;
            c.z -= amoeboid_small_burst_gravity * 0.00040000002f * (f32)FRAMES(amoeboid_small_burst_blend_time);
            for (k = 0; k < amoeboid_small_burst_puff_particles; k++) {
                f32 size_scale, lifetime;
                s32 start_color, end_color;
                size_scale = rand_range(0.5f, 1.5f);
                b.w = size_scale * amoeboid_small_burst_start_size;
                c.w = size_scale * amoeboid_small_burst_end_size;
                vec_jitter(&a, amoeboid_small_burst_position_jitter);
                vec_jitter(&c, amoeboid_small_burst_velocity_jitter * 0.020000001f);
                start_color = colour_lerp(rand_range(0.0f, 1.0f), amoeboid_small_burst_start_color_a, amoeboid_small_burst_start_color_b);
                end_color = colour_lerp(rand_range(0.0f, 1.0f), amoeboid_small_burst_end_color_a, amoeboid_small_burst_end_color_b);
                lifetime = (f32)amoeboid_small_burst_fade_out_time;
                lifetime = rand_range(lifetime * 0.5f, lifetime * 2.5f);
                particle_spawn_three_phase(&a, &b, &c, start_color, end_color, FRAMES(amoeboid_small_burst_fade_in_time), FRAMES(amoeboid_small_burst_blend_time),
                                  (s32)((lifetime * 5.0f + 2.0f) / 6.0f), -1);
            }
        }
        moby_remove(self);
        return;
    }
    amoeboid_small_tick(self);
}
/* localdecomp:end func_L28_0039BA28 */

/* localdecomp:start func_L28_0039CCD8 */
extern s32 amoeboid_small_init(void *);
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern s32 timer_tick_short(void *);
extern u8 moby_weapon_item(void *);
extern void moby_group_alert_class(void *);
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
/* Hit and infection handling for the small amoeboid: any hit knocks it back facing against the
   push (state 8), or bursts it at once (state 9) if it hit itself. Then runs the infection
   update and roster and target upkeep. Returns 1 if the caller should stop: the moby was removed
   or died here, or pvars +0x3E is 2. */
s32 amoeboid_small_take_hit(struct Moby *moby) {
    struct AmoeboidSmallTakeHitVars *pvars = moby->pvar;
    struct MobyHit *hit;
    s32 state;
    vu0_v4 knock_dir;
    if (moby->state == 0) {
        if (amoeboid_small_init(moby) != 0) return 1;
    }
    if (moby->position.z < pvars->unk_198 - 200.0f) {
        moby_remove(moby);
        return 1;
    }
    hit = damage_queue_get(moby, 0x10000, 0);
    if (timer_tick_short(&pvars->damage.hit_delay) == 0) hit = 0;
    /* With no health left and no hit, the next line reads through a null pointer. */
    if (hit != 0 || pvars->damage.health <= 0.0f) {
        if (hit->attacker == moby) {
            moby_set_state(moby, 9, -1);
        } else {
            pvars->damage.weapon = moby_weapon_item(hit->attacker);
            vec_set_length(&knock_dir, &hit->momentum, -1.0f);
            if (abs_asm(vec3_dot(&knock_dir, &moby->matrix[2]) < 0.9f)) moby->matrix[0] = knock_dir;
            vec3_cross(&moby->matrix[1], &moby->matrix[2], moby->matrix);
            vec_set_length(&moby->matrix[1], &moby->matrix[1], 1.0f);
            vec3_cross(moby->matrix, &moby->matrix[1], &moby->matrix[2]);
            vec_set_length(moby->matrix, moby->matrix, 1.0f);
            pvars->damage.hit_delay = 0x21;
            moby_set_state(moby, 8, -1);
        }
        moby_group_alert_class(moby);
    }
    moby->hit = 0xFF;
    enemy_infection_update(moby, &pvars->damage.health, 0);
    if (pvars->damage.swallowed != 0) {
        splitter_small_die(moby);
        return 1;
    }
    if (pvars->damage.life_state == 2) return 1;
    if (pvars->damage.infected != 0) {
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
/* localdecomp:end func_L28_0039CCD8 */

/* localdecomp:start func_L28_0039D038 */
/* stores to 0x34 and 0xB8 go through a struct so sched1 sees them as not aliasing the $gp scalars */

extern u8 D_L28_001DDDF0;
__asm__(".extern D_L28_001DDDC0, 4");
__asm__(".extern D_L28_001DDDC4, 4");
__asm__(".extern D_L28_001DDDF0, 1");
extern void moby_sounds_stop(void *, s32);
extern void refresh_moby_spatial_bounds_from_basis(void *);
/* Sets up a small amoeboid: saves its home position, movement and collision settings and 1
   health (unless already set), and starts it idle (state 3), or hidden and dormant (state 1) if
   it is waiting on linked mobys. Returns 0. */
s32 amoeboid_small_init(void *self) {
    struct Moby *moby = self;
    f32 walk_accel, walk_speed;
    struct AmoeboidSmallVars2 *pvars = moby->pvar;
    pvars->position = moby->position;
    if ((s16)moby->uid == 0) {
        pvars->linked_index = -1;
        pvars->unk_1B8 = -1;
    }
    moby->opacity = 0x70;
    moby->mode_flags |= 0x2100;
    moby->parent = 0;
    walk_accel = amoeboid_small_walk_accel * 0.00040000002f;
    walk_speed = amoeboid_small_walk_speed * 0.020000001f;
    pvars->walker.flags |= 5;
    pvars->walker.step_up = 0.7f;
    pvars->walker.radius = 0.4f;
    pvars->walker.clearance = 0.15000001f;
    pvars->walker.step_down = 0.7f;
    pvars->walker.max_slope = 12.566371f;
    pvars->walker.turn_limit = 0.34906584f;
    pvars->walker.gravity = 0.00392f;
    walker_set_params(moby, walk_accel, walk_speed, 0.010053097f, 0.25132743f);
    pvars->damage.look_distance = 0x14;
    pvars->damage.look_height = 0xE;
    if (pvars->damage.max_health == 0) {
        pvars->damage.max_health = 1;
        pvars->damage.health = 1.0f;
    }
    pvars->damage.aim_height = 0.25f;
    pvars->damage.hit_sound = D_L28_001DDDF0;
    pvars->damage.suckable = 1;
    pvars->damage.riftable = 1;
    pvars->damage.life_state = 1;
    moby_set_state(moby, 3, -1);
    if (moby->cur_seq != 1) moby_anim_blend(moby, 1, 0, 0);
    if (pvars->linked_index != -1 || *(unsigned long *)&pvars->unk_1B8 != 0xFFFFFFFFUL) {
        moby_set_state(moby, 1, -1);
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby->collision = 0;
        moby_sounds_stop(moby, 1);
    }
    refresh_moby_spatial_bounds_from_basis(moby);
    return 0;
}
/* localdecomp:end func_L28_0039D038 */
