#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "pvars/tyhrranosis.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"

/* NTSC-U version of `homing_l09_shot_update`: turn clamp pi/360 (60 Hz) in place of pi/300. */
/* localdecomp:start func_L09_003E58D8 */
extern f32 vec3_dot_us(void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern void missile_spring_turn(void *, void *, void *, void *, f32, f32, void *, f32, f32, s32);
extern void matrix_to_angles_us(void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_scale_us(void *, void *, f32);
extern void damage_info_fill_unpushed(void *, void *, s32, f32);
extern s32 coll_line_us(void *, void *, s32, void *, void *);
extern s32 ball_damage_us(void *, s32, f32, void *, void *);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void damage_queue(void *, void *);
extern s32 moby_play_sound_us(s32, s32, void *);
extern s32 coll_sphere_push(void *, s32, f32, void *);
extern s32 explosion_spawn_us(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_remove_us(void *);
extern void homing_shot_trail(struct Moby *);
extern u8 world_up_axis_tyhrranosis_us[] __attribute__((section(".sdata")));
extern s32 coll_query_mobys_tyhrranosis_us[];
extern struct Hero hero_us;
extern vu0_v4 hero_position_us;

/* Update for a flying shot. Mode 0 turns slowly toward its aim point and explodes on the first
   collision; modes 1 and 2 steer with a spring, damage the target moby on contact and also
   explode against the world. Otherwise it leaves a jet puff trail. */
void homing_l09_shot_update_us(struct Moby *a0) {
    struct HomingShotL09Vars *v;
    u8 *pos;
    s32 n;
    s32 i;
    f32 d;
    vu0_v4 old;
    vu0_v4 diff;
    u8 buf[32];
    vu0_v4 tgt;

    pos = &a0->position;
    v = a0->pvar;
    old = a0->position;
    if (v->unk_2F == 0) {
        vec_sub_ba(&diff, &a0->position, &v->position);
        if (v->no_turn == 0 && vec3_dot_us(a0->matrix, &diff) < 0.0f) {
            d = angle_sub_us(fast_atan2_us(v->position.x - a0->position.x,
                                            v->position.y - a0->position.y),
                              a0->rotation.z);
            if (d > (DEG_TO_RAD(30.0f) * NTSC_FRAME_TIME)) {
                d = DEG_TO_RAD(30.0f) * NTSC_FRAME_TIME;
            } else if (d < -(DEG_TO_RAD(30.0f) * NTSC_FRAME_TIME)) {
                d = -(DEG_TO_RAD(30.0f) * NTSC_FRAME_TIME);
            }
            a0->rotation.z = angle_add_us(a0->rotation.z, d);
        }
    } else {
        if (v->unk_2F == 1) {
            missile_spring_turn(pos, a0->matrix, &v->position, v->unk_28, 0.003f, 0.003f, world_up_axis_tyhrranosis_us, 0.0f, 0.0f, 0);
            matrix_to_angles_us(a0->matrix, &a0->rotation);
        } else {
            missile_spring_turn(pos, a0->matrix, &v->position, v->unk_28, 0.003f, 0.003f, world_up_axis_tyhrranosis_us, 0.0f, 7.0f, 0);
            matrix_to_angles_us(a0->matrix, &a0->rotation);
        }
    }
    vec_set_length_us(a0->matrix, a0->matrix, 1.0f);
    vec_scale_us(v, a0->matrix, v->unk_24);
    vec_add_ab(&a0->position, v, &a0->position);
    if (v->unk_2F == 0) {
        damage_info_fill_unpushed(buf, a0, v->no_turn ? 0x1090001 : 0x1010001, (f32)v->damage);
        if (coll_line_us(&old, &a0->position, 0, a0->parent, buf) != 0
            || ball_damage_us(&a0->position, 0, 0.1f, a0->parent, buf) != 0) {
            moby_play_sound_us(0, 0, a0);
            explosion_spawn_us(&a0->position, 0, 5, 5, 5, 5, 10, 1, 0.8f, 0.0f, 0.0f, 2.0f,
                0, 1, 0, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby_remove_us(a0);
        } else {
            goto miss;
        }
    } else {
        n = ball_damage_us(&a0->position, 1, 1.0f, a0, 0);
        if (n != 0) {
            for (i = 0; i < n; i++) {
                if (coll_query_mobys_tyhrranosis_us[i] == (s32)v->target) {
                    if (v->unk_2F == 2) {
                        vec_scale_us(&tgt, a0->parent->matrix, 10.0f);
                        tgt.w = 5627.9248f;
                    } else {
                        vec_scale_us(&tgt, a0->parent->matrix, 4.0f);
                        tgt.w = 5627.9248f;
                    }
                    damage_info_fill(&diff, a0, 1, (f32)v->damage, &tgt);
                    if (v->unk_2F == 2) {
                        hero_us.invulnerable_frames = 0;
                    }
                    damage_queue((void *)coll_query_mobys_tyhrranosis_us[i], &diff);
                    moby_play_sound_us(0, 0, a0);
                    explosion_spawn_us(&a0->position, 0, 5, 5, 5, 5, 10, 1, 0.8f, 0.0f, 0.0f, 2.0f,
                        0, 1, 0, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                        0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                    moby_remove_us(a0);
                    return;
                }
            }
        }
        if (coll_line_us(&old, &a0->position, 0, a0->parent, 0) != 0
            || coll_sphere_push(&a0->position, 0, 0.1f, a0->parent) != 0) {
            damage_info_fill_unpushed(&diff, a0, 0x10000, (f32)v->damage);
            ball_damage_us(&a0->position, 0, 1.7f, a0, &diff);
            moby_play_sound_us(0, 0, a0);
            explosion_spawn_us(&a0->position, 0, 5, 5, 5, 5, 10, 1, 0.8f, 0.0f, 0.0f, 2.0f,
                0, 1, 0, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby_remove_us(a0);
        } else {
            goto miss;
        }
    }
    return;
miss:
    if (v->target != 0 && ((struct Moby *)v->target)->oclass == 0 && v->unk_2F == 2) {
        v->position = hero_position_us;
    }
    homing_shot_trail(a0);
}
/* localdecomp:end func_L09_003E58D8 */
