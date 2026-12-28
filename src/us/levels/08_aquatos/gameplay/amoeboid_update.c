#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"
#include "pvars/aquatos.h"
#include "structs/aquatos_records.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"
#include "structs/cuboid.h"
#include "structs/particle.h"
#include "structs/enemy.h"

/* localdecomp:start func_L08_003A3118 */

extern u8 *moby_array_base_aquatos_us;
extern u8 *cuboids_aquatos_us;
extern f32 amoeboid_spit_speed_us;
__asm__(".extern D_L08_001DE2D8, 4");
extern u8 *particle_type_textures_aquatos_us[];
extern s32 hero_moby[];
extern u8 spark_zero_velocity_us[8];

extern s32 amoeboid_tick(void *);
extern s32 moby_substate_entered(struct Moby *);
extern s32 moby_state_entered(struct Moby *);
extern s32 rand_int_us(s32, s32);
extern s32 moby_is_triggered(void *);
extern struct DamageRecord *moby_damage_record_us(void *);
extern s32 timer_tick_short_us(void *);
extern s32 timer_tick_us(void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void alert_group_e81e0(s32, s32);
extern s32 enemy_knockback_update(struct Moby *, void *);
extern void amoeboid_die(void *m);
extern void moby_point_position_us(void *, s32, void *);
extern void moby_joint_matrix_us(struct Moby *, s32, void *);
extern void blast_pieces_spawn_us(struct Moby *owner, void *direction, f32 *position, f32 radius, f32 damage, s32 sparks,
                       s32 flashes, s32 smoke, f32 glow, f32 white, f32 cutoff, f32 scale, s32 sound,
                       f32 blast, s32 shake, s32 debris, s32 quality, u8 channels, s32 flags);
extern void *explosion_spawn_us(vu0_q *pos, s32 notify, s32 w20, s32 w24, s32 w28, s32 w2C, s16 h32, s16 h30,
                        f32 scale, f32 last, f32 f6C, f32 f68,
                        s16 h18, s16 h1C, s16 h1A, s16 h1E, s16 h16, s16 h3C, s32 w64, s32 owner,
                        s32 u0, s32 u1, s32 u2, s32 u3, s32 u4, s32 u5,
                        s32 w58, s32 w5C, s32 w60, s16 h36);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void moby_remove_us(void *);
extern void amoeboid_destroy_group_minions(void *);
extern void amoeboid_upkeep_us(void *);
extern f32 rand_angle_us(void);
extern f32 rand_range_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern s32 point_in_shape_group(void *, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 walker_step_facing_point(struct Moby *, void *);
extern s32 walker_step(void *, void *, f32);
extern f32 angle_approach(void *, f32, f32, f32, f32, void *, s32);
extern f32 fast_atan2_us(f32, f32);
extern f32 vec_distance_xy_us(void *, void *);
extern s32 walker_follow_path_by_index(struct Moby *, s32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 ball_damage_pushed(void *owner, f32 *start, f32 radius, s32 queryMode,
                             f32 distance, f32 scale, s32 first, s32 second, s32 mode);
extern void vec_jitter_us(void *, f32);
extern f32 rand_range_signed_us(f32, f32);
extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern f32 angle_add_us(f32, f32);
extern s32 walker_turn_towards(struct Moby *, f32);
extern s32 walker_step_with_params(struct Moby *, void *, s32, f32, f32, f32, f32);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern f32 approach_float_us(f32 *, f32, f32);
extern s32 anim_frame_reached_us(void *, f32);
extern void amoeboid_spit_us(struct Moby *, void *, void *, s32, s32, f32);
extern s32 particle_spawn_tuned_puff_us(void *, void *, f32, s32);
extern s32 ball_damage_pushed_at_joint(void *, s32, f32, s32, f32, f32, s32, s32, s32);

typedef struct {
    /* 0x00 */ s16 a;
    /* 0x02 */ s16 n;
    /* 0x04 */ u8 p[0xC];
    /* 0x10 */ s32 *list;
    /* 0x14 */ u8 q[0x1C];
} R30;
/* The level loader places count entries after the 0x30-byte header. */
typedef struct {
    s32 count;
    u8 pad4[0x2C];
    R30 entries[0];
} GroupTable;
extern u8 *level_areas_aquatos_us;


static inline R30 *rec_of(struct AmoeboidVars *st) {
    return (R30 *)(level_areas_aquatos_us + st->unk_334 * sizeof(R30) + sizeof(GroupTable));
}

static inline void restore_flags(struct RestoreFlagsRecord *a) {
    struct RestoreFlagsRecord5 *m = a->unk_24;
    a->unk_34 &= ~0x41;
    a->unk_34 |= m->unk_44 & 0x1000;
    a->collision = m->collision;
}

/* Update of an amoeboid: it waits, hops to its target, attacks, and splits or bursts when it is
   killed. */
void amoeboid_update_us(struct Moby *a) {
    AmoeboidUpdateView v90;
    AmoeboidUpdateView m[4];
    AmoeboidUpdateView vE0;
    AmoeboidUpdateView vF0;
    AmoeboidUpdateView v100;
    AmoeboidUpdateView v110;
    AmoeboidUpdateView v120;
    AmoeboidUpdateView v130;
    AmoeboidUpdateView v140;
    struct AmoeboidVars *st = a->pvar;
    s32 ok;
    s32 ok0;
    s32 t;
    s32 n2, n;
    u8 *p;
    Cuboid *q;
    Cuboid *q0;
    u8 *q6;
    struct Particle *e;
    u8 *rot;
    f32 ang, r, r2, d;

    if (amoeboid_tick(a) != 0) {
        moby_remove_us(a);
        return;
    }

    switch (a->behavior) {
    case 0:
        if (moby_substate_entered(a) != 0) {
            st->timer_2D6 = st->unk_34A != -1 ? st->unk_34A : rand_int_us(0, 40);
        }
        if (st->moby_index == -1) {
            ok0 = 1;
        } else {
            ok0 = moby_is_triggered(moby_array_base_aquatos_us + (st->moby_index << 8)) != 0;
        }
        if (st->moby_index2 != -1) {
            struct Moby *o = moby_array_base_aquatos_us + (st->moby_index2 << 8);
            struct DamageRecord *hp = moby_damage_record_us(o);
            if (o == 0 || o->state == 0xFE || o->state == 0xFD || (hp != 0 && hp->health <= 0.0f)) {
                ok0 = 1;
            } else ok0 = 0;
        }
        if (st->target_info.valid == 1 && ok0 && timer_tick_short_us(&st->timer_2D6) != 0) {
            moby_set_state(a, 4, 2);
            if (a->cur_seq != 5) {
                moby_anim_blend_us(a, 5, 0, 10);
            }
            if (st->path_index != -1) {
                moby_set_state(a, 3, -1);
            } else if (st->unk_338 == 1) {
                moby_set_state(a, 7, -1);
                if (a->cur_seq != 10) {
                    moby_anim_blend_us(a, 10, 0, 10);
                }
            } else if (rec_of(st)->n != 0) {
                moby_set_state(a, 6, -1);
            } else if (st->cuboid_index != -1) {
                moby_set_state(a, 5, -1);
            }
        } else if (st->alerted != 0 && timer_tick_short_us(&st->timer_2D6) != 0) {
            moby_set_state(a, 2, 1);
            st->alerted = 0;
            if (st->give_up_timer < 300) {
                st->give_up_timer = rand_int_us(480, 600);
            }
        }
        break;
    case 1:
        if (st->target_info.valid == 1) {
            moby_set_state(a, 4, 2);
        } else if (st->give_up_timer == 0) {
            moby_set_state(a, 1, 0);
        }
        break;
    case 2:
        restore_flags(a);
        if (st->target_info.valid != 1 && moby_substate_entered(a) == 0 && a->state != 10 && a->state != 12) {
            if (a->group != 0xFF) {
                alert_group_e81e0(a->group, 0);
            }
            if (a->cur_seq != 5) {
                moby_anim_blend_us(a, 5, 0, 10);
            }
            moby_set_state(a, 13, 0);
            st->give_up_timer = rand_int_us(580, 600);
        }
        break;
    case 3:
        t = enemy_knockback_update(a, &st->reaction);
        if (st->damage_record.health <= 0.0f) {
            amoeboid_die(a);
            moby_point_position_us(a, 2, &v90);
            blast_pieces_spawn_us(a, spark_zero_velocity_us, (f32 *)&v90, 0.0f, 0.0f, 10, 0, 0x10, 0.0f, 0.0f, 9.0f, 1.0f, -1,
                              0.0f, 0, 9, -1, 0, 0x1010001);
            explosion_spawn_us(&v90.q, 0, 0x19, 0x14, 0x14, 0x14, 0x19, 0, 1.25f, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby_play_sound_us(0, 0, a);
            moby_remove_us(a);
            return;
        }
        if (t & 2) {
            if (st->target_info.valid == 1) {
                moby_set_state(a, 4, 2);
                if (a->cur_seq != 5) {
                    moby_anim_blend_us(a, 5, 0, 10);
                }
                if (st->unk_338 == 1) {
                    moby_set_state(a, 7, -1);
                    if (a->cur_seq != 10) {
                        moby_anim_blend_us(a, 10, 0, 10);
                    }
                } else if (rec_of(st)->n != 0) {
                    moby_set_state(a, 6, -1);
                } else if (st->cuboid_index != -1) {
                    moby_set_state(a, 5, -1);
                }
            } else {
                moby_set_state(a, 2, 1);
                st->give_up_timer = rand_int_us(580, 600);
            }
        }
        break;
    }

    switch (a->state) {
    case 1:
        if ((a->anim_flags & 2) && st->unk_2DC == 0) {
            if (a->cur_seq != 5) {
                moby_anim_blend_us(a, 5, 0, 10);
            }
            moby_set_state(a, 13, -1);
        }
        break;
    case 13:
        if (moby_state_entered(a) != 0) {
            amoeboid_destroy_group_minions(a);
            ang = rand_angle_us();
            r = rand_range_us(4.0f, 8.0f);
            qzero(&st->target);
            st->target.x = fast_cos_us(ang) * r;
            st->target.y = fast_sin_us(ang) * r;
            vec_add_ab(&st->target, &st->target, &st->target2);
            if (st->zone != -1 && point_in_shape_group((&st->target), st->zone) == 0) {
                st->target = st->target2;
            }
            st->timer_304 = rand_int_us(300, 530);
            walker_set_params(a, 0.002777777845f, 0.06666667014f, (DEG_TO_RAD(260.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
        }
        if (st->unk_3D0 != 0) {
            walker_step_facing_point(a, (&st->target));
        } else {
            walker_step(a, &st->target, a->rotation.z);
            rot = &a->rotation.z;
            angle_approach(rot, fast_atan2_us(st->target.x - a->position.x, st->target.y - a->position.y),
                              (DEG_TO_RAD(260.0f) * NTSC_FRAME_TIME_SQUARED), (DEG_TO_RAD(260.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(60.0f) * NTSC_FRAME_TIME, st->top, 0);
        }
        if (vec_distance_xy_us(&a->position, (&st->target)) < 0.75f) {
            ang = rand_angle_us();
            r = rand_range_us(2.0f, 6.0f);
            qzero(&st->target);
            st->target.x = fast_cos_us(ang) * r;
            st->target.y = fast_sin_us(ang) * r;
            vec_add_ab(&st->target, &st->target, &st->target2);
            if (st->zone != -1 && point_in_shape_group((&st->target), st->zone) == 0) {
                st->target = st->target2;
            }
        }
        if (timer_tick_us(&st->timer_304) != 0) {
            if (a->cur_seq != 1) {
                moby_anim_blend_us(a, 1, 0, 10);
            }
            moby_set_state(a, 1, -1);
        }
        break;
    case 3:
        if (moby_state_entered(a) != 0) {
            amoeboid_destroy_group_minions(a);
            st->walker.flags |= 0x400;
            walker_set_params(a, 0.006666666828f, 0.1875000149f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        if (walker_follow_path_by_index(a, st->path_index) != 0
            || (vec_distance_xy_us(&a->position, &st->target_info.position) < 6.0f && st->target_info.target == hero_moby[0])) {
            st->path_index = -1;
            moby_set_state(a, 4, -1);
            if (rec_of(st)->n != 0) {
                moby_set_state(a, 6, -1);
            } else if (st->cuboid_index != -1) {
                moby_set_state(a, 5, -1);
            }
            if (st->unk_338 == 1) {
                moby_set_state(a, 7, -1);
                if (a->cur_seq != 10) {
                    moby_anim_blend_us(a, 10, 0, 10);
                }
            }
            st->walker.flags &= ~0x400;
            st->walker.boundary_path = st->unk_330;
        }
        break;
    case 7:
        if (moby_state_entered(a) != 0) {
            walker_set_params(a, 0.002777777845f, 0.03333333507f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        moby_joint_matrix_us(a, 0, m);
        {
        AmoeboidUpdateView *pv = &v90;
        v90.q = m[1].q;
        vE0.q = m[3].q;
        vec_set_length_us(&vF0, pv, -0.85f);
        vec_set_length_us(&v100, pv, -2.0f);
        vec_set_length_us(&v110, pv, -3.5f);
        vec_set_length_us(&v120, pv, -7.5f);
        }
        vec_add_ba(&vF0, &vF0, &vE0);
        vec_add_ba(&v100, &v100, &vE0);
        vec_add_ba(&v110, &v110, &vE0);
        vec_add_ab(&v120, &v120, &vE0);
        vF0.f[2] -= 0.1f;
        v100.f[2] -= 0.1f;
        vec_set_length_us(&v130, &m[1], -(rand_range_us(20.0f, 25.0f) * NTSC_FRAME_TIME));
        ball_damage_pushed(a, vF0.f, 0.5f, 0x10001, (f32)st->damage_record.damage2, 1.0f, 0, 1, 0);
        ball_damage_pushed(a, v100.f, 0.75f, 0x10001, (f32)st->damage_record.damage2, 1.0f, 0, 1, 0);
        ball_damage_pushed(a, v110.f, 0.75f, 0x10001, (f32)st->damage_record.damage2, 1.0f, 0, 1, 0);
        for (n = 0; n < 3; n++) {
            vec_jitter_us(&vE0, 0.1f);
            vec_jitter_us(&v130, 0.02f);
            r = rand_range_us(0.4f, 0.6f) * 210000.0f;
            r2 = rand_range_us(1.0f, 1.5f) * 210000.0f;
            particle_spawn_flame(&vE0, &v130, 10, 0x808080, 0x1E, 0x7F, 0x20, 0, r, r2, rand_range_signed_us(0.0f, 0.002f));
        }
        for (n2 = 2; n2 >= 0; n2--) {
            vec_jitter_us(&vE0, 0.1f);
            vec_jitter_us(&v130, 0.02f);
            r = rand_range_us(0.4f, 0.6f) * 210000.0f;
            r2 = rand_range_us(1.0f, 1.5f) * 210000.0f;
            e = particle_spawn_flame(&vE0, &v130, 10, 0x800000, 0x1E, 0x7F, 0x60, 0, r, r2, rand_range_signed_us(0.0f, 0.002f));
            if (e != 0) {
                e->texture = particle_type_textures_aquatos_us[0x5C / 4][0];
            }
        }
        if (vec_distance_xy_us((&a->position), (&st->target_info.position)) > 7.0f) {
            walker_step_facing_point(a, (&st->target_info.position));
        } else if (vec_distance_xy_us((&a->position), (&st->target_info.position)) < 6.0f) {
            v140.f[0] = fast_cos_us(angle_add_us(a->rotation.z, DEG_TO_RAD(180.0f))) * 6.0f;
            v140.f[1] = fast_sin_us(angle_add_us(a->rotation.z, DEG_TO_RAD(180.0f))) * 6.0f;
            v140.i[2] = 0;
            vec_add_ab(&v140, &v140, &a->position);
            walker_turn_towards(a, fast_atan2_us(st->target_info.position.x - a->position.x, st->target_info.position.y - a->position.y));
            walker_step_with_params(a, &v140, 0x10, fast_atan2_us(v140.f[0] - a->position.x, v140.f[1] - a->position.y), -1.0f, -1.0f, -1.0f);
        }
        break;
    case 4:
        if (moby_state_entered(a) != 0) {
            amoeboid_destroy_group_minions(a);
            walker_set_params(a, 0.004444444552f, 0.125f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        walker_step_facing_point(a, &st->target_info.position);
        if (vec_distance_xy_us(&a->position, &st->target_info.position) < 10.0f) {
            moby_set_state(a, 11, -1);
            if (a->cur_seq != 20) {
                moby_anim_blend_us(a, 20, 0, 10);
            }
            if (((struct Moby *)st->target_info.target)->oclass == 0x1969 && vec_distance_xy_us(&a->position, (u8 *)st->target_info.target + 0x10) < 5.0f) {
                moby_set_state(a, 9, -1);
                if (a->cur_seq != 9) {
                    moby_anim_blend_us(a, 9, 0, 6);
                }
            }
        }
        break;
    case 6:
        if (moby_state_entered(a) != 0) {
            amoeboid_destroy_group_minions(a);
            walker_set_params(a, 0.004444444552f, 0.125f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
            q0 = cuboids_aquatos_us + (*rec_of(st)->list << 7);
            *(vu0_q *)&st->target = *(vu0_q *)&q0->position;
            st->first_cuboid = q0;
            for (n2 = 0; n2 < ((GroupTable *)level_areas_aquatos_us)->entries[st->unk_334].n; n2++) {
                q6 = cuboids_aquatos_us + (((GroupTable *)level_areas_aquatos_us)->entries[st->unk_334].list[n2] << 7);
                d = vec_distance_xy_us(q6 + 0x30, &st->target_info.position);
                if ((vec_distance_xy_us((&st->target), &st->target_info.position) < d || vec_distance_xy_us((&a->position), (&st->target)) < 2.0f)
                    && vec_distance_xy_us((&a->position), q6 + 0x30) > 2.0f) {
                    *(vu0_q *)&st->target = *(vu0_q *)&((Cuboid *)q6)->position;
                    st->first_cuboid = q6;
                }
            }
            if (st->unk_340 != 0) {
                moby_set_state(a, 14, -1);
                if (a->cur_seq != 20) {
                    moby_anim_blend_us(a, 20, 0, 10);
                }
            }
        }
        if (fabs_asm(a->position.z - st->target.z) > 0.75f) {
            if (abs_asm(a->position.z - raycast_down_height_us(&a->position, 0, 0, 0.5f) > 0.75f)) {
                approach_float_us(&a->position.z, st->target.z, 0.03333333507f);
            }
        }
        walker_step_facing_point(a, (&st->target));
        if (vec_distance_xy_us((&a->position), (&st->target)) < 1.0f) {
            moby_set_state(a, 11, -1);
            if (a->cur_seq != 20) {
                moby_anim_blend_us(a, 20, 0, 10);
            }
        }
        break;
    case 14:
        if (moby_state_entered(a) != 0) {
            st->timer_348 = st->unk_344;
            amoeboid_destroy_group_minions(a);
        }
        if (fabs_asm(a->position.z - st->target.z) > 0.75f) {
            if (abs_asm(a->position.z - raycast_down_height_us(&a->position, 0, 0, 0.5f) > 0.75f)) {
                approach_float_us(&a->position.z, st->target.z, 0.03333333507f);
            }
        }
        walker_step_with_params(a, &st->target, 0x10, fast_atan2_us(st->target.x - a->position.x, st->target.y - a->position.y), -1.0f, -1.0f, -1.0f);
        walker_turn_towards(a, fast_atan2_us(st->target_info.position.x - a->position.x, st->target_info.position.y - a->position.y));
        if (a->group == 0xFF) {
            ok = 1;
        } else {
            ok = a->class_byte == 0;
        }
        if (timer_tick_short_us(&st->timer_348) != 0 && ok) {
            if (a->group != 0xFF) {
                alert_group_e81e0(a->group, 1);
            }
            a->anim_speed = 1.0f;
            moby_set_state(a, 15, -1);
            if (a->cur_seq != 22) {
                moby_anim_blend_us(a, 22, 0, 2);
            }
        }
        if (a->prev_seq == 3 && (a->anim_flags & 2) && a->cur_seq != 20) {
            moby_anim_blend_us(a, 20, 0, 6);
        }
        break;
    case 15:
        if (moby_state_entered(a) != 0) {
            amoeboid_destroy_group_minions(a);
        }
        if (fabs_asm(a->position.z - st->target.z) > 0.75f) {
            if (abs_asm(a->position.z - raycast_down_height_us(&a->position, 0, 0, 0.5f) > 0.75f)) {
                approach_float_us(&a->position.z, st->target.z, 0.03333333507f);
            }
        }
        walker_step_with_params(a, (&st->target), 0x10, fast_atan2_us(st->target.x - a->position.x, st->target.y - a->position.y), -1.0f, -1.0f, -1.0f);
        walker_turn_towards(a, fast_atan2_us(st->target_info.position.x - a->position.x, st->target_info.position.y - a->position.y));
        if (anim_frame_reached_us(a, 1.0f) != 0 && a->prev_seq == 22) {
            moby_point_position_us(a, 0, m);
            vec_sub_ab(&v90, &st->target_info.position, m);
            vec_set_length_us(&v90, &v90, amoeboid_spit_speed_us * NTSC_FRAME_TIME);
            amoeboid_spit_us(a, &v90, m, 0, 0, (f32)st->damage_record.damage);
        }
        if (a->anim_flags & 2) {
            if (a->group != 0xFF) {
                alert_group_e81e0(a->group, 0);
            }
            if (vec_distance_xy_us(&a->position, (&st->target)) < 1.0f) {
                moby_set_state(a, 11, -1);
                if (a->cur_seq != 20) {
                    moby_anim_blend_us(a, 20, 0, 10);
                }
            } else {
                moby_set_state(a, 14, -1);
                if (a->cur_seq != 20) {
                    moby_anim_blend_us(a, 20, 0, 10);
                }
            }
        }
        break;
    case 5:
        if (moby_state_entered(a) != 0) {
            amoeboid_destroy_group_minions(a);
            walker_set_params(a, 0.004444444552f, 0.125f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        p = cuboids_aquatos_us + (st->cuboid_index << 7) + 0x30;
        walker_step_facing_point(a, p);
        if (vec_distance_xy_us(&a->position, p) < 1.0f) {
            moby_set_state(a, 11, -1);
            if (a->cur_seq != 20) {
                moby_anim_blend_us(a, 20, 0, 10);
            }
            if (((struct Moby *)st->target_info.target)->oclass == 0x1969 && vec_distance_xy_us(&a->position, (u8 *)st->target_info.target + 0x10) < 5.0f) {
                moby_set_state(a, 9, -1);
                if (a->cur_seq != 9) {
                    moby_anim_blend_us(a, 9, 0, 6);
                }
            }
        }
        break;
    case 8:
        if (moby_state_entered(a) != 0) {
            amoeboid_destroy_group_minions(a);
            walker_set_params(a, 0.004444444552f, 0.125f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        v90.f[0] = fast_cos_us(angle_add_us(a->rotation.z, DEG_TO_RAD(180.0f))) * 6.0f;
        v90.f[1] = fast_sin_us(angle_add_us(a->rotation.z, DEG_TO_RAD(180.0f))) * 6.0f;
        v90.i[2] = 0;
        vec_add_ab(&v90, &v90, &a->position);
        walker_turn_towards(a, fast_atan2_us(st->target_info.position.x - a->position.x, st->target_info.position.y - a->position.y));
        walker_step_with_params(a, &v90, 0x10, fast_atan2_us(v90.f[0] - a->position.x, v90.f[1] - a->position.y), -1.0f, -1.0f, -1.0f);
        if (vec_distance_xy_us(&a->position, &st->target_info.position) > 6.0f || a->state_time >= 0xB5 || st->walker.blocked_frames >= 6) {
            moby_set_state(a, 11, -1);
            if (a->cur_seq != 20) {
                moby_anim_blend_us(a, 20, 0, 10);
            }
            if (((struct Moby *)st->target_info.target)->oclass == 0x1969 && vec_distance_xy_us(&a->position, (u8 *)st->target_info.target + 0x10) < 5.0f) {
                moby_set_state(a, 9, -1);
                if (a->cur_seq != 9) {
                    moby_anim_blend_us(a, 9, 0, 6);
                }
            }
        }
        break;
    case 9:
        walker_turn_towards(a, fast_atan2_us(st->target_info.position.x - a->position.x, st->target_info.position.y - a->position.y));
        if (a->anim_flags & 2) {
            moby_set_state(a, 10, -1);
            if (a->cur_seq != 10) {
                moby_anim_blend_us(a, 10, 0, 3);
            }
        }
        break;
    case 10:
        if (moby_state_entered(a) != 0) {
            amoeboid_destroy_group_minions(a);
        }
        walker_turn_towards(a, fast_atan2_us(st->target_info.position.x - a->position.x, st->target_info.position.y - a->position.y));
        moby_joint_matrix_us(a, 0, m);
        vE0.q = m[1].q;
        vec_set_length_us(&vE0, &vE0, -0.1333333403f);
        moby_point_position_us(a, 0, &v90);
        particle_spawn_tuned_puff_us(&v90, &vE0, 10.0f, 0);
        particle_spawn_tuned_puff_us(&v90, &vE0, 10.0f, 0);
        ball_damage_pushed_at_joint(a, 0, 1.5f, 0x10001, (f32)st->damage_record.damage2, 1.5f, 0, 1, 0);
        if (a->anim_flags & 2) {
            moby_set_state(a, 8, -1);
            if (a->cur_seq != 8) {
                moby_anim_blend_us(a, 8, 0, 15);
            }
        }
        break;
    case 11:
        if (moby_state_entered(a) != 0) {
            amoeboid_destroy_group_minions(a);
            st->timer_348 = st->unk_344;
        }
        if (st->first_cuboid != 0 && fabs_asm(a->position.z - ((AmoeboidVarsFirstCuboid *)st->first_cuboid)->target) > 0.75f) {
            if (abs_asm(a->position.z - raycast_down_height_us(&a->position, 0, 0, 0.5f) > 0.75f)) {
                approach_float_us(&a->position.z, ((AmoeboidVarsFirstCuboid *)st->first_cuboid)->target, 0.03333333507f);
            }
        }
        if (st->cuboid_index != -1) {
            q = cuboids_aquatos_us + (st->cuboid_index << 7);
            if (fabs_asm(a->position.z - q->position.z) > 0.5f && fabs_asm(a->position.z - q->position.z) > 0.75f) {
                if (abs_asm(a->position.z - raycast_down_height_us(&a->position, 0, 0, 0.5f) > 0.75f)) {
                    approach_float_us(&a->position.z, q->position.z, 0.03333333507f);
                }
            }
        }
        walker_turn_towards(a, fast_atan2_us(st->target_info.position.x - a->position.x, st->target_info.position.y - a->position.y));
        if (a->group == 0xFF) {
            ok = 1;
        } else {
            ok = a->class_byte == 0;
        }
        if (timer_tick_short_us(&st->timer_348) != 0 && ok) {
            if (a->group != 0xFF) {
                alert_group_e81e0(a->group, 1);
            }
            moby_set_state(a, 12, -1);
            if (a->cur_seq != 22) {
                moby_anim_blend_us(a, 22, 0, 2);
            }
        }
        break;
    case 12:
        if (moby_state_entered(a) != 0) {
            amoeboid_destroy_group_minions(a);
            if (a->cur_seq != 22) {
                moby_anim_blend_us(a, 22, 0, 2);
            }
        }
        if (anim_frame_reached_us(a, 1.0f) != 0 && a->prev_seq == 22) {
            moby_point_position_us(a, 0, m);
            vec_sub_ab(&v90, &st->target_info.position, m);
            vec_set_length_us(&v90, &v90, amoeboid_spit_speed_us * NTSC_FRAME_TIME);
            amoeboid_spit_us(a, &v90, m, 0, 0, 5.0f);
        }
        if (st->first_cuboid != 0) {
            if (fabs_asm(a->position.z - ((AmoeboidVarsFirstCuboid *)st->first_cuboid)->target) > 1.5f && fabs_asm(a->position.z - ((AmoeboidVarsFirstCuboid *)st->first_cuboid)->target) > 0.75f) {
                if (abs_asm(a->position.z - raycast_down_height_us(&a->position, 0, 0, 0.5f) > 0.75f)) {
                    approach_float_us(&a->position.z, ((AmoeboidVarsFirstCuboid *)st->first_cuboid)->target, 0.03333333507f);
                }
            }
        }
        if (st->cuboid_index != -1) {
            q = cuboids_aquatos_us + (st->cuboid_index << 7);
            if (fabs_asm(a->position.z - q->position.z) > 0.5f && fabs_asm(a->position.z - q->position.z) > 0.75f) {
                if (abs_asm(a->position.z - raycast_down_height_us(&a->position, 0, 0, 0.5f) > 0.75f)) {
                    approach_float_us(&a->position.z, q->position.z, 0.03333333507f);
                }
            }
        }
        walker_turn_towards(a, fast_atan2_us(st->target_info.position.x - a->position.x, st->target_info.position.y - a->position.y));
        if (a->anim_flags & 2) {
            if (a->group != 0xFF) {
                alert_group_e81e0(a->group, 0);
            }
            moby_set_state(a, 4, -1);
            if (a->cur_seq != 5) {
                moby_anim_blend_us(a, 5, 0, 15);
            }
            if (vec_distance_xy_us((&a->position), &st->target_info.position) < 7.0f) {
                moby_set_state(a, 8, -1);
                if (a->cur_seq != 8) {
                    moby_anim_blend_us(a, 8, 0, 15);
                }
            }
            if (st->cuboid_index != -1) {
                if (vec_distance_xy_us((&a->position), cuboids_aquatos_us + (st->cuboid_index << 7) + 0x30) < 1.5f) {
                    moby_set_state(a, 11, -1);
                    if (a->cur_seq != 20) {
                        moby_anim_blend_us(a, 20, 0, 10);
                    }
                } else {
                    if (a->cur_seq != 5) {
                        moby_anim_blend_us(a, 5, 0, 15);
                    }
                    moby_set_state(a, 5, -1);
                }
            }
            if (rec_of(st)->n != 0) {
                moby_set_state(a, 6, -1);
            }
        }
        break;
    }
    amoeboid_upkeep_us(a);
}
/* localdecomp:end func_L08_003A3118 */
