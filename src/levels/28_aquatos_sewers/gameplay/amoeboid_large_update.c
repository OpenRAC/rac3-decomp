#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_28.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_28.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/aquatos_sewers_records.h"
#include "structs/aquatos_records.h"
#include "pvars/aquatos_sewers.h"

/* KEPT: these accesses go through a type of their own; the named field moves instructions. */
#define FLD(base, T, off) (((struct { u8 pad[off]; T v; } *)(base))->v)


/* localdecomp:start func_L28_0039F2C0 */
extern f32 amoeboid_large_walk_speed;
__asm__(".extern D_L28_001DE040, 4");
extern f32 amoeboid_large_walk_accel;
__asm__(".extern D_L28_001DE044, 4");
extern f32 amoeboid_large_lunge_range;
__asm__(".extern D_L28_001DE048, 4");
extern f32 amoeboid_large_lunge_min_facing;
__asm__(".extern D_L28_001DE04C, 4");
extern f32 amoeboid_large_lunge_speed;
__asm__(".extern D_L28_001DE050, 4");
extern f32 amoeboid_large_lunge_accel;
__asm__(".extern D_L28_001DE054, 4");
extern s32 amoeboid_large_lunge_substeps;
__asm__(".extern D_L28_001DE058, 4");
extern s32 amoeboid_large_wander_time_limit;
__asm__(".extern D_L28_001DE074, 4");
extern s32 amoeboid_large_alert_pause_time;
__asm__(".extern D_L28_001DE078, 4");
extern s32 amoeboid_large_lunge_give_up_odds;
__asm__(".extern D_L28_001DE07C, 4");
extern s32 amoeboid_large_spray_count;
__asm__(".extern D_L28_001DE080, 4");
extern f32 amoeboid_large_spray_height;
__asm__(".extern D_L28_001DE084, 4");
extern f32 amoeboid_large_spray_position_jitter;
__asm__(".extern D_L28_001DE088, 4");
extern f32 amoeboid_large_spray_velocity_jitter;
__asm__(".extern D_L28_001DE08C, 4");
extern f32 amoeboid_large_spray_speed_min;
__asm__(".extern D_L28_001DE090, 4");
extern f32 amoeboid_large_spray_speed_max;
__asm__(".extern D_L28_001DE094, 4");
extern f32 amoeboid_large_spray_rise_min;
__asm__(".extern D_L28_001DE098, 4");
extern f32 amoeboid_large_spray_rise_max;
__asm__(".extern D_L28_001DE09C, 4");
extern f32 amoeboid_large_spray_gravity;
__asm__(".extern D_L28_001DE0A0, 4");
extern f32 amoeboid_large_spray_start_size;
__asm__(".extern D_L28_001DE0A4, 4");
extern f32 amoeboid_large_spray_end_size;
__asm__(".extern D_L28_001DE0A8, 4");
extern s32 amoeboid_large_spray_start_color_a;
__asm__(".extern D_L28_001DE0AC, 4");
extern s32 amoeboid_large_spray_end_color_a;
__asm__(".extern D_L28_001DE0B0, 4");
extern s32 amoeboid_large_spray_start_color_b;
__asm__(".extern D_L28_001DE0B4, 4");
extern s32 amoeboid_large_spray_end_color_b;
__asm__(".extern D_L28_001DE0B8, 4");
extern s32 amoeboid_large_spray_fade_in_time;
__asm__(".extern D_L28_001DE0BC, 4");
extern s32 amoeboid_large_spray_blend_time;
__asm__(".extern D_L28_001DE0C0, 4");
extern s32 amoeboid_large_spray_fade_out_min;
__asm__(".extern D_L28_001DE0C4, 4");
extern s32 amoeboid_large_spray_fade_out_max;
__asm__(".extern D_L28_001DE0C8, 4");
extern s32 amoeboid_large_burst_puff_count;
__asm__(".extern D_L28_001DE0CC, 4");
extern s32 amoeboid_large_burst_puff_particles;
__asm__(".extern D_L28_001DE0D0, 4");
extern f32 amoeboid_large_burst_puff_spread;
__asm__(".extern D_L28_001DE0D4, 4");
extern f32 amoeboid_large_burst_position_jitter;
__asm__(".extern D_L28_001DE0D8, 4");
extern f32 amoeboid_large_burst_velocity_jitter;
__asm__(".extern D_L28_001DE0DC, 4");
extern f32 amoeboid_large_burst_speed_min;
__asm__(".extern D_L28_001DE0E0, 4");
extern f32 amoeboid_large_burst_speed_max;
__asm__(".extern D_L28_001DE0E4, 4");
extern f32 amoeboid_large_burst_rise_min;
__asm__(".extern D_L28_001DE0E8, 4");
extern f32 amoeboid_large_burst_rise_max;
__asm__(".extern D_L28_001DE0EC, 4");
extern f32 amoeboid_large_burst_gravity;
__asm__(".extern D_L28_001DE0F0, 4");
extern f32 amoeboid_large_burst_start_size;
__asm__(".extern D_L28_001DE0F4, 4");
extern f32 amoeboid_large_burst_end_size;
__asm__(".extern D_L28_001DE0F8, 4");
extern s32 amoeboid_large_burst_start_color_a;
__asm__(".extern D_L28_001DE0FC, 4");
extern s32 amoeboid_large_burst_end_color_a;
__asm__(".extern D_L28_001DE100, 4");
extern s32 amoeboid_large_burst_start_color_b;
__asm__(".extern D_L28_001DE104, 4");
extern s32 amoeboid_large_burst_end_color_b;
__asm__(".extern D_L28_001DE108, 4");
extern s32 amoeboid_large_burst_fade_in_time;
__asm__(".extern D_L28_001DE10C, 4");
extern s32 amoeboid_large_burst_blend_time;
__asm__(".extern D_L28_001DE110, 4");
extern s32 amoeboid_large_burst_fade_out_time;
__asm__(".extern D_L28_001DE114, 4");
extern s32 amoeboid_large_splash_count;
__asm__(".extern D_L28_001DE118, 4");
extern f32 amoeboid_large_splash_height;
__asm__(".extern D_L28_001DE11C, 4");
extern s32 amoeboid_large_splash_start_color;
__asm__(".extern D_L28_001DE120, 4");
extern s32 amoeboid_large_splash_end_color;
__asm__(".extern D_L28_001DE124, 4");
extern f32 amoeboid_large_splash_speed_min;
__asm__(".extern D_L28_001DE128, 4");
extern f32 amoeboid_large_splash_speed_max;
__asm__(".extern D_L28_001DE12C, 4");
extern f32 amoeboid_large_splash_size_min;
__asm__(".extern D_L28_001DE130, 4");
extern f32 amoeboid_large_splash_size_max;
__asm__(".extern D_L28_001DE134, 4");
extern f32 amoeboid_large_splash_position_jitter;
__asm__(".extern D_L28_001DE138, 4");
extern f32 amoeboid_large_splash_velocity_jitter;
__asm__(".extern D_L28_001DE13C, 4");


extern u8 *moby_table_base_aquatos_sewers;
__asm__(".extern D_L28_001DEC9C, 16");
extern s32 level_frame_count;
extern u8 *D_001A73E8[];
extern struct Hero hero;

extern s32 amoeboid_large_take_hit(struct Moby *);
extern void amoeboid_large_split(struct Moby *);
extern void amoeboid_large_tick(struct Moby *);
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
extern s32 enemy_knockback_update(void *, void *);
extern void moby_sounds_stop(void *, s32);
extern void vec_jitter(void *, f32);
extern s32 colour_lerp(f32, u32, u32);
extern void particle_spawn_cold_splash(void *, void *, s32, s32, s16, u8, f32);
extern s32 particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);

/* Returns the smaller of two floats. */
static inline f32 fmin_0039F2C0(f32 a, f32 b) {
    if (a < b) return a;
    return b;
}
/* Returns the smaller of two floats. */
static inline f32 fmin2_0039F2C0(f32 a, f32 b) {
    return a < b ? a : b;
}
#define FRAMES(x) (((x) * 5 + 2) / 6)

#define BURST_0039F2C0(Pv, Pa, Pb, Pc, Pn)                                                              \
    (Pv) = ((struct Moby *)self)->matrix[2];                                                          \
    for (n8 = 0; n8 < D_L28_001DE080; n8++) {                                                           \
        f32 ang, r, z, s, g;                                                                            \
        s32 c1, c2;                                                                                     \
        ang = func_00382538();                                                                          \
        r = func_003824E0(D_L28_001DE090, D_L28_001DE094);                                              \
        z = func_003824E0(D_L28_001DE098, D_L28_001DE09C);                                              \
        qzero(&(Pb));                                                                                   \
        (Pb).x += func_0038D098(ang) * (r * 0.020000001f);                                              \
        (Pb).y += func_0038D0B0(ang) * (r * 0.020000001f);                                              \
        func_0038CF68(&(Pn), &(Pv), z * 0.020000001f);                                                  \
        vec_add_ba(&(Pb), &(Pb), &(Pn));                                                                \
        (Pc) = (Pb);                                                                                    \
        func_0038CF68(&(Pn), &(Pv), -(D_L28_001DE0A0 * 0.00040000002f) * (f32)FRAMES(D_L28_001DE0C0));  \
        vec_add_ab(&(Pc), &(Pc), &(Pn));                                                                \
        s = func_003824E0(0.5f, 1.5f);                                                                  \
        (Pb).w = s * D_L28_001DE0A4;                                                                    \
        (Pc).w = s * D_L28_001DE0A8;                                                                    \
        func_0038CF68(&(Pa), &(Pv), D_L28_001DE084);                                                    \
        vec_add_ba(&(Pa), &(Pa), self + 0x10);                                                          \
        func_003C4C18(&(Pa), D_L28_001DE088);                                                           \
        func_003C4C18(&(Pc), D_L28_001DE08C * 0.020000001f);                                            \
        c1 = func_0038DBD8(func_003824E0(0.0f, 1.0f), D_L28_001DE0AC, D_L28_001DE0B4);                  \
        c2 = func_0038DBD8(func_003824E0(0.0f, 1.0f), D_L28_001DE0B0, D_L28_001DE0B8);                  \
        g = func_003824E0((f32)D_L28_001DE0C4, (f32)D_L28_001DE0C8);                                    \
        func_L01_00463378(&(Pa), &(Pb), &(Pc), c1, c2, FRAMES(D_L28_001DE0BC), FRAMES(D_L28_001DE0C0),  \
                          (s32)((g * 5.0f + 2.0f) / 6.0f), -1);                                         \
    }

/* Update of the large amoeboid (the enemy that splits when killed; the identification is
   probable). States: 1 dormant until its conditions are met, 2 emerging (grows to size over 25
   frames), 3 idle, 4 wandering to a random point near its home, 5 a pause after being alerted, 6
   closing on its target and attacking, 7 finishing an animation, 8 knocked back, spraying
   particles, 9 bursting. On bursting it splits into two medium ones. Knocked back onto a steep
   surface it sprays particles, hides and goes back to state 2. */
void amoeboid_large_update(u8 *self) {
    vu0_v4 v;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    vu0_v4 n;
    vu0_v4 burst_temp;
    struct HeroTransitionsAquatosRec *pvars = ((struct AmoeboidLargeSelf *)self)->pvars;
    struct Moby *linked;
    s32 linked_index;
    s32 i, j, k, step, knockback_flags;
    f32 heading, g, facing_dot, splash_size, saved_a4;

    if (amoeboid_large_take_hit(self) != 0) {
        amoeboid_large_split(self);
        moby_remove(self);
        return;
    }

    /* a, b and c are scratch vectors; in the particle loops a is the position and b and c the
       start and end velocities. */
    switch (((struct AmoeboidLargeSelf *)self)->state) {
    case 1:
        if (pvars->unk_2FC == 2) {
            moby_set_state(self, 2, -1);
            break;
        }
        linked_index = pvars->linked_index2;
        if (linked_index != -1) {
            linked = moby_table_base_aquatos_sewers + (linked_index << 8);
            if (linked == 0 || linked->state == 0xFE || linked->state == 0xFD) {
                if (rand_below(0x32) == 0) {
                    moby_set_state(self, 2, -1);
                    break;
                }
            }
        } else if (pvars->moby_index2 != linked_index) {
            linked = moby_table_base_aquatos_sewers + (pvars->moby_index2 << 8);
            if (linked == 0 || linked->state == 0xFE || linked->state == 0xFD) {
                if (rand_below(0x32) == 0) {
                    moby_set_state(self, 2, -1);
                    break;
                }
            }
        } else if (pvars->unk_234 == 1) {
            if (rand_below(0x32) == 0) {
                moby_set_state(self, 2, -1);
                break;
            }
        }
        break;
    case 2:
        if (moby_state_entered(self) != 0) {
            struct MobyClass *class_data = ((struct AmoeboidLargeSelf *)self)->class_data;
            ((struct AmoeboidLargeSelf *)self)->unk_34 &= ~0x41;
            ((struct AmoeboidLargeSelf *)self)->unk_34 |= class_data->mode_flags & 0x1000;
            ((struct AmoeboidLargeSelf *)self)->collision = class_data->collision;
            if (((struct AmoeboidLargeSelf *)self)->unk_43 != 2) {
                moby_anim_blend(self, 2, 0, 8);
            }
            pvars->hit_delay = 0x21;
            *(s32 *)&((struct Moby *)self)->matrix[2].x = 0;
            *(s32 *)&((struct Moby *)self)->matrix[2].y = 0;
            ((struct AmoeboidLargeSelf *)self)->unk_E0.z = 1.0f;
            ((struct AmoeboidLargeSelf *)self)->unk_C0.x = 1.0f;
            *(s32 *)&((struct Moby *)self)->matrix[0].y = 0;
            *(s32 *)&((struct Moby *)self)->matrix[0].z = 0;
            vec_sub_ba(&v, &pvars->unk_1DC[68], &((struct AmoeboidLargeSelf *)self)->goal);
            vec_set_length(&v, &v, 1.0f);
            if (abs_asm(vec3_dot(&v, &((struct AmoeboidLargeSelf *)self)->unk_E0) < 0.9f)) {
                ((struct AmoeboidLargeSelf *)self)->unk_C0 = v;
            }
            vec3_cross(&((struct AmoeboidLargeSelf *)self)->unk_D0[0], &((struct AmoeboidLargeSelf *)self)->unk_E0, &((struct AmoeboidLargeSelf *)self)->unk_C0);
            vec_set_length(&((struct AmoeboidLargeSelf *)self)->unk_D0[0], &((struct AmoeboidLargeSelf *)self)->unk_D0[0], 1.0f);
            vec3_cross(&((struct AmoeboidLargeSelf *)self)->unk_C0, &((struct AmoeboidLargeSelf *)self)->unk_D0[0], &((struct AmoeboidLargeSelf *)self)->unk_E0);
            vec_set_length(&((struct AmoeboidLargeSelf *)self)->unk_C0, &((struct AmoeboidLargeSelf *)self)->unk_C0, 1.0f);
            pvars->unk_308 = ((struct AmoeboidLargeSelf *)self)->unk_2C;
            moby_play_sound(6, 0, self);
        }
        walker_frame_move_to(self, &((struct AmoeboidLargeSelf *)self)->goal);
        ((struct AmoeboidLargeSelf *)self)->unk_2C = fmin2_0039F2C0(pvars->unk_308 * (f32)((struct AmoeboidLargeSelf *)self)->unk_96 / 25.0f, pvars->unk_308);
        if (((struct AmoeboidLargeSelf *)self)->unk_60 & 2) {
            moby_set_state(self, 3, -1);
            if (((struct AmoeboidLargeSelf *)self)->unk_43 != 1) {
                moby_anim_blend(self, 1, 0, 8);
            }
            ((struct AmoeboidLargeSelf *)self)->unk_2C = pvars->unk_308;
        }
        break;
    case 3:
        if (moby_state_entered(self) != 0) {
            if (((struct AmoeboidLargeSelf *)self)->unk_42 != 1 && ((struct AmoeboidLargeSelf *)self)->unk_43 != 1) {
                moby_anim_blend(self, 1, 0, 8);
            }
        }
        walker_frame_move_to(self, &((struct AmoeboidLargeSelf *)self)->goal);
        if (pvars->unk_234 == 1 && (rand_below(0x32) == 0 || ((struct AmoeboidLargeSelf *)self)->unk_96 > 0x32)) {
            moby_set_state(self, 6, -1);
            break;
        }
        if (pvars->unk_300 != 0 && (rand_below(0x19) == 0 || ((struct AmoeboidLargeSelf *)self)->unk_96 > 0x19)) {
            moby_set_state(self, 5, -1);
            pvars->unk_300 = 0;
        }
        break;
    case 4:
        if (moby_state_entered(self) != 0) {
            f32 wander_angle, wander_radius;
            if (((struct AmoeboidLargeSelf *)self)->unk_42 != 0 && ((struct AmoeboidLargeSelf *)self)->unk_43 != 0) {
                moby_anim_blend(self, 0, 0, 8);
            }
            wander_angle = rand_angle();
            wander_radius = rand_range(4.0f, 8.0f);
            qzero(&pvars->unk_2E0);
            pvars->unk_2E0 = fast_cos(wander_angle) * wander_radius;
            pvars->unk_2E4 = fast_sin(wander_angle) * wander_radius;
            vec_add_ab(&pvars->unk_2E0, &pvars->unk_2E0, &pvars->unk_236[154]);
            walker_set_params(self, amoeboid_large_walk_accel * 0.5f * 0.00040000002f, amoeboid_large_walk_speed * 0.5f * 0.020000001f,
                              0.010053097f, 0.25132743f);
        }
        vec_set_length(&a, &((struct AmoeboidLargeSelf *)self)->unk_C0, 3.0f);
        vec_add_ba(&v, &((struct AmoeboidLargeSelf *)self)->goal, &a);
        walker_frame_move_to(self, &v);
        heading = fast_atan2(pvars->unk_2E0 - ((struct AmoeboidLargeSelf *)self)->goal.x, pvars->unk_2E4 - ((struct AmoeboidLargeSelf *)self)->goal.y);
        if (angle_between(((struct AmoeboidLargeSelf *)self)->angle, heading) > 0.17453292f) {
            vec_rotate_axis(&((struct AmoeboidLargeSelf *)self)->unk_C0, &((struct AmoeboidLargeSelf *)self)->unk_C0, &((struct AmoeboidLargeSelf *)self)->unk_E0, 0.09075713f);
            vec_rotate_axis(&((struct AmoeboidLargeSelf *)self)->unk_D0[0], &((struct AmoeboidLargeSelf *)self)->unk_D0[0], &((struct AmoeboidLargeSelf *)self)->unk_E0, 0.09075713f);
            ((struct AmoeboidLargeSelf *)self)->angle = fast_atan2(((struct AmoeboidLargeSelf *)self)->unk_C0.x, ((struct AmoeboidLargeSelf *)self)->unk_C0.y);
        }
        if (vec_distance_xy(&((struct AmoeboidLargeSelf *)self)->goal, &pvars->unk_2E0) < 0.75f) {
            moby_set_state(self, 4, -1);
        }
        if (pvars->unk_234 == 1 || FRAMES(amoeboid_large_wander_time_limit) < ((struct AmoeboidLargeSelf *)self)->unk_96) {
            moby_set_state(self, 3, -1);
        }
        break;
    case 5:
        if (moby_state_entered(self) != 0) {
            if (((struct AmoeboidLargeSelf *)self)->unk_42 != 1 && ((struct AmoeboidLargeSelf *)self)->unk_43 != 1) {
                moby_anim_blend(self, 1, 0, 8);
            }
        }
        walker_frame_move_to(self, &((struct AmoeboidLargeSelf *)self)->goal);
        if (pvars->unk_234 == 1) {
            moby_set_state(self, 6, -1);
            break;
        }
        if (FRAMES(amoeboid_large_alert_pause_time) < ((struct AmoeboidLargeSelf *)self)->unk_96 && rand_below(0x53) == 0) {
            moby_set_state(self, 3, -1);
        }
        break;
    case 6:
        if (moby_state_entered(self) != 0) {
            if (((struct AmoeboidLargeSelf *)self)->unk_43 != 0) {
                moby_anim_blend(self, 0, 0, 8);
            }
            ((struct AmoeboidLargeSelf *)self)->unk_BC = 0;
            walker_set_params(self, amoeboid_large_walk_accel * 0.00040000002f, amoeboid_large_walk_speed * 0.020000001f, 0.010053097f,
                              0.25132743f);
        }
        if (((struct AmoeboidLargeSelf *)self)->unk_BC == 0) {
            walker_frame_move_to(self, &pvars->unk_1DC[68]);
            ((struct AmoeboidLargeSelf *)self)->angle = fast_atan2(((struct AmoeboidLargeSelf *)self)->unk_C0.x, ((struct AmoeboidLargeSelf *)self)->unk_C0.y);
            if (rand_below(FRAMES(amoeboid_large_lunge_give_up_odds)) == 0) {
                moby_set_state(self, 7, -1);
            }
            vec_sub_ba(&v, &pvars->unk_1DC[68], &((struct AmoeboidLargeSelf *)self)->goal);
            vec_set_length(&v, &v, 1.0f);
            facing_dot = vec3_dot(&v, &((struct AmoeboidLargeSelf *)self)->unk_C0);
            if (vec_distance_xy(&((struct AmoeboidLargeSelf *)self)->goal, &pvars->unk_1DC[68]) < amoeboid_large_lunge_range && amoeboid_large_lunge_min_facing < facing_dot) {
                ((struct AmoeboidLargeSelf *)self)->unk_BC = 1;
                if (((struct AmoeboidLargeSelf *)self)->unk_43 != 4) {
                    moby_anim_blend(self, 4, 0, 8);
                }
                walker_set_params(self, amoeboid_large_lunge_accel * 0.00040000002f, amoeboid_large_lunge_speed * 0.020000001f,
                                  0.010053097f, 0.25132743f);
            }
        } else if (((struct AmoeboidLargeSelf *)self)->unk_BC == 1) {
            if (moby_anim_frame_number(self) > 11.0f && moby_anim_frame_number(self) < 18.0f && ((struct AmoeboidLargeSelf *)self)->unk_42 == 4 &&
                vec_distance_xy(&((struct AmoeboidLargeSelf *)self)->goal, &pvars->unk_1DC[68]) > 1.75f) {
                saved_a4 = pvars->stop_distance;
                FLD((pvars), s32, 0xA4) = 0;
                for (step = 0; step < amoeboid_large_lunge_substeps; step++) {
                    vec_sub_ba(&v, &pvars->unk_1DC[68], &((struct AmoeboidLargeSelf *)self)->goal);
                    vec_scale(&v, &v, 1.0f / (f32)amoeboid_large_lunge_substeps);
                    vec_add_ba(&a, &((struct AmoeboidLargeSelf *)self)->goal, &v);
                    walker_frame_move_to(self, &a);
                    pvars->last_frame = level_frame_count - 1;
                }
                pvars->stop_distance = saved_a4;
                {
                    struct Hero *hero_data = &hero;
                    ball_damage_pushed_at_joint(self, 0, 1.1f, pvars->unk_230 == hero_data->body_moby ? 1 : 0x10001, 9.0f, 1.5f, 0, 1, 0);
                }
            }
            if (((struct AmoeboidLargeSelf *)self)->unk_60 & 2) {
                if (D_001A73E8[0] == self) {
                    moby_set_state(self, 7, -1);
                } else {
                    moby_set_state(self, 6, -1);
                }
            }
        }
        if (pvars->unk_234 != 1) {
            moby_set_state(self, 4, -1);
        }
        break;
    case 7:
        if (moby_state_entered(self) != 0 && ((struct AmoeboidLargeSelf *)self)->unk_43 != 3) {
            moby_anim_blend(self, 3, 0, 5);
        }
        walker_frame_move_to(self, &((struct AmoeboidLargeSelf *)self)->goal);
        if (((struct AmoeboidLargeSelf *)self)->unk_60 & 2) {
            moby_set_state(self, ((struct AmoeboidLargeSelf *)self)->state2, -1);
        }
        break;
    case 8:
        if (moby_state_entered(self) != 0) {
            if (((struct AmoeboidLargeSelf *)self)->unk_43 != 5) {
                moby_anim_blend(self, 5, 0, 2);
            }
            {
                s32 n8;
                BURST_0039F2C0(v, a, b, c, n);
            }
        }
        knockback_flags = enemy_knockback_update(self, &pvars->unk_130[48]);
        if ((knockback_flags & 1) || pvars->health <= 0.0f) {
            moby_set_state(self, 9, -1);
            break;
        }
        if (knockback_flags & 2) {
            *(vu0_q *)&v = 0;
            v.z = 1.0f;
            if (vec3_dot(&((struct AmoeboidLargeSelf *)self)->unk_E0, &v) < 0.7f) {
                {
                    s32 n8;
                    BURST_0039F2C0(a, b, c, n, burst_temp);
                }
                ((struct AmoeboidLargeSelf *)self)->collision = 0;
                ((struct AmoeboidLargeSelf *)self)->unk_34 = (((struct AmoeboidLargeSelf *)self)->unk_34 | 0x41) & ~0x1000;
                moby_sounds_stop(self, 1);
                moby_set_state(self, 2, 0);
            } else {
                moby_set_state(self, 6, 0);
            }
        }
        break;
    case 9:
        amoeboid_large_split(self);
        v = ((struct AmoeboidLargeSelf *)self)->unk_E0;
        for (i = 0; i < amoeboid_large_splash_count; i++) {
            vec_set_length(&a, &v, rand_range(amoeboid_large_splash_speed_min, amoeboid_large_splash_speed_max) * 0.020000001f);
            vec_jitter(&a, amoeboid_large_splash_velocity_jitter * 0.020000001f);
            vec_set_length(&b, &v, amoeboid_large_splash_height);
            vec_add_ab(&b, &b, &((struct AmoeboidLargeSelf *)self)->goal);
            vec_jitter(&b, amoeboid_large_splash_position_jitter);
            splash_size = rand_range(amoeboid_large_splash_size_min, amoeboid_large_splash_size_max) * 210000.0f;
            particle_spawn_cold_splash(&b, &a, amoeboid_large_splash_start_color, amoeboid_large_splash_end_color, FRAMES(rand_int(0x78, 0xF0)), 0, splash_size);
        }
        for (j = 0; j < amoeboid_large_burst_puff_count; j++) {
            f32 ang, r, z;
            a = ((struct AmoeboidLargeSelf *)self)->goal;
            vec_jitter(&a, amoeboid_large_burst_puff_spread);
            ang = rand_angle();
            r = rand_range(amoeboid_large_burst_speed_min, amoeboid_large_burst_speed_max);
            z = rand_range(amoeboid_large_burst_rise_min, amoeboid_large_burst_rise_max);
            qzero(&b);
            b.x += fast_cos(ang) * (r * 0.020000001f);
            b.y += fast_sin(ang) * (r * 0.020000001f);
            b.z += z * 0.020000001f;
            c = b;
            c.z -= amoeboid_large_burst_gravity * 0.00040000002f * (f32)FRAMES(amoeboid_large_burst_blend_time);
            for (k = 0; k < amoeboid_large_burst_puff_particles; k++) {
                f32 s, g;
                s32 c1, c2;
                s = rand_range(0.5f, 1.5f);
                b.w = s * amoeboid_large_burst_start_size;
                c.w = s * amoeboid_large_burst_end_size;
                vec_jitter(&a, amoeboid_large_burst_position_jitter);
                vec_jitter(&c, amoeboid_large_burst_velocity_jitter * 0.020000001f);
                c1 = colour_lerp(rand_range(0.0f, 1.0f), amoeboid_large_burst_start_color_a, amoeboid_large_burst_start_color_b);
                c2 = colour_lerp(rand_range(0.0f, 1.0f), amoeboid_large_burst_end_color_a, amoeboid_large_burst_end_color_b);
                g = (f32)amoeboid_large_burst_fade_out_time;
                g = rand_range(g * 0.5f, g * 2.5f);
                particle_spawn_three_phase(&a, &b, &c, c1, c2, FRAMES(amoeboid_large_burst_fade_in_time), FRAMES(amoeboid_large_burst_blend_time),
                                  (s32)((g * 5.0f + 2.0f) / 6.0f), -1);
            }
        }
        moby_remove(self);
        return;
    }
    amoeboid_large_tick(self);
}
/* localdecomp:end func_L28_0039F2C0 */

/* localdecomp:start func_L28_003A0708 */
extern s32 amoeboid_large_init(void *);
extern s32 enemy_take_hit(void *, void *, s32, s32, s32);
extern void amoeboid_large_alert_group(struct Moby *);
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
/* Hit and infection handling for the large amoeboid: runs the shared enemy hit reaction and
   alerts the group when hit, then infection, roster and target upkeep. Returns 1 if the caller
   should stop: the moby was removed or split here, or pvars +0x3E is 2. */
s32 amoeboid_large_take_hit(struct Moby *moby) {
    struct AmoeboidLargeTakeHitVars *pvars = moby->pvar;
    s32 state;
    if (moby->state == 0) {
        if (amoeboid_large_init(moby) != 0) return 1;
    }
    if (moby->position.z < pvars->unk_2D8 - 200.0f) {
        moby_remove(moby);
        return 1;
    }
    if (enemy_take_hit(moby, &pvars->unk_60[256], 0, 0, 0) != 0) amoeboid_large_alert_group(moby);
    enemy_infection_update(moby, &pvars->unk_00[48], 0);
    if (pvars->swallowed != 0) {
        amoeboid_large_split(moby);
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
/* localdecomp:end func_L28_003A0708 */

/* localdecomp:start func_L28_003A0930 */
extern u8 D_L28_001DE070;
__asm__(".extern D_L28_001DE040, 4");
__asm__(".extern D_L28_001DE044, 4");
__asm__(".extern D_L28_001DE070, 1");
extern void refresh_moby_spatial_bounds_from_basis(void *);
/* Sets up a large amoeboid: saves its home position, movement and collision settings and 10
   health (unless already set), and starts it idle (state 3), or hidden and dormant (state 1) if
   it is waiting on linked mobys. Returns 0. */
s32 amoeboid_large_init(void *self) {
    struct Moby *moby = self;
    f32 walk_accel, walk_speed;
    struct AmoeboidLargeVars2 *pvars = moby->pvar;
    pvars->position = moby->position;
    if ((s16)moby->uid == 0) {
        pvars->linked_index = -1;
        pvars->unk_2F8 = -1;
    }
    moby->opacity = 0x70;
    moby->mode_flags |= 0x2100;
    moby->parent = 0;
    pvars->state = 8;
    pvars->finish_frame = 0xFF;
    pvars->unk_1A8 = 1;
    pvars->behavior = 1;
    pvars->light_hit_key = 0;
    pvars->heavy_hit_key = 0;
    pvars->death_key = 0;
    walk_accel = amoeboid_large_walk_accel * 0.00040000002f;
    walk_speed = amoeboid_large_walk_speed * 0.020000001f;
    pvars->walker.flags |= 5;
    pvars->probe_range = 0.5f;
    pvars->repel = 0.15000001f;
    pvars->walker.step_up = 2.0f;
    pvars->probe_offset = 0.5f;
    pvars->walker.radius = 1.0f;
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
    pvars->damage.hit_sound = D_L28_001DE070;
    pvars->damage.life_state = 1;
    pvars->damage.suckable = 0;
    moby_set_state(moby, 3, -1);
    if (moby->cur_seq != 1) moby_anim_blend(moby, 1, 0, 0);
    if (pvars->linked_index != -1 || *(unsigned long *)&pvars->unk_2F8 != 0xFFFFFFFFUL) {
        moby_set_state(moby, 1, -1);
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby->collision = 0;
        moby_sounds_stop(moby, 1);
    }
    refresh_moby_spatial_bounds_from_basis(moby);
    return 0;
}
/* localdecomp:end func_L28_003A0930 */

/* localdecomp:start func_L28_003A0B60 */
extern struct Moby *moby_spawn(s32, s32);
extern void moby_follow_parent(struct Moby *, u8 *);
extern void moby_lights_from_hero(struct Moby *);
extern s32 amoeboid_medium_init(void *);
extern void moby_killed(struct Moby *, s32, s32);
/* Spawns one medium amoeboid from a splitting one, offset `side` units sideways and a little
   upward, with the parent's orientation and target settings, and initializes it. */
static __inline__ void spawn_003A0B60(struct Moby *self, struct Spawn003A0B60Vars *pvars, f32 side, f32 up) {
    vu0_v4 side_offset, up_offset;
    struct Moby *piece;
    struct Spawn003A0B60PiecePvars *piece_pvars;
    piece = moby_spawn(0x1B5E, 0x200);
    if (piece != 0) {
        moby_follow_parent(piece, (u8 *)self);
        piece->mode_flags |= 0x20;
        moby_lights_from_hero(piece);
        piece_pvars = piece->pvar;
        piece_pvars->unk_190 = pvars->unk_2C0;
        piece_pvars->unk_198 = pvars->unk_2C8;
        piece_pvars->unk_19C = pvars->unk_2CC;
        piece_pvars->unk_194 = pvars->unk_2C4;
        piece_pvars->unk_1C = piece_pvars->unk_70;
        piece_pvars->unk_0C = piece_pvars->unk_160;
        piece_pvars->unk_00 = piece_pvars->unk_30;
        piece_pvars->unk_36 = 0x1E;
        piece_pvars->unk_1CC = 2;
        vec_set_length(&side_offset, &self->matrix[1], side);
        vec_add_ab(&piece->position, &side_offset, &self->position);
        vec_set_length(&up_offset, &self->matrix[2], up);
        vec_add_ab(&piece->position, &up_offset, &piece->position);
        piece->matrix[0] = self->matrix[0];
        piece->matrix[1] = self->matrix[1];
        piece->matrix[2] = self->matrix[2];
        piece->xp = 0xA;
        amoeboid_medium_init(piece);
    }
}
/* Death of a large amoeboid: plays two sounds, spawns two medium ones to its left and right,
   records the kill and clears flag 0x20. */
void amoeboid_large_split(struct Moby *self) {
    u8 *pvars = self->pvar;
    moby_play_sound(0, 0, self);
    moby_play_sound(1, 0, self);
    spawn_003A0B60(self, pvars, 0.7f, 0.4f);
    spawn_003A0B60(self, pvars, -0.7f, 0.3f);
    moby_killed(self, 0, 3);
    self->mode_flags &= 0xFFDF;
}
/* localdecomp:end func_L28_003A0B60 */

/* localdecomp:start func_L28_003A0DC0 */
extern u8 camera_position[];
extern void draw_callback2_add(void *, void *);
extern void splitter_small_glows_draw(void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern f32 angle_add(f32, f32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x30C];
    /* 0x30C */ f32 pulse_phase;
} AmoeboidLargeUpdatePvars;

/*
 * Per-frame upkeep of the large amoeboid: counts frames in the state, probes the ground when
 * visible and within 32 units of the point at `camera_position` (probably the camera), queues its
 * extra draw callback unless dormant, and pulses its color.
 */
void amoeboid_large_tick(struct Moby *moby) {
    AmoeboidLargeUpdatePvars *pvars = moby->pvar;
    f32 pulse_phase;
    if (moby->state_time <= 0xFFFE) moby->state_time = moby->state_time + 1;
    if (moby->state != 1 && moby->in_view != 0) draw_callback2_add(splitter_small_glows_draw, moby);
    if (moby->in_view != 0) {
        if (vec_distance_squared(camera_position, &moby->position) < 1024.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 0x1E;
        }
    }
    pulse_phase = angle_add(pvars->pulse_phase, 0.15358898f);
    pvars->pulse_phase = pulse_phase;
    moby->glow_color = colour_lerp((fast_sin(pulse_phase) + 1.0f) * 0.5f, 0x8000A0A0, 0x80005050);
}
/* localdecomp:end func_L28_003A0DC0 */

/* localdecomp:start func_L28_003A0EC0 */
extern u16 *moby_group_table[];
__asm__(".extern D_L28_001DEC9C, 16");
extern s32 moby_group_count_aquatos_sewers;

typedef struct {
    /* 0x000 */ u8 pad_00[0x300];
    /* 0x300 */ s32 unk_300;
} AmoeboidLargeAlertGroupVars;


/*
 * Walks the moby's group list (group number) and sets the word at pvars +0x300 to 1 on every
 * listed moby with the same value (probably the same class), which sends an idle large amoeboid to
 * state 5 (probably alerting the group).
 */
void amoeboid_large_alert_group(struct Moby *moby) {
    u16 *entry;
    struct Moby *member;
    if (moby->group == 0xFF) return;
    entry = moby_group_table[moby->group];
    while (moby->group != 0xFF && moby->group <= moby_group_count_aquatos_sewers && entry != 0 &&
           ((s16)entry[-1] >= 0 || entry == moby_group_table[moby->group])) {
        member = moby_table_base_aquatos_sewers + ((*entry & 0x7FFF) << 8);
        if (member == 0) break;
        entry++;
        if (member->oclass == moby->oclass) {
            ((AmoeboidLargeAlertGroupVars *)member->pvar)->unk_300 = 1;
        }
    }
}
/* localdecomp:end func_L28_003A0EC0 */
