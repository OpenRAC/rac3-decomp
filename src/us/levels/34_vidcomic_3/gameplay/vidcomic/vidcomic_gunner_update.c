#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_34.h"
#include "names/us/levels/shared.h"
#include "pvars/vidcomic_3.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/particle.h"

/* localdecomp:start func_L34_0034EA20 */
__asm__(".extern vidcomic_gunner_view_margin, 4");
#ifdef VERSION_ASIA
extern f32 vidcomic_gunner_view_margin;
extern s32 vidcomic_point_in_view(void *, f32);
#endif

extern struct Hero hero_us;
extern f32 hero_position_us[];
__asm__(".extern D_001A4C60, 16");
extern u8 D_L34_001D66B0_0034EA20;
extern u8 *vidcomic_particle_type_textures_l34_us[];
extern u8 *D_L34_0021F2A8[];
extern u8 *D_L34_0021F36C[];
extern u8 *D_L34_0021F404[];
extern f32 vidcomic_gunner_stance_shot_frame_us;
extern s32 D_L34_001DD768_0034EA20;
extern f32 D_L34_001DD76C_0034EA20;
extern s32 D_L34_001DD770_0034EA20;
extern f32 D_L34_001DD774_0034EA20;
extern f32 D_L34_001DD778_0034EA20;
extern f32 D_L34_001DD77C_0034EA20;
extern f32 D_L34_001DD780_0034EA20;
extern f32 D_L34_001DD784_0034EA20;
extern f32 vidcomic_gunner_acceleration_us;
__asm__(".extern D_L34_001DD764, 4");
__asm__(".extern D_L34_001DD768_0034EA20, 4");
__asm__(".extern D_L34_001DD76C_0034EA20, 4");
__asm__(".extern D_L34_001DD770_0034EA20, 4");
__asm__(".extern D_L34_001DD774_0034EA20, 4");
__asm__(".extern D_L34_001DD778_0034EA20, 4");
__asm__(".extern D_L34_001DD77C_0034EA20, 4");
__asm__(".extern D_L34_001DD780_0034EA20, 4");
__asm__(".extern D_L34_001DD784_0034EA20, 4");
__asm__(".extern D_L34_001DD788, 4");

extern f32 vec_distance_xy_us(void *, void *);
extern void vidcomic_gunner_take_hit_us(u8 *);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vidcomic_gunner_init_us(u8 *);
extern s32 timer_tick_us(void *);
extern void moby_set_state(u8 *, s32, s32);
extern s32 moby_state_entered(void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 vidcomic_gunner_turn_to_hero(u8 *);
extern s32 vidcomic_gunner_should_wake(u8 *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void walker_follow_spline_index(void *, s32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern void walker_step_facing_point(void *, void *);
extern void moby_play_sound_us(s32, s32, void *);
extern void moby_point_position_us(void *, s32, void *);
extern s32 colour_lerp_us(s32, s32, f32);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern void vec_scale_us(void *, void *, f32);
extern s32 anim_frame_reached_us(void *, f32);
extern void vidcomic_gunner_fire(u8 *);
extern s32 enemy_knockback_update(void *, void *);
extern void moby_remove_us(void *);
extern f32 fabsf(f32);

/* Update of an armed vid-comic enemy: it waits for its trigger or the hero (states 1 and 2), may
   follow a spline (3), walks toward the hero (4), takes aim (6) and fires (7), turns to the hero
   once (9), flinches (8) and is removed once dead (0x42). State 10 is a reaction to hero state
   0x9E. */
void vidcomic_gunner_update_us(struct Moby *a0) {
    struct VidcomicGunnerVars *p;
    struct Hero *g;
    f32 d;
    f32 t;
    u8 a;
    s32 c;
    s32 c2;
    s32 i;
    struct Particle *e;
    vu0_v4 tmp;
    vu0_v4 v;
    vu0_v4 w;
    s32 s;

    p = a0->pvar;
    d = vec_distance_xy_us(&a0->position, hero_position_us);
    vidcomic_gunner_take_hit_us(a0);
    mat3_from_euler_vu0_us(&a0->matrix[0], &a0->rotation);
    vec_set_length_us(&a0->matrix[1], &a0->matrix[1], D_L34_001DD76C_0034EA20);
    switch (a0->state) {
    case 0:
        vidcomic_gunner_init_us(a0);
        break;
    case 1:
        if (p->unk_270 != 0 && timer_tick_us(p->unk_274)) {
            a0->mode_flags &= ~0x41;
            a0->collision = a0->pclass->collision;
            moby_set_state(a0, 2, -1);
        }
        break;
    case 2:
        if (p->spline_index != -1) {
            moby_set_state(a0, 3, -1);
            return;
        }
        if (moby_state_entered(a0)) {
            p->timer2 = D_L34_001DD768_0034EA20;
            if (p->unk_254 != 0) {
                if (a0->cur_seq != 2) {
                    moby_anim_blend_us(a0, 2, 0, 11);
                }
            } else {
                if (a0->cur_seq != 0) {
                    moby_anim_blend_us(a0, 0, 0, 11);
                }
            }
        }
        vidcomic_gunner_turn_to_hero(a0);
        if (vidcomic_gunner_should_wake(a0)) {
            moby_set_state(a0, 5, -1);
        }
        break;
    case 3:
        walker_set_params(a0, vidcomic_gunner_acceleration_us * 0.0002777777845f, D_L34_001DD780_0034EA20 * NTSC_FRAME_TIME,
                          D_L34_001DD778_0034EA20 * DEG_TO_RAD(1.0f) * 0.0002777777845f,
                          D_L34_001DD77C_0034EA20 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
        walker_follow_spline_index(a0, p->spline_index);
        if (a0->cur_seq != 0xC) {
            moby_anim_blend_us(a0, 0xC, 0, 8);
        }
        a0->anim_speed = 0.92f;
        if (vidcomic_gunner_should_wake(a0)) {
            moby_set_state(a0, 5, -1);
        }
        break;
    case 10:
        if (a0->cur_seq != 0xE) {
            moby_anim_blend_us(a0, 0xE, 2, 7);
        }
        if (a0->anim_flags & 2) {
            moby_set_state(a0, 2, -1);
        }
        break;
    case 5:
        if (p->unk_268 + 1.5f < d) {
            moby_set_state(a0, 4, -1);
            break;
        }
        if (p->unk_27C != 0) {
            struct Hero *g = &hero_us;
            if (angle_between_us(a0->rotation.z,
                              fast_atan2_us(g->pos.x - a0->position.x,
                                            g->pos.y - a0->position.y)) < DEG_TO_RAD(10.0f)) {
                if (a0->cur_seq != 0xF) {
                    moby_anim_blend_us(a0, 0xF, 8, 11);
                }
                moby_set_state(a0, 9, -1);
                p->unk_27C = 0;
                break;
            }
        }
        p->unk_254 = 1;
        if (a0->cur_seq != 9) {
            moby_anim_blend_us(a0, 9, 0, 9);
        }
        {
            s32 prev = p->unk_278;
            p->unk_278 = D_L34_001DD770_0034EA20;
            p->timer2 = prev;
        }
        moby_set_state(a0, 6, -1);
        break;
    case 4:
        t = D_L34_001DD784_0034EA20;
        if (p->walk_speed != 0.0f) {
            t = p->walk_speed;
        }
        walker_set_params(a0, vidcomic_gunner_acceleration_us * 0.0002777777845f, t * NTSC_FRAME_TIME,
                          D_L34_001DD778_0034EA20 * DEG_TO_RAD(1.0f) * 0.0002777777845f,
                          D_L34_001DD77C_0034EA20 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
        walker_step_facing_point(a0, hero_position_us);
        if (d < p->unk_268) {
            moby_set_state(a0, 5, -1);
        }
        if (a0->cur_seq != 0xD) {
            moby_anim_blend_us(a0, 0xD, 0, 7);
        }
        break;
    case 6:
        vidcomic_gunner_turn_to_hero(a0);
        if (moby_state_entered(a0) ASIA_ONLY(&& vidcomic_point_in_view(&a0->position, vidcomic_gunner_view_margin))) {
            moby_play_sound_us(6, 0, a0);
        }
        moby_point_position_us(a0, 0, &tmp);
        v = tmp;
#ifdef VERSION_KR
        v.x += a0->matrix[0].x * -0.6f;
#else
        v.x += -a0->matrix[0].x * 0.6f;
#endif
        v.y -= 0.24f;
        v.z += 0.15f;
        a = 0x7F - p->timer2 * 4;
        c = colour_lerp_us(0x95227E, 0xFF45DA, (f32)a / 127.0f) | (a << 24);
        e = particle_spawn_spinning_sprite(&v, &D_L34_001D66B0_0034EA20, 2, 1, c, c, 315000.0f, 315000.0f, 0.0f, 0);
        if (e != 0) {
            e->texture = *D_L34_0021F36C[0];
            e->blend = rand_below_us(2) ? 0x44 : 0x48;
        }
        v = tmp;
        v.x += a0->matrix[0].x * 0.2f;
        vec_scale_us(&w, &a0->matrix[0], 0.0500000045f);
        e = particle_spawn_spinning_sprite(&v, &w, 0xE, 1, 0x7F00B4FF, 0xB4FF, 147000.0f, 42000.0f, -5.0f, 0);
        if (e != 0) {
            e->texture = *D_L34_0021F2A8[0];
            e->blend = rand_below_us(2) ? 0x44 : 0x48;
        }
        e = particle_spawn_spinning_sprite(&v, &w, 7, 1, 0x50007EFF, 0x7EFF, 63000.004f, 21000.0f, 0.0f, 0);
        if (e != 0) {
            e->texture = *D_L34_0021F404[0];
            e->blend = 0x48;
        }
        for (i = 0; i < 2; i++) {
            c = rand_below_us(4) ? 0x504A5053 : 0x40111111;
            c2 = c & 0xFFFFFF;
            vec_scale_us(&w, &a0->matrix[0], rand_range_us(0.6f, 3.0f) * NTSC_FRAME_TIME);
            s = rand_int_us(0x19, 0x23);
            e = particle_spawn_spinning_sprite(&v, &w, s, 1, c, c2, 105000.0f, 262500.0f, rand_range_us(-5.0f, -10.0f), 0);
            if (e != 0) {
                e->texture = *vidcomic_particle_type_textures_l34_us[4];
                e->blend = rand_below_us(2) ? 0x44 : 0x48;
            }
        }
        if (timer_tick_us(&p->timer2)) {
            struct Hero *g = &hero_us;
            if (angle_between_us(a0->rotation.z,
                              fast_atan2_us(g->pos.x - a0->position.x,
                                            g->pos.y - a0->position.y)) < DEG_TO_RAD(10.0f)) {
                if (p->unk_254 != 0) {
                    if (a0->cur_seq != 0xA) {
                        moby_anim_blend_us(a0, 0xA, 1, 4);
                    }
                } else {
                    if (a0->cur_seq != 6) {
                        moby_anim_blend_us(a0, 6, 1, 4);
                    }
                }
                moby_set_state(a0, 7, -1);
            }
        }
        break;
    case 7:
        vidcomic_gunner_turn_to_hero(a0);
        a0->anim_speed = 0.57f;
        if (anim_frame_reached_us(a0, p->unk_254 != 0 ? vidcomic_gunner_stance_shot_frame_us : D_L34_001DD774_0034EA20)) {
#ifdef VERSION_ASIA
            if (vidcomic_point_in_view(&a0->position, vidcomic_gunner_view_margin))
#endif
            vidcomic_gunner_fire(a0);
            g = &hero_us;
            if (angle_between_us(a0->rotation.z,
                              fast_atan2_us(g->pos.x - a0->position.x,
                                            g->pos.y - a0->position.y)) > DEG_TO_RAD(90.0f)
                || fabsf(g->pos.z - a0->position.z) > 2.0f) {
                p->timer2 = 0x32;
                if (p->unk_254 != 0) {
                    if (a0->cur_seq != 9) {
                        moby_anim_blend_us(a0, 9, 0, 9);
                    }
                } else {
                    if (a0->cur_seq != 5) {
                        moby_anim_blend_us(a0, 5, 0, 9);
                    }
                }
                moby_set_state(a0, 6, -1);
                break;
            }
        }
        if (a0->anim_flags & 2) {
            if (a0->cur_seq != 2) {
                moby_anim_blend_us(a0, 2, 0, 11);
            }
            moby_set_state(a0, 2, -1);
        }
        break;
    case 9:
        a0->anim_speed = 0.8f;
        if (anim_frame_reached_us(a0, 28.0f) || (a0->anim_flags & 2)) {
            if (a0->cur_seq != 5) {
                moby_anim_blend_us(a0, 5, 0, 9);
            }
            moby_set_state(a0, 6, -1);
        }
        break;
    case 8:
        enemy_knockback_update(a0, &p->reaction);
        if (anim_frame_reached_us(a0, 13.0f)) {
            if (p->unk_254 != 0) {
                if (a0->cur_seq != 9) {
                    moby_anim_blend_us(a0, 9, 0, 9);
                }
            } else {
                if (a0->cur_seq != 5) {
                    moby_anim_blend_us(a0, 5, 0, 9);
                }
            }
            p->timer2 = 0xF;
            moby_set_state(a0, 6, -1);
        }
        break;
    case 0x42:
        if (moby_state_entered(a0)) {
            moby_remove_us(a0);
            return;
        }
        break;
    }
    {
        struct Hero *h = &hero_us;
        if (h->state == 0x9E && h->state_timer < 0x25
            && vec_distance_xy_us(&a0->position, &h->pos) < 10.0f) {
            u8 st = a0->state;
            if (st != 0x42 && st != 1 && st != 10 && !rand_below_us(9)) {
                moby_set_state(a0, 10, -1);
            }
        }
    }
}
/* localdecomp:end func_L34_0034EA20 */
