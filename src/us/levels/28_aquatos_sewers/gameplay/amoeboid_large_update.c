#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_28.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"

#include "vu0.h"
#include "structs/aquatos_sewers_records.h"
#include "structs/aquatos_records.h"
#include "structs/moby.h"

/* KEPT: these accesses go through a type of their own; the named field moves instructions. */
#define FLD(base, T, off) (((struct { u8 pad[off]; T v; } *)(base))->v)

/* localdecomp:start func_L28_0039D400 */
extern f32 D_L28_001DE080_0039D400;
__asm__(".extern D_L28_001DE080_0039D400, 4");
extern f32 D_L28_001DE084_0039D400;
__asm__(".extern D_L28_001DE084_0039D400, 4");
extern f32 D_L28_001DE088_0039D400;
__asm__(".extern D_L28_001DE088_0039D400, 4");
extern f32 D_L28_001DE08C_0039D400;
__asm__(".extern D_L28_001DE08C_0039D400, 4");
extern f32 D_L28_001DE090_0039D400;
__asm__(".extern D_L28_001DE090_0039D400, 4");
extern f32 D_L28_001DE094_0039D400;
__asm__(".extern D_L28_001DE094_0039D400, 4");
extern s32 D_L28_001DE098_0039D400;
__asm__(".extern D_L28_001DE098_0039D400, 4");
extern s32 D_L28_001DE0B4_0039D400;
__asm__(".extern D_L28_001DE0B4_0039D400, 4");
extern s32 D_L28_001DE0B8_0039D400;
__asm__(".extern D_L28_001DE0B8_0039D400, 4");
extern s32 D_L28_001DE0BC_0039D400;
__asm__(".extern D_L28_001DE0BC_0039D400, 4");
extern s32 D_L28_001DE0C0_0039D400;
__asm__(".extern D_L28_001DE0C0_0039D400, 4");
extern f32 D_L28_001DE0C4_0039D400;
__asm__(".extern D_L28_001DE0C4_0039D400, 4");
extern f32 D_L28_001DE0C8_0039D400;
__asm__(".extern D_L28_001DE0C8_0039D400, 4");
extern f32 D_L28_001DE0CC_0039D400;
__asm__(".extern D_L28_001DE0CC_0039D400, 4");
extern f32 D_L28_001DE0D0_0039D400;
__asm__(".extern D_L28_001DE0D0_0039D400, 4");
extern f32 D_L28_001DE0D4_0039D400;
__asm__(".extern D_L28_001DE0D4_0039D400, 4");
extern f32 D_L28_001DE0D8_0039D400;
__asm__(".extern D_L28_001DE0D8_0039D400, 4");
extern f32 D_L28_001DE0DC_0039D400;
__asm__(".extern D_L28_001DE0DC_0039D400, 4");
extern f32 D_L28_001DE0E0_0039D400;
__asm__(".extern D_L28_001DE0E0_0039D400, 4");
extern f32 D_L28_001DE0E4_0039D400;
__asm__(".extern D_L28_001DE0E4_0039D400, 4");
extern f32 D_L28_001DE0E8_0039D400;
__asm__(".extern D_L28_001DE0E8_0039D400, 4");
extern s32 D_L28_001DE0EC_0039D400;
__asm__(".extern D_L28_001DE0EC_0039D400, 4");
extern s32 D_L28_001DE0F0_0039D400;
__asm__(".extern D_L28_001DE0F0_0039D400, 4");
extern s32 D_L28_001DE0F4_0039D400;
__asm__(".extern D_L28_001DE0F4_0039D400, 4");
extern s32 D_L28_001DE0F8_0039D400;
__asm__(".extern D_L28_001DE0F8_0039D400, 4");
extern s32 D_L28_001DE0FC_0039D400;
__asm__(".extern D_L28_001DE0FC_0039D400, 4");
extern s32 D_L28_001DE100_0039D400;
__asm__(".extern D_L28_001DE100_0039D400, 4");
extern s32 D_L28_001DE104_0039D400;
__asm__(".extern D_L28_001DE104_0039D400, 4");
extern s32 D_L28_001DE108_0039D400;
__asm__(".extern D_L28_001DE108_0039D400, 4");
extern s32 D_L28_001DE10C_0039D400;
__asm__(".extern D_L28_001DE10C_0039D400, 4");
extern s32 D_L28_001DE110_0039D400;
__asm__(".extern D_L28_001DE110_0039D400, 4");
extern f32 D_L28_001DE114_0039D400;
__asm__(".extern D_L28_001DE114_0039D400, 4");
extern f32 D_L28_001DE118_0039D400;
__asm__(".extern D_L28_001DE118_0039D400, 4");
extern f32 D_L28_001DE11C_0039D400;
__asm__(".extern D_L28_001DE11C_0039D400, 4");
extern f32 D_L28_001DE120_0039D400;
__asm__(".extern D_L28_001DE120_0039D400, 4");
extern f32 D_L28_001DE124_0039D400;
__asm__(".extern D_L28_001DE124_0039D400, 4");
extern f32 D_L28_001DE128_0039D400;
__asm__(".extern D_L28_001DE128_0039D400, 4");
extern f32 D_L28_001DE12C_0039D400;
__asm__(".extern D_L28_001DE12C_0039D400, 4");
extern f32 D_L28_001DE130_0039D400;
__asm__(".extern D_L28_001DE130_0039D400, 4");
extern f32 D_L28_001DE134_0039D400;
__asm__(".extern D_L28_001DE134_0039D400, 4");
extern f32 D_L28_001DE138_0039D400;
__asm__(".extern D_L28_001DE138_0039D400, 4");
extern s32 D_L28_001DE13C_0039D400;
__asm__(".extern D_L28_001DE13C_0039D400, 4");
extern s32 amoeboid_large_burst_end_color_a_us;
__asm__(".extern D_L28_001DE140, 4");
extern s32 amoeboid_large_burst_start_color_b_us;
__asm__(".extern D_L28_001DE144, 4");
extern s32 amoeboid_large_burst_end_color_b_us;
__asm__(".extern D_L28_001DE148, 4");
extern s32 amoeboid_large_burst_fade_in_time_us;
__asm__(".extern D_L28_001DE14C, 4");
extern s32 amoeboid_large_burst_blend_time_us;
__asm__(".extern D_L28_001DE150, 4");
extern s32 amoeboid_large_burst_fade_out_time_us;
__asm__(".extern D_L28_001DE154, 4");
extern s32 amoeboid_large_splash_count_us;
__asm__(".extern D_L28_001DE158, 4");
extern f32 amoeboid_large_splash_height_us;
__asm__(".extern D_L28_001DE15C, 4");
extern s32 amoeboid_large_splash_start_color_us;
__asm__(".extern D_L28_001DE160, 4");
extern s32 amoeboid_large_splash_end_color_us;
__asm__(".extern D_L28_001DE164, 4");
extern f32 amoeboid_large_splash_speed_min_us;
__asm__(".extern D_L28_001DE168, 4");
extern f32 amoeboid_large_splash_speed_max_us;
__asm__(".extern D_L28_001DE16C, 4");
extern f32 amoeboid_large_splash_size_min_us;
__asm__(".extern D_L28_001DE170, 4");
extern f32 amoeboid_large_splash_size_max_us;
__asm__(".extern D_L28_001DE174, 4");
extern f32 amoeboid_large_splash_position_jitter_us;
__asm__(".extern D_L28_001DE178, 4");
extern f32 amoeboid_large_splash_velocity_jitter_us;
__asm__(".extern D_L28_001DE17C, 4");


extern u8 *D_L28_001DEC9C_0039D400;
__asm__(".extern D_L28_001DEC9C_0039D400, 16");
extern s32 D_L28_001DE840_0039D400;
extern u8 *D_001A73E8[];
extern struct Hero hero_us;

extern s32 amoeboid_large_take_hit(u8 *);
extern void amoeboid_large_split(u8 *);
extern void amoeboid_large_tick_us(u8 *);
extern void moby_remove_us(void *);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_angle_us(void);
extern f32 rand_range_us(f32, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 walker_frame_move_to(void *, void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 vec3_dot_us(void *, void *);
extern void vec3_cross_us(void *, void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern f32 vec_distance_xy_us(void *, void *);
extern s32 moby_play_sound_us(s32, s32, void *);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern f32 moby_anim_frame_number(void *);
extern void ball_damage_pushed_at_joint(u8 *, s32, s32, s32, s32, s32, f32, f32, f32);
extern s32 enemy_knockback_update(void *, void *);
extern void moby_sounds_stop(void *, s32);
extern void vec_jitter_us(void *, f32);
extern s32 colour_lerp_us(f32, u32, u32);
extern void particle_spawn_cold_splash(void *, void *, s32, s32, s16, u8, f32);
extern s32 particle_spawn_three_phase_us(void *, void *, void *, s32, s32, s32, s32, s32, s32);

static inline f32 fmin_0039F2C0(f32 a, f32 b) {
    if (a < b) return a;
    return b;
}
static inline f32 fmin2_0039F2C0(f32 a, f32 b) {
    return a < b ? a : b;
}

#define BURST_0039F2C0(Pv, Pa, Pb, Pc, Pn)                                                              \
    (Pv) = ((struct Moby *)self)->matrix[2];                                                          \
    for (n8 = 0; n8 < D_L28_001DE0C0_0039D400; n8++) {                                                           \
        f32 ang, r, z, s, g;                                                                            \
        s32 c1, c2;                                                                                     \
        ang = rand_angle_us();                                                                          \
        r = rand_range_us(D_L28_001DE0D0_0039D400, D_L28_001DE0D4_0039D400);                                              \
        z = rand_range_us(D_L28_001DE0D8_0039D400, D_L28_001DE0DC_0039D400);                                              \
        qzero(&(Pb));                                                                                   \
        (Pb).x += fast_cos_us(ang) * (r * NTSC_FRAME_TIME);                                              \
        (Pb).y += fast_sin_us(ang) * (r * NTSC_FRAME_TIME);                                              \
        vec_set_length_us(&(Pn), &(Pv), z * NTSC_FRAME_TIME);                                                  \
        vec_add_ba(&(Pb), &(Pb), &(Pn));                                                                \
        (Pc) = (Pb);                                                                                    \
        vec_set_length_us(&(Pn), &(Pv), -(D_L28_001DE0E0_0039D400 * 0.00027777778f) * (f32)(D_L28_001DE100_0039D400));  \
        vec_add_ab(&(Pc), &(Pc), &(Pn));                                                                \
        s = rand_range_us(0.5f, 1.5f);                                                                  \
        (Pb).w = s * D_L28_001DE0E4_0039D400;                                                                    \
        (Pc).w = s * D_L28_001DE0E8_0039D400;                                                                    \
        vec_set_length_us(&(Pa), &(Pv), D_L28_001DE0C4_0039D400);                                                    \
        vec_add_ba(&(Pa), &(Pa), self + 0x10);                                                          \
        vec_jitter_us(&(Pa), D_L28_001DE0C8_0039D400);                                                           \
        vec_jitter_us(&(Pc), D_L28_001DE0CC_0039D400 * NTSC_FRAME_TIME);                                            \
        c1 = colour_lerp_us(rand_range_us(0.0f, 1.0f), D_L28_001DE0EC_0039D400, D_L28_001DE0F4_0039D400);                  \
        c2 = colour_lerp_us(rand_range_us(0.0f, 1.0f), D_L28_001DE0F0_0039D400, D_L28_001DE0F8_0039D400);                  \
        g = rand_range_us((f32)D_L28_001DE104_0039D400, (f32)D_L28_001DE108_0039D400);                                    \
        particle_spawn_three_phase_us(&(Pa), &(Pb), &(Pc), c1, c2, (D_L28_001DE0FC_0039D400), (D_L28_001DE100_0039D400),  \
                          (s32)g, -1);                                         \
    }

/* Update of the large amoeboid (the enemy that splits when killed; the identification is
   probable). States: 1 dormant until its conditions are met, 2 emerging (grows to size over 30
   frames), 3 idle, 4 wandering to a random point near its home, 5 a pause after being alerted, 6
   closing on its target and attacking, 7 finishing an animation, 8 knocked back, spraying
   particles, 9 bursting. On bursting it splits into two medium ones. Knocked back onto a steep
   surface it sprays particles, hides and goes back to state 2. */
void amoeboid_large_update_us(u8 *self) {
    vu0_v4 v;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    vu0_v4 n;
    vu0_v4 w;
    struct HeroTransitionsAquatosRec *st = ((struct AmoeboidLargeSelf *)self)->pvars;
    u8 *m;
    s32 idx;
    s32 i, j, k, n6, r8;
    f32 f, g, f6, f9, save;

    if (amoeboid_large_take_hit(self) != 0) {
        amoeboid_large_split(self);
        moby_remove_us(self);
        return;
    }

    switch (((struct AmoeboidLargeSelf *)self)->state) {
    case 1:
        if (st->unk_2FC == 2) {
            moby_set_state(self, 2, -1);
            break;
        }
        idx = st->linked_index2;
        if (idx != -1) {
            m = D_L28_001DEC9C_0039D400 + (idx << 8);
            if (m == 0 || m[0x20] == 0xFE || m[0x20] == 0xFD) {
                if (rand_below_us(0x3C) == 0) {
                    moby_set_state(self, 2, -1);
                    break;
                }
            }
        } else if (st->moby_index2 != idx) {
            m = D_L28_001DEC9C_0039D400 + (st->moby_index2 << 8);
            if (m == 0 || m[0x20] == 0xFE || m[0x20] == 0xFD) {
                if (rand_below_us(0x3C) == 0) {
                    moby_set_state(self, 2, -1);
                    break;
                }
            }
        } else if (st->unk_234 == 1) {
            if (rand_below_us(0x3C) == 0) {
                moby_set_state(self, 2, -1);
                break;
            }
        }
        break;
    case 2:
        if (moby_state_entered(self) != 0) {
            struct MobyClass *o = ((struct AmoeboidLargeSelf *)self)->class_data;
            ((struct AmoeboidLargeSelf *)self)->unk_34 &= ~0x41;
            ((struct AmoeboidLargeSelf *)self)->unk_34 |= o->mode_flags & 0x1000;
            ((struct AmoeboidLargeSelf *)self)->collision = o->collision;
            if (((struct AmoeboidLargeSelf *)self)->unk_43 != 2) {
                moby_anim_blend_us(self, 2, 0, 10);
            }
            st->hit_delay = 0x28;
            *(s32 *)&((struct Moby *)self)->matrix[2].x = 0;
            *(s32 *)&((struct Moby *)self)->matrix[2].y = 0;
            ((struct AmoeboidLargeSelf *)self)->unk_E0.z = 1.0f;
            ((struct AmoeboidLargeSelf *)self)->unk_C0.x = 1.0f;
            *(s32 *)&((struct Moby *)self)->matrix[0].y = 0;
            *(s32 *)&((struct Moby *)self)->matrix[0].z = 0;
            vec_sub_ba(&v, &st->unk_1DC[68], &((struct AmoeboidLargeSelf *)self)->goal);
            vec_set_length_us(&v, &v, 1.0f);
            if (abs_asm(vec3_dot_us(&v, &((struct AmoeboidLargeSelf *)self)->unk_E0) < 0.9f)) {
                ((struct AmoeboidLargeSelf *)self)->unk_C0 = v;
            }
            vec3_cross_us(&((struct AmoeboidLargeSelf *)self)->unk_D0[0], &((struct AmoeboidLargeSelf *)self)->unk_E0, &((struct AmoeboidLargeSelf *)self)->unk_C0);
            vec_set_length_us(&((struct AmoeboidLargeSelf *)self)->unk_D0[0], &((struct AmoeboidLargeSelf *)self)->unk_D0[0], 1.0f);
            vec3_cross_us(&((struct AmoeboidLargeSelf *)self)->unk_C0, &((struct AmoeboidLargeSelf *)self)->unk_D0[0], &((struct AmoeboidLargeSelf *)self)->unk_E0);
            vec_set_length_us(&((struct AmoeboidLargeSelf *)self)->unk_C0, &((struct AmoeboidLargeSelf *)self)->unk_C0, 1.0f);
            st->unk_308 = ((struct AmoeboidLargeSelf *)self)->unk_2C;
            moby_play_sound_us(6, 0, self);
        }
        walker_frame_move_to(self, &((struct AmoeboidLargeSelf *)self)->goal);
        ((struct AmoeboidLargeSelf *)self)->unk_2C = fmin2_0039F2C0(st->unk_308 * (f32)((struct AmoeboidLargeSelf *)self)->unk_96 / 30.0f, st->unk_308);
        if (((struct AmoeboidLargeSelf *)self)->unk_60 & 2) {
            moby_set_state(self, 3, -1);
            if (((struct AmoeboidLargeSelf *)self)->unk_43 != 1) {
                moby_anim_blend_us(self, 1, 0, 10);
            }
            ((struct AmoeboidLargeSelf *)self)->unk_2C = st->unk_308;
        }
        break;
    case 3:
        if (moby_state_entered(self) != 0) {
            if (((struct AmoeboidLargeSelf *)self)->unk_42 != 1 && ((struct AmoeboidLargeSelf *)self)->unk_43 != 1) {
                moby_anim_blend_us(self, 1, 0, 10);
            }
        }
        walker_frame_move_to(self, &((struct AmoeboidLargeSelf *)self)->goal);
        if (st->unk_234 == 1 && (rand_below_us(0x3C) == 0 || ((struct AmoeboidLargeSelf *)self)->unk_96 > 0x3C)) {
            moby_set_state(self, 6, -1);
            break;
        }
        if (st->unk_300 != 0 && (rand_below_us(0x1E) == 0 || ((struct AmoeboidLargeSelf *)self)->unk_96 > 0x1E)) {
            moby_set_state(self, 5, -1);
            st->unk_300 = 0;
        }
        break;
    case 4:
        if (moby_state_entered(self) != 0) {
            f32 ang4, r4;
            if (((struct AmoeboidLargeSelf *)self)->unk_42 != 0 && ((struct AmoeboidLargeSelf *)self)->unk_43 != 0) {
                moby_anim_blend_us(self, 0, 0, 10);
            }
            ang4 = rand_angle_us();
            r4 = rand_range_us(4.0f, 8.0f);
            qzero(&st->unk_2E0);
            st->unk_2E0 = fast_cos_us(ang4) * r4;
            st->unk_2E4 = fast_sin_us(ang4) * r4;
            vec_add_ab(&st->unk_2E0, &st->unk_2E0, &st->unk_236[154]);
            walker_set_params(self, D_L28_001DE084_0039D400 * 0.5f * 0.00027777778f, D_L28_001DE080_0039D400 * 0.5f * NTSC_FRAME_TIME,
                              DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        vec_set_length_us(&a, &((struct AmoeboidLargeSelf *)self)->unk_C0, 3.0f);
        vec_add_ba(&v, &((struct AmoeboidLargeSelf *)self)->goal, &a);
        walker_frame_move_to(self, &v);
        f = fast_atan2_us(st->unk_2E0 - ((struct AmoeboidLargeSelf *)self)->goal.x, st->unk_2E4 - ((struct AmoeboidLargeSelf *)self)->goal.y);
        if (angle_between_us(((struct AmoeboidLargeSelf *)self)->angle, f) > DEG_TO_RAD(10.0f)) {
            vec_rotate_axis_us(&((struct AmoeboidLargeSelf *)self)->unk_C0, &((struct AmoeboidLargeSelf *)self)->unk_C0, &((struct AmoeboidLargeSelf *)self)->unk_E0, DEG_TO_RAD(260.0f) * NTSC_FRAME_TIME);
            vec_rotate_axis_us(&((struct AmoeboidLargeSelf *)self)->unk_D0[0], &((struct AmoeboidLargeSelf *)self)->unk_D0[0], &((struct AmoeboidLargeSelf *)self)->unk_E0, DEG_TO_RAD(260.0f) * NTSC_FRAME_TIME);
            ((struct AmoeboidLargeSelf *)self)->angle = fast_atan2_us(((struct AmoeboidLargeSelf *)self)->unk_C0.x, ((struct AmoeboidLargeSelf *)self)->unk_C0.y);
        }
        if (vec_distance_xy_us(&((struct AmoeboidLargeSelf *)self)->goal, &st->unk_2E0) < 0.75f) {
            moby_set_state(self, 4, -1);
        }
        if (st->unk_234 == 1 || (D_L28_001DE0B4_0039D400) < ((struct AmoeboidLargeSelf *)self)->unk_96) {
            moby_set_state(self, 3, -1);
        }
        break;
    case 5:
        if (moby_state_entered(self) != 0) {
            if (((struct AmoeboidLargeSelf *)self)->unk_42 != 1 && ((struct AmoeboidLargeSelf *)self)->unk_43 != 1) {
                moby_anim_blend_us(self, 1, 0, 10);
            }
        }
        walker_frame_move_to(self, &((struct AmoeboidLargeSelf *)self)->goal);
        if (st->unk_234 == 1) {
            moby_set_state(self, 6, -1);
            break;
        }
        if ((D_L28_001DE0B8_0039D400) < ((struct AmoeboidLargeSelf *)self)->unk_96 && rand_below_us(0x64) == 0) {
            moby_set_state(self, 3, -1);
        }
        break;
    case 6:
        if (moby_state_entered(self) != 0) {
            if (((struct AmoeboidLargeSelf *)self)->unk_43 != 0) {
                moby_anim_blend_us(self, 0, 0, 10);
            }
            ((struct AmoeboidLargeSelf *)self)->unk_BC = 0;
            walker_set_params(self, D_L28_001DE084_0039D400 * 0.00027777778f, D_L28_001DE080_0039D400 * NTSC_FRAME_TIME, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME,
                              DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        if (((struct AmoeboidLargeSelf *)self)->unk_BC == 0) {
            walker_frame_move_to(self, &st->unk_1DC[68]);
            ((struct AmoeboidLargeSelf *)self)->angle = fast_atan2_us(((struct AmoeboidLargeSelf *)self)->unk_C0.x, ((struct AmoeboidLargeSelf *)self)->unk_C0.y);
            if (rand_below_us((D_L28_001DE0BC_0039D400)) == 0) {
                moby_set_state(self, 7, -1);
            }
            vec_sub_ba(&v, &st->unk_1DC[68], &((struct AmoeboidLargeSelf *)self)->goal);
            vec_set_length_us(&v, &v, 1.0f);
            f6 = vec3_dot_us(&v, &((struct AmoeboidLargeSelf *)self)->unk_C0);
            if (vec_distance_xy_us(&((struct AmoeboidLargeSelf *)self)->goal, &st->unk_1DC[68]) < D_L28_001DE088_0039D400 && D_L28_001DE08C_0039D400 < f6) {
                ((struct AmoeboidLargeSelf *)self)->unk_BC = 1;
                if (((struct AmoeboidLargeSelf *)self)->unk_43 != 4) {
                    moby_anim_blend_us(self, 4, 0, 10);
                }
                walker_set_params(self, D_L28_001DE094_0039D400 * 0.00027777778f, D_L28_001DE090_0039D400 * NTSC_FRAME_TIME,
                                  DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
            }
        } else if (((struct AmoeboidLargeSelf *)self)->unk_BC == 1) {
            if (moby_anim_frame_number(self) > 11.0f && moby_anim_frame_number(self) < 18.0f && ((struct AmoeboidLargeSelf *)self)->unk_42 == 4 &&
                vec_distance_xy_us(&((struct AmoeboidLargeSelf *)self)->goal, &st->unk_1DC[68]) > 1.75f) {
                save = st->stop_distance;
                FLD((st), s32, 0xA4) = 0;
                for (n6 = 0; n6 < D_L28_001DE098_0039D400; n6++) {
                    vec_sub_ba(&v, &st->unk_1DC[68], &((struct AmoeboidLargeSelf *)self)->goal);
                    vec_scale_us(&v, &v, 1.0f / (f32)D_L28_001DE098_0039D400);
                    vec_add_ba(&a, &((struct AmoeboidLargeSelf *)self)->goal, &v);
                    walker_frame_move_to(self, &a);
                    st->last_frame = D_L28_001DE840_0039D400 - 1;
                }
                st->stop_distance = save;
                {
                    struct Hero *h = &hero_us;
                    ball_damage_pushed_at_joint(self, 0, st->unk_230 == h->body_moby ? 1 : 0x10001, 0, 1, 0, 1.1f,
                                      9.0f, 1.5f);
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
        if (st->unk_234 != 1) {
            moby_set_state(self, 4, -1);
        }
        break;
    case 7:
        if (moby_state_entered(self) != 0 && ((struct AmoeboidLargeSelf *)self)->unk_43 != 3) {
            moby_anim_blend_us(self, 3, 0, 6);
        }
        walker_frame_move_to(self, &((struct AmoeboidLargeSelf *)self)->goal);
        if (((struct AmoeboidLargeSelf *)self)->unk_60 & 2) {
            moby_set_state(self, ((struct AmoeboidLargeSelf *)self)->state2, -1);
        }
        break;
    case 8:
        if (moby_state_entered(self) != 0) {
            if (((struct AmoeboidLargeSelf *)self)->unk_43 != 5) {
                moby_anim_blend_us(self, 5, 0, 3);
            }
            {
                s32 n8;
                BURST_0039F2C0(v, a, b, c, n);
            }
        }
        r8 = enemy_knockback_update(self, &st->unk_130[48]);
        if ((r8 & 1) || st->health <= 0.0f) {
            moby_set_state(self, 9, -1);
            break;
        }
        if (r8 & 2) {
            *(vu0_q *)&v = 0;
            v.z = 1.0f;
            if (vec3_dot_us(&((struct AmoeboidLargeSelf *)self)->unk_E0, &v) < 0.7f) {
                {
                    s32 n8;
                    BURST_0039F2C0(a, b, c, n, w);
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
        for (i = 0; i < amoeboid_large_splash_count_us; i++) {
            vec_set_length_us(&a, &v, rand_range_us(amoeboid_large_splash_speed_min_us, amoeboid_large_splash_speed_max_us) * NTSC_FRAME_TIME);
            vec_jitter_us(&a, amoeboid_large_splash_velocity_jitter_us * NTSC_FRAME_TIME);
            vec_set_length_us(&b, &v, amoeboid_large_splash_height_us);
            vec_add_ab(&b, &b, &((struct AmoeboidLargeSelf *)self)->goal);
            vec_jitter_us(&b, amoeboid_large_splash_position_jitter_us);
            f9 = rand_range_us(amoeboid_large_splash_size_min_us, amoeboid_large_splash_size_max_us) * 210000.0f;
            particle_spawn_cold_splash(&b, &a, amoeboid_large_splash_start_color_us, amoeboid_large_splash_end_color_us, (rand_int_us(0x78, 0xF0)), 0, f9);
        }
        for (j = 0; j < D_L28_001DE10C_0039D400; j++) {
            f32 ang, r, z;
            a = ((struct AmoeboidLargeSelf *)self)->goal;
            vec_jitter_us(&a, D_L28_001DE114_0039D400);
            ang = rand_angle_us();
            r = rand_range_us(D_L28_001DE120_0039D400, D_L28_001DE124_0039D400);
            z = rand_range_us(D_L28_001DE128_0039D400, D_L28_001DE12C_0039D400);
            qzero(&b);
            b.x += fast_cos_us(ang) * (r * NTSC_FRAME_TIME);
            b.y += fast_sin_us(ang) * (r * NTSC_FRAME_TIME);
            b.z += z * NTSC_FRAME_TIME;
            c = b;
            c.z -= D_L28_001DE130_0039D400 * 0.00027777778f * (f32)(amoeboid_large_burst_blend_time_us);
            for (k = 0; k < D_L28_001DE110_0039D400; k++) {
                f32 s, g;
                s32 c1, c2;
                s = rand_range_us(0.5f, 1.5f);
                b.w = s * D_L28_001DE134_0039D400;
                c.w = s * D_L28_001DE138_0039D400;
                vec_jitter_us(&a, D_L28_001DE118_0039D400);
                vec_jitter_us(&c, D_L28_001DE11C_0039D400 * NTSC_FRAME_TIME);
                c1 = colour_lerp_us(rand_range_us(0.0f, 1.0f), D_L28_001DE13C_0039D400, amoeboid_large_burst_start_color_b_us);
                c2 = colour_lerp_us(rand_range_us(0.0f, 1.0f), amoeboid_large_burst_end_color_a_us, amoeboid_large_burst_end_color_b_us);
                g = (f32)amoeboid_large_burst_fade_out_time_us;
                g = rand_range_us(g * 0.5f, g * 2.5f);
                particle_spawn_three_phase_us(&a, &b, &c, c1, c2, (amoeboid_large_burst_fade_in_time_us), (amoeboid_large_burst_blend_time_us),
                                  (s32)g, -1);
            }
        }
        moby_remove_us(self);
        return;
    }
    amoeboid_large_tick_us(self);
}
/* localdecomp:end func_L28_0039D400 */
