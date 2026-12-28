#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_28.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"

#include "vu0.h"
#include "structs/aquatos_records.h"

/* KEPT: these accesses go through a type of their own; the named field moves instructions. */
#define FLD(base, T, off) (((struct { u8 pad[off]; T v; } *)(base))->v)
extern s32 D_L28_001DE840_00399E28;
extern void moby_set_state(void *, s32, s32);

/* localdecomp:start func_L28_00399E28 */
extern f32 D_L28_001DDE00_00399E28;
__asm__(".extern D_L28_001DDE00_00399E28, 4");
extern f32 D_L28_001DDE04_00399E28;
__asm__(".extern D_L28_001DDE04_00399E28, 4");
extern f32 D_L28_001DDE08_00399E28;
__asm__(".extern D_L28_001DDE08_00399E28, 4");
extern f32 D_L28_001DDE0C_00399E28;
__asm__(".extern D_L28_001DDE0C_00399E28, 4");
extern f32 D_L28_001DDE10_00399E28;
__asm__(".extern D_L28_001DDE10_00399E28, 4");
extern f32 D_L28_001DDE14_00399E28;
__asm__(".extern D_L28_001DDE14_00399E28, 4");
extern s32 D_L28_001DDE18_00399E28;
__asm__(".extern D_L28_001DDE18_00399E28, 4");
extern f32 D_L28_001DDE1C_00399E28;
__asm__(".extern D_L28_001DDE1C_00399E28, 4");
extern f32 D_L28_001DDE20_00399E28;
__asm__(".extern D_L28_001DDE20_00399E28, 4");
extern f32 D_L28_001DDE24_00399E28;
__asm__(".extern D_L28_001DDE24_00399E28, 4");
extern f32 D_L28_001DDE28_00399E28;
__asm__(".extern D_L28_001DDE28_00399E28, 4");
extern f32 D_L28_001DDE2C_00399E28;
__asm__(".extern D_L28_001DDE2C_00399E28, 4");
extern s32 D_L28_001DDE34_00399E28;
__asm__(".extern D_L28_001DDE34_00399E28, 4");
extern s32 D_L28_001DDE38_00399E28;
__asm__(".extern D_L28_001DDE38_00399E28, 4");
extern s32 D_L28_001DDE3C_00399E28;
__asm__(".extern D_L28_001DDE3C_00399E28, 4");
extern s32 D_L28_001DDE40_00399E28;
__asm__(".extern D_L28_001DDE40_00399E28, 4");
extern f32 D_L28_001DDE44_00399E28;
__asm__(".extern D_L28_001DDE44_00399E28, 4");
extern f32 D_L28_001DDE48_00399E28;
__asm__(".extern D_L28_001DDE48_00399E28, 4");
extern f32 D_L28_001DDE4C_00399E28;
__asm__(".extern D_L28_001DDE4C_00399E28, 4");
extern f32 D_L28_001DDE50_00399E28;
__asm__(".extern D_L28_001DDE50_00399E28, 4");
extern f32 D_L28_001DDE54_00399E28;
__asm__(".extern D_L28_001DDE54_00399E28, 4");
extern f32 D_L28_001DDE58_00399E28;
__asm__(".extern D_L28_001DDE58_00399E28, 4");
extern f32 D_L28_001DDE5C_00399E28;
__asm__(".extern D_L28_001DDE5C_00399E28, 4");
extern f32 D_L28_001DDE60_00399E28;
__asm__(".extern D_L28_001DDE60_00399E28, 4");
extern f32 D_L28_001DDE64_00399E28;
__asm__(".extern D_L28_001DDE64_00399E28, 4");
extern f32 D_L28_001DDE68_00399E28;
__asm__(".extern D_L28_001DDE68_00399E28, 4");
extern s32 D_L28_001DDE6C_00399E28;
__asm__(".extern D_L28_001DDE6C_00399E28, 4");
extern s32 D_L28_001DDE70_00399E28;
__asm__(".extern D_L28_001DDE70_00399E28, 4");
extern s32 D_L28_001DDE74_00399E28;
__asm__(".extern D_L28_001DDE74_00399E28, 4");
extern s32 D_L28_001DDE78_00399E28;
__asm__(".extern D_L28_001DDE78_00399E28, 4");
extern s32 D_L28_001DDE7C_00399E28;
__asm__(".extern D_L28_001DDE7C_00399E28, 4");
extern s32 D_L28_001DDE80_00399E28;
__asm__(".extern D_L28_001DDE80_00399E28, 4");
extern s32 D_L28_001DDE84_00399E28;
__asm__(".extern D_L28_001DDE84_00399E28, 4");
extern s32 D_L28_001DDE88_00399E28;
__asm__(".extern D_L28_001DDE88_00399E28, 4");
extern s32 D_L28_001DDE8C_00399E28;
__asm__(".extern D_L28_001DDE8C_00399E28, 4");
extern s32 D_L28_001DDE90_00399E28;
__asm__(".extern D_L28_001DDE90_00399E28, 4");
extern f32 D_L28_001DDE94_00399E28;
__asm__(".extern D_L28_001DDE94_00399E28, 4");
extern f32 D_L28_001DDE98_00399E28;
__asm__(".extern D_L28_001DDE98_00399E28, 4");
extern f32 D_L28_001DDE9C_00399E28;
__asm__(".extern D_L28_001DDE9C_00399E28, 4");
extern f32 D_L28_001DDEA0_00399E28;
__asm__(".extern D_L28_001DDEA0_00399E28, 4");
extern f32 D_L28_001DDEA4_00399E28;
__asm__(".extern D_L28_001DDEA4_00399E28, 4");
extern f32 D_L28_001DDEA8_00399E28;
__asm__(".extern D_L28_001DDEA8_00399E28, 4");
extern f32 D_L28_001DDEAC_00399E28;
__asm__(".extern D_L28_001DDEAC_00399E28, 4");
extern f32 D_L28_001DDEB0_00399E28;
__asm__(".extern D_L28_001DDEB0_00399E28, 4");
extern f32 D_L28_001DDEB4_00399E28;
__asm__(".extern D_L28_001DDEB4_00399E28, 4");
extern f32 D_L28_001DDEB8_00399E28;
__asm__(".extern D_L28_001DDEB8_00399E28, 4");
extern s32 D_L28_001DDEBC_00399E28;
__asm__(".extern D_L28_001DDEBC_00399E28, 4");
extern s32 amoeboid_small_burst_end_color_a_us;
__asm__(".extern D_L28_001DDEC0, 4");
extern s32 amoeboid_small_burst_start_color_b_us;
__asm__(".extern D_L28_001DDEC4, 4");
extern s32 amoeboid_small_burst_end_color_b_us;
__asm__(".extern D_L28_001DDEC8, 4");
extern s32 D_L28_001DDECC;
__asm__(".extern D_L28_001DDECC, 4");
extern s32 D_L28_001DDED0;
__asm__(".extern D_L28_001DDED0, 4");
extern s32 amoeboid_small_burst_fade_out_time_us;
__asm__(".extern D_L28_001DDED4, 4");
extern s32 amoeboid_small_splash_count_us;
__asm__(".extern D_L28_001DDED8, 4");
extern f32 amoeboid_small_splash_height_us;
__asm__(".extern D_L28_001DDEDC, 4");
extern s32 D_L28_001DDEE0;
__asm__(".extern D_L28_001DDEE0, 4");
extern s32 D_L28_001DDEE4;
__asm__(".extern D_L28_001DDEE4, 4");
extern f32 amoeboid_small_splash_speed_min_us;
__asm__(".extern D_L28_001DDEE8, 4");
extern f32 amoeboid_small_splash_speed_max_us;
__asm__(".extern D_L28_001DDEEC, 4");
extern f32 amoeboid_small_splash_size_min_us;
__asm__(".extern D_L28_001DDEF0, 4");
extern f32 amoeboid_small_splash_size_max_us;
__asm__(".extern D_L28_001DDEF4, 4");
extern f32 amoeboid_small_splash_position_jitter_us;
__asm__(".extern D_L28_001DDEF8, 4");
extern f32 amoeboid_small_splash_velocity_jitter_us;
__asm__(".extern D_L28_001DDEFC, 4");


extern u8 *D_L28_001DEC9C_00399E28;
__asm__(".extern D_L28_001DEC9C_00399E28, 16");
extern u8 *D_001A73E8[];
extern struct Hero hero_us;

extern s32 amoeboid_small_take_hit_us(struct Moby *);
extern void splitter_small_die(void *);
extern void amoeboid_small_tick_us(struct Moby *);
extern void moby_remove_us(void *);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_angle_us(void);
extern f32 rand_range_us(f32, f32);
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
extern void ball_damage_pushed_at_joint(struct Moby *, s32, s32, s32, s32, s32, f32, f32, f32);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void ball_damage_pushed(struct Moby *, void *, s32, s32, s32, s32, f32, f32, f32);
extern void vec_jitter_us(void *, f32);
extern s32 colour_lerp_us(f32, u32, u32);
extern void particle_spawn_cold_splash(void *, void *, s32, s32, s16, u8, f32);
extern s32 particle_spawn_three_phase_us(void *, void *, void *, s32, s32, s32, s32, s32, s32);

static inline f32 fmin_0039BA28(f32 a, f32 b) {
    if (a < b) return a;
    return b;
}
static inline f32 fmin2_0039BA28(f32 a, f32 b) {
    return a < b ? a : b;
}

/* Update of the small amoeboid (the enemy that splits when killed; the identification is
   probable). States: 1 dormant until its conditions are met, 2 emerging (grows to size over 30
   frames), 3 idle, 4 wandering to a random point near its home, 5 a pause after being alerted, 6
   closing on its target and attacking, 7 finishing an animation, 8 knocked back, spraying
   particles, 9 bursting. This size bursts without splitting. */
void amoeboid_small_update_us(struct Moby *self) {
    vu0_v4 v;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    vu0_v4 n;
    struct HeroTransitionsAquatosRec *st = self->pvar;
    u8 *m;
    s32 idx;
    s32 i, j, k, n6, n8;
    f32 f, g, f6, f9, save;

    if (amoeboid_small_take_hit_us(self) != 0) {
        splitter_small_die(self);
        moby_remove_us(self);
        return;
    }

    switch (self->state) {
    case 1:
        if (st->unk_1BC == 2) {
            moby_set_state(self, 2, -1);
            break;
        }
        idx = FLD(st, s32, 0x1B0);
        if (idx != -1) {
            m = D_L28_001DEC9C_00399E28 + (idx << 8);
            if (m == 0 || m[0x20] == 0xFE || m[0x20] == 0xFD) {
                if (rand_below_us(0x3C) == 0) {
                    moby_set_state(self, 2, -1);
                    break;
                }
            }
        } else if (st->moby_index != idx) {
            m = D_L28_001DEC9C_00399E28 + (st->moby_index << 8);
            if (m == 0 || m[0x20] == 0xFE || m[0x20] == 0xFD) {
                if (rand_below_us(0x3C) == 0) {
                    moby_set_state(self, 2, -1);
                    break;
                }
            }
        } else if (st->target_valid == 1) {
            if (rand_below_us(0x3C) == 0) {
                moby_set_state(self, 2, -1);
                break;
            }
        }
        break;
    case 2:
        if (moby_state_entered(self) != 0) {
            struct MobyClass *o = self->pclass;
            self->mode_flags &= ~0x41;
            self->mode_flags |= o->mode_flags & 0x1000;
            self->collision = o->collision;
            if (self->cur_seq != 2) {
                moby_anim_blend_us(self, 2, 0, 10);
            }
            st->hit_delay = 0x28;
            self->matrix[0].x = 1.0f;
            *(s32 *)&((struct Moby *)self)->matrix[0].y = 0;
            *(s32 *)&((struct Moby *)self)->matrix[0].z = 0;
            vec_sub_ba(&v, &st->unk_130[48], &self->position);
            vec_set_length_us(&v, &v, 1.0f);
            if (abs_asm(vec3_dot_us(&v, &self->matrix[2]) < 0.9f)) {
                self->matrix[0] = v;
            }
            vec3_cross_us(&self->matrix[1], &self->matrix[2], self->matrix);
            vec_set_length_us(&self->matrix[1], &self->matrix[1], 1.0f);
            vec3_cross_us(self->matrix, &self->matrix[1], &self->matrix[2]);
            vec_set_length_us(self->matrix, self->matrix, 1.0f);
            st->scale = self->scale;
            moby_play_sound_us(6, 0, self);
        }
        walker_frame_move_to(self, &self->position);
        self->scale = fmin2_0039BA28(st->scale * (f32)self->state_time / 30.0f, st->scale);
        if (self->anim_flags & 2) {
            moby_set_state(self, 3, -1);
            if (self->cur_seq != 1) {
                moby_anim_blend_us(self, 1, 0, 10);
            }
            self->scale = st->scale;
        }
        break;
    case 3:
        if (moby_state_entered(self) != 0) {
            if (self->prev_seq != 1 && self->cur_seq != 1) {
                moby_anim_blend_us(self, 1, 0, 10);
            }
        }
        walker_frame_move_to(self, &self->position);
        if (st->target_valid == 1 && (rand_below_us(0x3C) == 0 || self->state_time > 0x3C)) {
            moby_set_state(self, 6, -1);
            break;
        }
        if (st->linked_index != 0 && (rand_below_us(0x1E) == 0 || self->state_time > 0x1E)) {
            moby_set_state(self, 5, -1);
            st->linked_index = 0;
        }
        break;
    case 4:
        if (moby_state_entered(self) != 0) {
            f32 ang4, r4;
            if (self->prev_seq != 0 && self->cur_seq != 0) {
                moby_anim_blend_us(self, 0, 0, 10);
            }
            ang4 = rand_angle_us();
            r4 = rand_range_us(4.0f, 8.0f);
            qzero(&st->unk_1A0);
            st->unk_1A0 = fast_cos_us(ang4) * r4;
            st->unk_1A4 = fast_sin_us(ang4) * r4;
            vec_add_ab(&st->unk_1A0, &st->unk_1A0, &st->unk_176[26]);
            walker_set_params(self, D_L28_001DDE04_00399E28 * 0.5f * 0.00027777778f, D_L28_001DDE00_00399E28 * 0.5f * NTSC_FRAME_TIME,
                              DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        vec_set_length_us(&a, self->matrix, 3.0f);
        vec_add_ba(&v, &self->position, &a);
        walker_frame_move_to(self, &v);
        f = fast_atan2_us(st->unk_1A0 - self->position.x, st->unk_1A4 - self->position.y);
        if (angle_between_us(self->rotation.z, f) > DEG_TO_RAD(10.0f)) {
            vec_rotate_axis_us(self->matrix, self->matrix, &self->matrix[2], DEG_TO_RAD(260.0f) * NTSC_FRAME_TIME);
            vec_rotate_axis_us(&self->matrix[1], &self->matrix[1], &self->matrix[2], DEG_TO_RAD(260.0f) * NTSC_FRAME_TIME);
            self->rotation.z = fast_atan2_us(self->matrix[0].x, self->matrix[0].y);
        }
        if (vec_distance_xy_us(&self->position, &st->unk_1A0) < 0.75f) {
            moby_set_state(self, 4, -1);
        }
        if (st->target_valid == 1 || D_L28_001DDE34_00399E28 < self->state_time) {
            moby_set_state(self, 3, -1);
        }
        break;
    case 5:
        if (moby_state_entered(self) != 0) {
            if (self->prev_seq != 1 && self->cur_seq != 1) {
                moby_anim_blend_us(self, 1, 0, 10);
            }
        }
        walker_frame_move_to(self, &self->position);
        if (st->target_valid == 1) {
            moby_set_state(self, 6, -1);
            break;
        }
        if (D_L28_001DDE38_00399E28 < self->state_time && rand_below_us(0x64) == 0) {
            moby_set_state(self, 3, -1);
        }
        break;
    case 6:
        if (moby_state_entered(self) != 0) {
            if (self->cur_seq != 0) {
                moby_anim_blend_us(self, 0, 0, 10);
            }
            self->class_byte = 0;
            walker_set_params(self, D_L28_001DDE04_00399E28 * 0.00027777778f, D_L28_001DDE00_00399E28 * NTSC_FRAME_TIME, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME,
                              DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        if (self->class_byte == 0) {
            walker_frame_move_to(self, &st->unk_130[48]);
            self->rotation.z = fast_atan2_us(self->matrix[0].x, self->matrix[0].y);
            if (rand_below_us(D_L28_001DDE3C_00399E28) == 0) {
                moby_set_state(self, 7, -1);
            }
            vec_sub_ba(&v, &st->unk_130[48], &self->position);
            vec_set_length_us(&v, &v, 1.0f);
            f6 = vec3_dot_us(&v, self->matrix);
            if (vec_distance_xy_us(&self->position, &st->unk_130[48]) < D_L28_001DDE08_00399E28 && D_L28_001DDE0C_00399E28 < f6) {
                self->class_byte = 1;
                if (self->cur_seq != 4) {
                    moby_anim_blend_us(self, 4, 0, 10);
                }
                walker_set_params(self, D_L28_001DDE14_00399E28 * 0.00027777778f, D_L28_001DDE10_00399E28 * NTSC_FRAME_TIME,
                                  DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
            }
        } else if (self->class_byte == 1) {
            if (moby_anim_frame_number(self) > 11.0f && moby_anim_frame_number(self) < 18.0f && self->prev_seq == 4 &&
                vec_distance_xy_us(&self->position, &st->unk_130[48]) > 1.75f) {
                save = st->stop_distance;
                FLD(st, s32, 0xA4) = 0;
                for (n6 = 0; n6 < D_L28_001DDE18_00399E28; n6++) {
                    vec_sub_ba(&v, &st->unk_130[48], &self->position);
                    vec_scale_us(&v, &v, 1.0f / (f32)D_L28_001DDE18_00399E28);
                    vec_add_ba(&a, &self->position, &v);
                    walker_frame_move_to(self, &a);
                    st->last_frame = D_L28_001DE840_00399E28 - 1;
                }
                st->stop_distance = save;
                {
                    struct Hero *h = &hero_us;
                    ball_damage_pushed_at_joint(self, 0, st->target_moby == h->body_moby ? 1 : 0x10001, 0, 1, 0, 1.1f,
                                      3.0f, 1.5f);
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
        if (st->target_valid != 1) {
            moby_set_state(self, 4, -1);
        }
        break;
    case 7:
        if (moby_state_entered(self) != 0 && self->cur_seq != 3) {
            moby_anim_blend_us(self, 3, 7, 6);
        }
        walker_frame_move_to(self, &self->position);
        if (self->anim_flags & 2) {
            moby_set_state(self, self->prev_state, -1);
        }
        break;
    case 8:
        if (moby_state_entered(self) != 0) {
            if (self->cur_seq != 3) {
                moby_anim_blend_us(self, 3, 6, 3);
            }
            walker_set_params(self, D_L28_001DDE24_00399E28 * 0.00027777778f, D_L28_001DDE20_00399E28 * NTSC_FRAME_TIME, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME,
                              DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
            st->walker_flags |= 0x10;
            self->anim_speed = D_L28_001DDE1C_00399E28;
            v = *(vu0_v4 *)&self->matrix[2];
            for (n8 = 0; n8 < D_L28_001DDE40_00399E28; n8++) {
                f32 ang, r, z, s, g;
                s32 c1, c2;
                ang = rand_angle_us();
                r = rand_range_us(D_L28_001DDE50_00399E28, D_L28_001DDE54_00399E28);
                z = rand_range_us(D_L28_001DDE58_00399E28, D_L28_001DDE5C_00399E28);
                qzero(&b);
                b.x += fast_cos_us(ang) * (r * NTSC_FRAME_TIME);
                b.y += fast_sin_us(ang) * (r * NTSC_FRAME_TIME);
                vec_set_length_us(&n, &v, z * NTSC_FRAME_TIME);
                vec_add_ba(&b, &b, &n);
                c = b;
                vec_set_length_us(&n, &v, -(D_L28_001DDE60_00399E28 * 0.00027777778f) * (f32)D_L28_001DDE80_00399E28);
                vec_add_ab(&c, &c, &n);
                s = rand_range_us(0.5f, 1.5f);
                b.w = s * D_L28_001DDE64_00399E28;
                c.w = s * D_L28_001DDE68_00399E28;
                vec_set_length_us(&a, &v, D_L28_001DDE44_00399E28);
                vec_add_ba(&a, &a, &self->position);
                vec_jitter_us(&a, D_L28_001DDE48_00399E28);
                vec_jitter_us(&c, D_L28_001DDE4C_00399E28 * NTSC_FRAME_TIME);
                c1 = colour_lerp_us(rand_range_us(0.0f, 1.0f), D_L28_001DDE6C_00399E28, D_L28_001DDE74_00399E28);
                c2 = colour_lerp_us(rand_range_us(0.0f, 1.0f), D_L28_001DDE70_00399E28, D_L28_001DDE78_00399E28);
                g = rand_range_us((f32)D_L28_001DDE84_00399E28, (f32)D_L28_001DDE88_00399E28);
                particle_spawn_three_phase_us(&a, &b, &c, c1, c2, D_L28_001DDE7C_00399E28, D_L28_001DDE80_00399E28,
                                  (s32)g, -1);
            }
        }
        vec_set_length_us(&a, self->matrix, -3.0f);
        vec_add_ba(&v, &self->position, &a);
        walker_frame_move_to(self, &v);
        vec_set_length_us(&b, &self->matrix[2], D_L28_001DDE2C_00399E28);
        vec_add_ab(&b, &b, &self->position);
        if (coll_sphere_push(&b, 0, self, D_L28_001DDE28_00399E28) != 0) {
            st->walker_flags &= ~0x10;
            ball_damage_pushed(self, &b, 0x10000, 0, 1, 0, D_L28_001DDE28_00399E28, 5.0f, 1.0f);
            moby_set_state(self, 9, -1);
        }
        if ((self->anim_flags & 2) || rand_below_us((s32)(60.0f / D_L28_001DDE1C_00399E28)) == 0) {
            st->walker_flags &= ~0x10;
            moby_set_state(self, 9, -1);
        }
        break;
    case 9:
        splitter_small_die(self);
        v = *(vu0_v4 *)&self->matrix[2];
        for (i = 0; i < amoeboid_small_splash_count_us; i++) {
            vec_set_length_us(&a, &v, rand_range_us(amoeboid_small_splash_speed_min_us, amoeboid_small_splash_speed_max_us) * NTSC_FRAME_TIME);
            vec_jitter_us(&a, amoeboid_small_splash_velocity_jitter_us * NTSC_FRAME_TIME);
            vec_set_length_us(&b, &v, amoeboid_small_splash_height_us);
            vec_add_ab(&b, &b, &self->position);
            vec_jitter_us(&b, amoeboid_small_splash_position_jitter_us);
            f9 = rand_range_us(amoeboid_small_splash_size_min_us, amoeboid_small_splash_size_max_us) * 210000.0f;
            particle_spawn_cold_splash(&b, &a, D_L28_001DDEE0, D_L28_001DDEE4, rand_int_us(0x78, 0xF0), 0, f9);
        }
        for (j = 0; j < D_L28_001DDE8C_00399E28; j++) {
            f32 ang, r, z;
            a = *(vu0_v4 *)&self->position;
            vec_jitter_us(&a, D_L28_001DDE94_00399E28);
            ang = rand_angle_us();
            r = rand_range_us(D_L28_001DDEA0_00399E28, D_L28_001DDEA4_00399E28);
            z = rand_range_us(D_L28_001DDEA8_00399E28, D_L28_001DDEAC_00399E28);
            qzero(&b);
            b.x += fast_cos_us(ang) * (r * NTSC_FRAME_TIME);
            b.y += fast_sin_us(ang) * (r * NTSC_FRAME_TIME);
            b.z += z * NTSC_FRAME_TIME;
            c = b;
            c.z -= D_L28_001DDEB0_00399E28 * 0.00027777778f * (f32)D_L28_001DDED0;
            for (k = 0; k < D_L28_001DDE90_00399E28; k++) {
                f32 s, g;
                s32 c1, c2;
                s = rand_range_us(0.5f, 1.5f);
                b.w = s * D_L28_001DDEB4_00399E28;
                c.w = s * D_L28_001DDEB8_00399E28;
                vec_jitter_us(&a, D_L28_001DDE98_00399E28);
                vec_jitter_us(&c, D_L28_001DDE9C_00399E28 * NTSC_FRAME_TIME);
                c1 = colour_lerp_us(rand_range_us(0.0f, 1.0f), D_L28_001DDEBC_00399E28, amoeboid_small_burst_start_color_b_us);
                c2 = colour_lerp_us(rand_range_us(0.0f, 1.0f), amoeboid_small_burst_end_color_a_us, amoeboid_small_burst_end_color_b_us);
                g = (f32)amoeboid_small_burst_fade_out_time_us;
                g = rand_range_us(g * 0.5f, g * 2.5f);
                particle_spawn_three_phase_us(&a, &b, &c, c1, c2, D_L28_001DDECC, D_L28_001DDED0,
                                  (s32)g, -1);
            }
        }
        moby_remove_us(self);
        return;
    }
    amoeboid_small_tick_us(self);
}
/* localdecomp:end func_L28_00399E28 */
