#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_08.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "pvars/aquatos.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"
#include "structs/cuboid.h"
#include "structs/particle.h"
#include "structs/enemy.h"

typedef struct {
    u8 unk_00[0x24];
    f32 unk_24;
} AmoeboidClass;
typedef struct {
    /* 0x000 */ u8  unk_00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ f32  walker_radius;
    /* 0x074 */ f32  clearance;
    /* 0x078 */ f32  step_up;
    /* 0x07C */ f32  step_down;
    /* 0x080 */ f32  max_slope;
    /* 0x084 */ u8  unk_84[0x18];
    /* 0x09C */ s32  unk_9C;
    /* 0x0A0 */ f32  turn_limit;
    /* 0x0A4 */ u8  unk_A4[0x4];
    /* 0x0A8 */ s32  walker_flags;
    /* 0x0AC */ u8  unk_AC[0xB4];
    /* 0x160 */ struct HitReaction reaction;
    /* 0x220 */ u8 unk_220[0xBC];
    /* 0x2DC */ s32  unk_2DC;
    /* 0x2E0 */ vu0_v4  home_position;
    /* 0x2F0 */ u8  unk_2F0[0x20];
    /* 0x310 */ f32  angle;
    /* 0x314 */ u8  unk_314[0x10];
    /* 0x324 */ s32  unk_324;
    /* 0x328 */ u8  unk_328[0x4];
    /* 0x32C */ s32  unk_32C;
    /* 0x330 */ u8  unk_330[0x1C];
    /* 0x34C */ s32  unk_34C;
} AmoeboidInitVars;

/* localdecomp:start func_L08_003A4E60 */

extern u8 *moby_array;
extern u8 *cuboids;
extern u8 *level_areas;
extern f32 amoeboid_spit_speed;
__asm__(".extern D_L08_001DE298, 4");
extern u8 *particle_type_textures[];
extern s32 hero_moby[];
extern u8 spark_zero_velocity[8];

extern s32 amoeboid_tick();
extern s32 moby_substate_entered(struct Moby *);
extern s32 moby_state_entered(struct Moby *);
extern s32 rand_int(s32, s32);
extern s32 moby_is_triggered();
extern struct DamageRecord *moby_damage_record(void *);
extern s32 timer_tick_short(void *);
extern s32 timer_tick(void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void alert_group_e81e0(s32, s32);
extern s32 enemy_knockback_update(struct Moby *, void *);
extern void amoeboid_die(void *m);
extern void moby_point_position(void *, s32, void *);
extern void moby_joint_matrix(struct Moby *, s32, void *);
extern void blast_pieces_spawn(struct Moby *owner, void *direction, f32 *position, f32 radius, f32 damage, s32 sparks,
                       s32 flashes, s32 smoke, f32 glow, f32 white, f32 cutoff, f32 scale, s32 sound,
                       f32 blast, s32 shake, s32 debris, s32 quality, u8 channels, s32 flags);
extern void *explosion_spawn(void *pos, s32 notify, s32 w20, s32 w24, s32 w28, s32 w2C, s16 h32, s16 h30,
                        f32 scale, f32 last, f32 f6C, f32 f68,
                        s16 h18, s16 h1C, s16 h1A, s16 h1E, s16 h16, s16 h3C, s32 w64, s32 owner,
                        s32 u0, s32 u1, s32 u2, s32 u3, s32 u4, s32 u5,
                        s32 w58, s32 w5C, s32 w60, s16 h36);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_remove(void *);
extern void amoeboid_destroy_group_minions();
extern void amoeboid_upkeep(void *);
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 point_in_shape_group(void *, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void walker_step_facing_point(struct Moby *, void *);
extern void walker_step(f32, struct Moby *, void *);
extern void angle_approach(void *, f32, f32, f32, f32, void *, s32);
extern f32 fast_atan2(f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern s32 walker_follow_path_by_index(struct Moby *, s32);
extern void vec_set_length(void *, void *, f32);
extern s32 ball_damage_pushed(struct Moby *, void *, f32, s32, f32, f32, s32, s32, s32);
extern void vec_jitter(void *, f32);
extern f32 rand_range_signed(f32, f32);
extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern f32 angle_add(f32, f32);
extern s32 walker_turn_towards(struct Moby *, f32);
extern void walker_step_with_params(struct Moby *, void *, s32, f32, f32, f32, f32);
extern f32 raycast_down_height_front(f32, void *, s32, s32);
extern void approach_float(void *, f32, f32);
extern s32 anim_frame_reached(f32, struct Moby *);
extern void amoeboid_spit(struct Moby *, void *, void *, s32, s32, f32);
extern s32 particle_spawn_tuned_puff(void *, void *, f32, s32);
extern s32 ball_damage_pushed_at_joint(f32, f32, f32, struct Moby *, s32, s32, s32, s32, s32);


typedef struct {
    /* 0x00 */ s16 a;
    /* 0x02 */ s16 n;
    /* 0x04 */ u8 p[0xC];
    /* 0x10 */ s32 *list;
    /* 0x14 */ u8 q[0x1C];
} R30;
/*
 * Returns the 0x30-byte record selected by the index at pvars +0x334, counting from the second
 * record of the table. Aquatos boss state machine.
 */
static inline R30 *rec_of(struct AmoeboidVars *pvars) { return (R30 *)level_areas + pvars->unk_334 + 1; }
#define REC(st) rec_of(st)
typedef struct {
    /* 0x00 */ R30 unk_00;
    /* 0x30 */ R30 r[1];
} RT2;

/*
 * Restores the moby's collision word from its class and resets the bits 0x41 and 0x1000 of its
 * mode flags to the class's values.
 */
static inline void restore_flags(struct Moby *moby) {
    struct MobyClass *moby_class = moby->pclass;
    moby->mode_flags &= ~0x41;
    moby->mode_flags |= moby_class->mode_flags & 0x1000;
    moby->collision = moby_class->collision;
}

/* Update of an amoeboid: it waits, hops to its target, attacks, and splits or bursts when it is
   killed. */
void amoeboid_update(struct Moby *moby) {
    AmoeboidUpdateView v90;
    AmoeboidUpdateView joint_matrix[4];
    AmoeboidUpdateView vE0;
    AmoeboidUpdateView vF0;
    AmoeboidUpdateView v100;
    AmoeboidUpdateView v110;
    AmoeboidUpdateView v120;
    AmoeboidUpdateView flame_velocity;
    AmoeboidUpdateView point_ahead;
    struct AmoeboidVars *pvars = moby->pvar;
    s32 may_attack;
    s32 wait_over;
    s32 hit_flags;
    s32 n2, n;
    u8 *patrol_point;
    Cuboid *cuboid;
    Cuboid *first_cuboid;
    u8 *next_cuboid;
    struct Particle *particle;
    u8 *yaw;
    f32 angle, r, r2, distance;

    if (amoeboid_tick(moby) != 0) {
        moby_remove(moby);
        return;
    }

    switch (moby->behavior) {
    case 0:
        if (moby_substate_entered(moby) != 0) {
            pvars->timer_2D6 = pvars->unk_34A != -1 ? (pvars->unk_34A * 5 + 2) / 6 : (rand_int(0, 40) * 5 + 2) / 6;
        }
        if (pvars->moby_index == -1) {
            wait_over = 1;
        } else {
            wait_over = moby_is_triggered(moby_array + (pvars->moby_index << 8)) != 0;
        }
        if (pvars->moby_index2 != -1) {
            struct Moby *o = moby_array + (pvars->moby_index2 << 8);
            struct DamageRecord *hp = moby_damage_record(o);
            if (o == 0 || o->state == 0xFE || o->state == 0xFD || (hp != 0 && hp->health <= 0.0f)) {
                wait_over = 1;
            } else wait_over = 0;
        }
        if (pvars->target_info.valid == 1 && wait_over && timer_tick_short(&pvars->timer_2D6) != 0) {
            moby_set_state(moby, 4, 2);
            if (moby->cur_seq != 5) {
                moby_anim_blend(moby, 5, 0, 8);
            }
            if (pvars->path_index != -1) {
                moby_set_state(moby, 3, -1);
            } else if (pvars->unk_338 == 1) {
                moby_set_state(moby, 7, -1);
                if (moby->cur_seq != 10) {
                    moby_anim_blend(moby, 10, 0, 8);
                }
            } else if (REC(pvars)->n != 0) {
                moby_set_state(moby, 6, -1);
            } else if (pvars->cuboid_index != -1) {
                moby_set_state(moby, 5, -1);
            }
        } else if (pvars->alerted != 0 && timer_tick_short(&pvars->timer_2D6) != 0) {
            moby_set_state(moby, 2, 1);
            pvars->alerted = 0;
            if (pvars->give_up_timer < 250) {
                pvars->give_up_timer = (rand_int(480, 600) * 5 + 2) / 6;
            }
        }
        break;
    case 1:
        if (pvars->target_info.valid == 1) {
            moby_set_state(moby, 4, 2);
        } else if (pvars->give_up_timer == 0) {
            moby_set_state(moby, 1, 0);
        }
        break;
    case 2:
        restore_flags(moby);
        if (pvars->target_info.valid != 1 && moby_substate_entered(moby) == 0 && moby->state != 10 && moby->state != 12) {
            if (moby->group != 0xFF) {
                alert_group_e81e0(moby->group, 0);
            }
            if (moby->cur_seq != 5) {
                moby_anim_blend(moby, 5, 0, 8);
            }
            moby_set_state(moby, 13, 0);
            pvars->give_up_timer = (rand_int(580, 600) * 5 + 2) / 6;
        }
        break;
    case 3:
        hit_flags = enemy_knockback_update(moby, &pvars->reaction);
        if (pvars->damage_record.health <= 0.0f) {
            amoeboid_die(moby);
            moby_point_position(moby, 2, &v90);
            blast_pieces_spawn(moby, spark_zero_velocity, (f32 *)&v90, 0.0f, 0.0f, 10, 0, 0x10, 0.0f, 0.0f, 9.0f, 1.0f, -1,
                              0.0f, 0, 9, -1, 0, 0x1010001);
            explosion_spawn(&v90, 0, 0x19, 0x14, 0x14, 0x14, 0x19, 0, 1.25f, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby_play_sound(0, 0, moby);
            moby_remove(moby);
            return;
        }
        if (hit_flags & 2) {
            if (pvars->target_info.valid == 1) {
                moby_set_state(moby, 4, 2);
                if (moby->cur_seq != 5) {
                    moby_anim_blend(moby, 5, 0, 8);
                }
                if (pvars->unk_338 == 1) {
                    moby_set_state(moby, 7, -1);
                    if (moby->cur_seq != 10) {
                        moby_anim_blend(moby, 10, 0, 8);
                    }
                } else if (REC(pvars)->n != 0) {
                    moby_set_state(moby, 6, -1);
                } else if (pvars->cuboid_index != -1) {
                    moby_set_state(moby, 5, -1);
                }
            } else {
                moby_set_state(moby, 2, 1);
                pvars->give_up_timer = (rand_int(580, 600) * 5 + 2) / 6;
            }
        }
        break;
    }

    switch (moby->state) {
    case 1:
        if ((moby->anim_flags & 2) && pvars->unk_2DC == 0) {
            if (moby->cur_seq != 5) {
                moby_anim_blend(moby, 5, 0, 8);
            }
            moby_set_state(moby, 13, -1);
        }
        break;
    case 13:
        if (moby_state_entered(moby) != 0) {
            amoeboid_destroy_group_minions(moby);
            angle = rand_angle();
            r = rand_range(4.0f, 8.0f);
            qzero(&pvars->target);
            pvars->target.x = fast_cos(angle) * r;
            pvars->target.y = fast_sin(angle) * r;
            vec_add_ab(&pvars->target, &pvars->target, &pvars->target2);
            if (pvars->zone != -1 && point_in_shape_group((&pvars->target), pvars->zone) == 0) {
                pvars->target = pvars->target2;
            }
            pvars->timer_304 = rand_int(300, 530);
            walker_set_params(moby, 0.004f, 0.080000006f, 0.0018151426f, 0.12566371f);
        }
        if (pvars->unk_3D0 != 0) {
            walker_step_facing_point(moby, (&pvars->target));
        } else {
            walker_step(moby->rotation.z, moby, (&pvars->target));
            yaw = &moby->rotation.z;
            angle_approach(yaw, fast_atan2(pvars->target.x - moby->position.x, pvars->target.y - moby->position.y),
                              0.0018151426f, 0.0018151426f, 0.020943953f, pvars->top, 0);
        }
        if (vec_distance_xy(&moby->position, (&pvars->target)) < 0.75f) {
            angle = rand_angle();
            r = rand_range(2.0f, 6.0f);
            qzero(&pvars->target);
            pvars->target.x = fast_cos(angle) * r;
            pvars->target.y = fast_sin(angle) * r;
            vec_add_ab(&pvars->target, &pvars->target, &pvars->target2);
            if (pvars->zone != -1 && point_in_shape_group((&pvars->target), pvars->zone) == 0) {
                pvars->target = pvars->target2;
            }
        }
        if (timer_tick(&pvars->timer_304) != 0) {
            if (moby->cur_seq != 1) {
                moby_anim_blend(moby, 1, 0, 8);
            }
            moby_set_state(moby, 1, -1);
        }
        break;
    case 3:
        if (moby_state_entered(moby) != 0) {
            amoeboid_destroy_group_minions(moby);
            pvars->walker.flags |= 0x400;
            walker_set_params(moby, 0.0096f, 0.22500001f, 0.010053097f, 0.25132743f);
        }
        if (walker_follow_path_by_index(moby, pvars->path_index) != 0
            || (vec_distance_xy(&moby->position, &pvars->target_info.position) < 6.0f && pvars->target_info.target == hero_moby[0])) {
            pvars->path_index = -1;
            moby_set_state(moby, 4, -1);
            if (REC(pvars)->n != 0) {
                moby_set_state(moby, 6, -1);
            } else if (pvars->cuboid_index != -1) {
                moby_set_state(moby, 5, -1);
            }
            if (pvars->unk_338 == 1) {
                moby_set_state(moby, 7, -1);
                if (moby->cur_seq != 10) {
                    moby_anim_blend(moby, 10, 0, 8);
                }
            }
            pvars->walker.flags &= ~0x400;
            pvars->walker.boundary_path = pvars->unk_330;
        }
        break;
    case 7:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.004f, 0.040000003f, 0.010053097f, 0.25132743f);
        }
        moby_joint_matrix(moby, 0, joint_matrix);
        {
        AmoeboidUpdateView *pv = &v90;
        v90.q = joint_matrix[1].q;
        vE0.q = joint_matrix[3].q;
        vec_set_length(&vF0, pv, -0.85f);
        vec_set_length(&v100, pv, -2.0f);
        vec_set_length(&v110, pv, -3.5f);
        vec_set_length(&v120, pv, -7.5f);
        }
        vec_add_ba(&vF0, &vF0, &vE0);
        vec_add_ba(&v100, &v100, &vE0);
        vec_add_ba(&v110, &v110, &vE0);
        vec_add_ab(&v120, &v120, &vE0);
        vF0.f[2] -= 0.1f;
        v100.f[2] -= 0.1f;
        vec_set_length(&flame_velocity, &joint_matrix[1], -(rand_range(20.0f, 25.0f) * 0.020000001f));
        ball_damage_pushed(moby, &vF0, 0.5f, 0x10001, (f32)pvars->damage_record.damage2, 1.0f, 0, 1, 0);
        ball_damage_pushed(moby, &v100, 0.75f, 0x10001, (f32)pvars->damage_record.damage2, 1.0f, 0, 1, 0);
        ball_damage_pushed(moby, &v110, 0.75f, 0x10001, (f32)pvars->damage_record.damage2, 1.0f, 0, 1, 0);
        for (n = 0; n < 3; n++) {
            vec_jitter(&vE0, 0.1f);
            vec_jitter(&flame_velocity, 0.02f);
            r = rand_range(0.4f, 0.6f) * 210000.0f;
            r2 = rand_range(1.0f, 1.5f) * 210000.0f;
            particle_spawn_flame(&vE0, &flame_velocity, 8, 0x808080, 0x1E, 0x7F, 0x20, 0, r, r2, rand_range_signed(0.0f, 0.002f));
        }
        for (n2 = 2; n2 >= 0; n2--) {
            vec_jitter(&vE0, 0.1f);
            vec_jitter(&flame_velocity, 0.02f);
            r = rand_range(0.4f, 0.6f) * 210000.0f;
            r2 = rand_range(1.0f, 1.5f) * 210000.0f;
            particle = particle_spawn_flame(&vE0, &flame_velocity, 8, 0x800000, 0x1E, 0x7F, 0x60, 0, r, r2, rand_range_signed(0.0f, 0.002f));
            if (particle != 0) {
                particle->texture = particle_type_textures[0x5C / 4][0];
            }
        }
        if (vec_distance_xy((&moby->position), (&pvars->target_info.position)) > 7.0f) {
            walker_step_facing_point(moby, (&pvars->target_info.position));
        } else if (vec_distance_xy((&moby->position), (&pvars->target_info.position)) < 6.0f) {
            point_ahead.f[0] = fast_cos(angle_add(moby->rotation.z, 3.1415927f)) * 6.0f;
            point_ahead.f[1] = fast_sin(angle_add(moby->rotation.z, 3.1415927f)) * 6.0f;
            point_ahead.i[2] = 0;
            vec_add_ab(&point_ahead, &point_ahead, &moby->position);
            walker_turn_towards(moby, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y));
            walker_step_with_params(moby, &point_ahead, 0x10, fast_atan2(point_ahead.f[0] - moby->position.x, point_ahead.f[1] - moby->position.y), -1.0f, -1.0f, -1.0f);
        }
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            amoeboid_destroy_group_minions(moby);
            walker_set_params(moby, 0.0064000003f, 0.15f, 0.010053097f, 0.25132743f);
        }
        walker_step_facing_point(moby, &pvars->target_info.position);
        if (vec_distance_xy(&moby->position, &pvars->target_info.position) < 10.0f) {
            moby_set_state(moby, 11, -1);
            if (moby->cur_seq != 20) {
                moby_anim_blend(moby, 20, 0, 8);
            }
            if (((struct Moby *)pvars->target_info.target)->oclass == 0x1969 && vec_distance_xy(&moby->position, (u8 *)pvars->target_info.target + 0x10) < 5.0f) {
                moby_set_state(moby, 9, -1);
                if (moby->cur_seq != 9) {
                    moby_anim_blend(moby, 9, 0, 5);
                }
            }
        }
        break;
    case 6:
        if (moby_state_entered(moby) != 0) {
            amoeboid_destroy_group_minions(moby);
            walker_set_params(moby, 0.0064000003f, 0.15f, 0.010053097f, 0.25132743f);
            first_cuboid = cuboids + (*REC(pvars)->list << 7);
            *(vu0_q *)&pvars->target = *(vu0_q *)&first_cuboid->position;
            pvars->first_cuboid = first_cuboid;
            for (n2 = 0; n2 < ((RT2 *)level_areas)->r[pvars->unk_334].n; n2++) {
                next_cuboid = cuboids + (((RT2 *)level_areas)->r[pvars->unk_334].list[n2] << 7);
                distance = vec_distance_xy(next_cuboid + 0x30, &pvars->target_info.position);
                if ((vec_distance_xy((&pvars->target), &pvars->target_info.position) < distance || vec_distance_xy((&moby->position), (&pvars->target)) < 2.0f)
                    && vec_distance_xy((&moby->position), next_cuboid + 0x30) > 2.0f) {
                    *(vu0_q *)&pvars->target = *(vu0_q *)&((Cuboid *)next_cuboid)->position;
                    pvars->first_cuboid = next_cuboid;
                }
            }
            if (pvars->unk_340 != 0) {
                moby_set_state(moby, 14, -1);
                if (moby->cur_seq != 20) {
                    moby_anim_blend(moby, 20, 0, 8);
                }
            }
        }
        if (fabs_asm(moby->position.z - pvars->target.z) > 0.75f) {
            if (abs_asm(moby->position.z - raycast_down_height_front(0.5f, (&moby->position), 0, 0) > 0.75f)) {
                approach_float(&moby->position.z, pvars->target.z, 0.040000003f);
            }
        }
        walker_step_facing_point(moby, (&pvars->target));
        if (vec_distance_xy((&moby->position), (&pvars->target)) < 1.0f) {
            moby_set_state(moby, 11, -1);
            if (moby->cur_seq != 20) {
                moby_anim_blend(moby, 20, 0, 8);
            }
        }
        break;
    case 14:
        if (moby_state_entered(moby) != 0) {
            pvars->timer_348 = (pvars->unk_344 * 5 + 2) / 6;
            amoeboid_destroy_group_minions(moby);
        }
        if (fabs_asm(moby->position.z - pvars->target.z) > 0.75f) {
            if (abs_asm(moby->position.z - raycast_down_height_front(0.5f, &moby->position, 0, 0) > 0.75f)) {
                approach_float(&moby->position.z, pvars->target.z, 0.040000003f);
            }
        }
        walker_step_with_params(moby, &pvars->target, 0x10, fast_atan2(pvars->target.x - moby->position.x, pvars->target.y - moby->position.y), -1.0f, -1.0f, -1.0f);
        walker_turn_towards(moby, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y));
        if (moby->group == 0xFF) {
            may_attack = 1;
        } else {
            may_attack = moby->class_byte == 0;
        }
        if (timer_tick_short(&pvars->timer_348) != 0 && may_attack) {
            if (moby->group != 0xFF) {
                alert_group_e81e0(moby->group, 1);
            }
            moby->anim_speed = 1.0f;
            moby_set_state(moby, 15, -1);
            if (moby->cur_seq != 22) {
                moby_anim_blend(moby, 22, 0, 2);
            }
        }
        if (moby->prev_seq == 3 && (moby->anim_flags & 2) && moby->cur_seq != 20) {
            moby_anim_blend(moby, 20, 0, 5);
        }
        break;
    case 15:
        if (moby_state_entered(moby) != 0) {
            amoeboid_destroy_group_minions(moby);
        }
        if (fabs_asm(moby->position.z - pvars->target.z) > 0.75f) {
            if (abs_asm(moby->position.z - raycast_down_height_front(0.5f, &moby->position, 0, 0) > 0.75f)) {
                approach_float(&moby->position.z, pvars->target.z, 0.040000003f);
            }
        }
        walker_step_with_params(moby, (&pvars->target), 0x10, fast_atan2(pvars->target.x - moby->position.x, pvars->target.y - moby->position.y), -1.0f, -1.0f, -1.0f);
        walker_turn_towards(moby, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y));
        if (anim_frame_reached(1.0f, moby) != 0 && moby->prev_seq == 22) {
            moby_point_position(moby, 0, joint_matrix);
            vec_sub_ab(&v90, &pvars->target_info.position, joint_matrix);
            vec_set_length(&v90, &v90, amoeboid_spit_speed * 0.020000001f);
            amoeboid_spit(moby, &v90, joint_matrix, 0, 0, (f32)pvars->damage_record.damage);
        }
        if (moby->anim_flags & 2) {
            if (moby->group != 0xFF) {
                alert_group_e81e0(moby->group, 0);
            }
            if (vec_distance_xy(&moby->position, (&pvars->target)) < 1.0f) {
                moby_set_state(moby, 11, -1);
                if (moby->cur_seq != 20) {
                    moby_anim_blend(moby, 20, 0, 8);
                }
            } else {
                moby_set_state(moby, 14, -1);
                if (moby->cur_seq != 20) {
                    moby_anim_blend(moby, 20, 0, 8);
                }
            }
        }
        break;
    case 5:
        if (moby_state_entered(moby) != 0) {
            amoeboid_destroy_group_minions(moby);
            walker_set_params(moby, 0.0064000003f, 0.15f, 0.010053097f, 0.25132743f);
        }
        patrol_point = cuboids + (pvars->cuboid_index << 7) + 0x30;
        walker_step_facing_point(moby, patrol_point);
        if (vec_distance_xy(&moby->position, patrol_point) < 1.0f) {
            moby_set_state(moby, 11, -1);
            if (moby->cur_seq != 20) {
                moby_anim_blend(moby, 20, 0, 8);
            }
            if (((struct Moby *)pvars->target_info.target)->oclass == 0x1969 && vec_distance_xy(&moby->position, (u8 *)pvars->target_info.target + 0x10) < 5.0f) {
                moby_set_state(moby, 9, -1);
                if (moby->cur_seq != 9) {
                    moby_anim_blend(moby, 9, 0, 5);
                }
            }
        }
        break;
    case 8:
        if (moby_state_entered(moby) != 0) {
            amoeboid_destroy_group_minions(moby);
            walker_set_params(moby, 0.0064000003f, 0.15f, 0.010053097f, 0.25132743f);
        }
        v90.f[0] = fast_cos(angle_add(moby->rotation.z, 3.1415927f)) * 6.0f;
        v90.f[1] = fast_sin(angle_add(moby->rotation.z, 3.1415927f)) * 6.0f;
        v90.i[2] = 0;
        vec_add_ab(&v90, &v90, &moby->position);
        walker_turn_towards(moby, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y));
        walker_step_with_params(moby, &v90, 0x10, fast_atan2(v90.f[0] - moby->position.x, v90.f[1] - moby->position.y), -1.0f, -1.0f, -1.0f);
        if (vec_distance_xy(&moby->position, &pvars->target_info.position) > 6.0f || moby->state_time >= 0x97 || pvars->walker.blocked_frames >= 5) {
            moby_set_state(moby, 11, -1);
            if (moby->cur_seq != 20) {
                moby_anim_blend(moby, 20, 0, 8);
            }
            if (((struct Moby *)pvars->target_info.target)->oclass == 0x1969 && vec_distance_xy(&moby->position, (u8 *)pvars->target_info.target + 0x10) < 5.0f) {
                moby_set_state(moby, 9, -1);
                if (moby->cur_seq != 9) {
                    moby_anim_blend(moby, 9, 0, 5);
                }
            }
        }
        break;
    case 9:
        walker_turn_towards(moby, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y));
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 10, -1);
            if (moby->cur_seq != 10) {
                moby_anim_blend(moby, 10, 0, 2);
            }
        }
        break;
    case 10:
        if (moby_state_entered(moby) != 0) {
            amoeboid_destroy_group_minions(moby);
        }
        walker_turn_towards(moby, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y));
        moby_joint_matrix(moby, 0, joint_matrix);
        vE0.q = joint_matrix[1].q;
        vec_set_length(&vE0, &vE0, -0.16000001f);
        moby_point_position(moby, 0, &v90);
        particle_spawn_tuned_puff(&v90, &vE0, 10.0f, 0);
        particle_spawn_tuned_puff(&v90, &vE0, 10.0f, 0);
        ball_damage_pushed_at_joint(1.5f, (f32)pvars->damage_record.damage2, 1.5f, moby, 0, 0x10001, 0, 1, 0);
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 8, -1);
            if (moby->cur_seq != 8) {
                moby_anim_blend(moby, 8, 0, 12);
            }
        }
        break;
    case 11:
        if (moby_state_entered(moby) != 0) {
            amoeboid_destroy_group_minions(moby);
            pvars->timer_348 = (pvars->unk_344 * 5 + 2) / 6;
        }
        if (pvars->first_cuboid != 0 && fabs_asm(moby->position.z - ((AmoeboidVarsFirstCuboid *)pvars->first_cuboid)->target) > 0.75f) {
            if (abs_asm(moby->position.z - raycast_down_height_front(0.5f, &moby->position, 0, 0) > 0.75f)) {
                approach_float(&moby->position.z, ((AmoeboidVarsFirstCuboid *)pvars->first_cuboid)->target, 0.040000003f);
            }
        }
        if (pvars->cuboid_index != -1) {
            cuboid = cuboids + (pvars->cuboid_index << 7);
            if (fabs_asm(moby->position.z - cuboid->position.z) > 0.5f && fabs_asm(moby->position.z - cuboid->position.z) > 0.75f) {
                if (abs_asm(moby->position.z - raycast_down_height_front(0.5f, &moby->position, 0, 0) > 0.75f)) {
                    approach_float(&moby->position.z, cuboid->position.z, 0.040000003f);
                }
            }
        }
        walker_turn_towards(moby, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y));
        if (moby->group == 0xFF) {
            may_attack = 1;
        } else {
            may_attack = moby->class_byte == 0;
        }
        if (timer_tick_short(&pvars->timer_348) != 0 && may_attack) {
            if (moby->group != 0xFF) {
                alert_group_e81e0(moby->group, 1);
            }
            moby_set_state(moby, 12, -1);
            if (moby->cur_seq != 22) {
                moby_anim_blend(moby, 22, 0, 2);
            }
        }
        break;
    case 12:
        if (moby_state_entered(moby) != 0) {
            amoeboid_destroy_group_minions(moby);
            if (moby->cur_seq != 22) {
                moby_anim_blend(moby, 22, 0, 2);
            }
        }
        if (anim_frame_reached(1.0f, moby) != 0 && moby->prev_seq == 22) {
            moby_point_position(moby, 0, joint_matrix);
            vec_sub_ab(&v90, &pvars->target_info.position, joint_matrix);
            vec_set_length(&v90, &v90, amoeboid_spit_speed * 0.020000001f);
            amoeboid_spit(moby, &v90, joint_matrix, 0, 0, 5.0f);
        }
        if (pvars->first_cuboid != 0) {
            if (fabs_asm(moby->position.z - ((AmoeboidVarsFirstCuboid *)pvars->first_cuboid)->target) > 1.5f && fabs_asm(moby->position.z - ((AmoeboidVarsFirstCuboid *)pvars->first_cuboid)->target) > 0.75f) {
                if (abs_asm(moby->position.z - raycast_down_height_front(0.5f, &moby->position, 0, 0) > 0.75f)) {
                    approach_float(&moby->position.z, ((AmoeboidVarsFirstCuboid *)pvars->first_cuboid)->target, 0.040000003f);
                }
            }
        }
        if (pvars->cuboid_index != -1) {
            cuboid = cuboids + (pvars->cuboid_index << 7);
            if (fabs_asm(moby->position.z - cuboid->position.z) > 0.5f && fabs_asm(moby->position.z - cuboid->position.z) > 0.75f) {
                if (abs_asm(moby->position.z - raycast_down_height_front(0.5f, &moby->position, 0, 0) > 0.75f)) {
                    approach_float(&moby->position.z, cuboid->position.z, 0.040000003f);
                }
            }
        }
        walker_turn_towards(moby, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y));
        if (moby->anim_flags & 2) {
            if (moby->group != 0xFF) {
                alert_group_e81e0(moby->group, 0);
            }
            moby_set_state(moby, 4, -1);
            if (moby->cur_seq != 5) {
                moby_anim_blend(moby, 5, 0, 12);
            }
            if (vec_distance_xy((&moby->position), &pvars->target_info.position) < 7.0f) {
                moby_set_state(moby, 8, -1);
                if (moby->cur_seq != 8) {
                    moby_anim_blend(moby, 8, 0, 12);
                }
            }
            if (pvars->cuboid_index != -1) {
                if (vec_distance_xy((&moby->position), cuboids + (pvars->cuboid_index << 7) + 0x30) < 1.5f) {
                    moby_set_state(moby, 11, -1);
                    if (moby->cur_seq != 20) {
                        moby_anim_blend(moby, 20, 0, 8);
                    }
                } else {
                    if (moby->cur_seq != 5) {
                        moby_anim_blend(moby, 5, 0, 12);
                    }
                    moby_set_state(moby, 5, -1);
                }
            }
            if (REC(pvars)->n != 0) {
                moby_set_state(moby, 6, -1);
            }
        }
        break;
    }
    amoeboid_upkeep(moby);
}
/* localdecomp:end func_L08_003A4E60 */

/* localdecomp:start func_L08_003A6F48 */
typedef struct {
    u8 pad0[0x10];
    s32 collision;
    u8 pad14[0x44 - 0x14];
    u16 unk_44;
} AmoeboidMinionClassView;
typedef struct {
    u8 pad0[0x324];
    s32 group;
} AmoeboidGroupVars;
__asm__(".extern D_L08_001DF21C, 16");
extern s32 moby_group_last_index;
extern s16 *moby_group_member_lists[];

/* For a moby with a group (pvars +0x324): restores its collision word and mode flags from its
   class, then blows up and removes every live member of class 0x1A79 in that group. */
void amoeboid_destroy_group_minions(struct Moby *moby) {
    AmoeboidGroupVars *pvars = moby->pvar;
    struct Moby *member;
    s16 *member_list;

    if (pvars->group != 0xFF) {
        moby->mode_flags &= ~0x41;
        moby->mode_flags |= ((AmoeboidMinionClassView *)moby->pclass)->unk_44 & 0x1000;
        moby->collision = ((AmoeboidMinionClassView *)moby->pclass)->collision;
        member_list = moby_group_member_lists[pvars->group];
        while ((pvars->group & 0xFF) != 0xFF && pvars->group <= moby_group_last_index && member_list != 0 && (member_list[-1] >= 0 || member_list == moby_group_member_lists[pvars->group])) {
            member = (struct Moby *)(moby_array + ((*(u16 *)member_list & 0x7FFF) << 8));
            if (member == 0) break;
            if (member->oclass == 0x1A79 && member->state != 0xFE && member->state != 0xFD) {
                explosion_spawn(&member->position, 0, 25, 20, 20, 20, 25, 0, 1.25f, 0.0f, 0.0f, 2.0f,
                    0, 1, 0, 0, 1, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                moby_remove(member);
            }
            member_list++;
        }
    }
}
/* localdecomp:end func_L08_003A6F48 */

/* localdecomp:start func_L08_003A7138 */
typedef struct {
    /* 0x000 */ struct EnemyBlocks blocks;
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ u8 unk_70[0xF0];
    /* 0x160 */ u8 unk_160[0xD4];
    /* 0x234 */ s16 target_valid;
    /* 0x236 */ u8 unk_236[0x2C0 - 0x236];
    /* 0x2C0 */ s32 zone;
    /* 0x2C4 */ f32 scale;
    /* 0x2C8 */ s32 zone2;
    /* 0x2CC */ f32 scale2;
    /* 0x2D0 */ u8 unk_2D0[8];
    /* 0x2D8 */ s32 alerted;
    /* 0x2DC */ u8 unk_2DC[0x31C - 0x2DC];
    /* 0x31C */ s32 zone3;
    /* 0x320 */ u8 unk_320[0xC];
    /* 0x32C */ s32 unk_32C;
    /* 0x330 */ u8 unk_330[0x3D4 - 0x330];
    /* 0x3D4 */ s32 unk_3D4;
} AmoeboidTickVars;
extern f32 hero_position[];
extern s32 amoeboid_init(struct Moby *m);
extern void amoeboid_alert_group(void *);
extern s32 enemy_take_hit(void *, void *, s32, s32, s32);
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Per-frame damage and targeting for this enemy: initializes it in state 0, takes hits, alerts
   its group when health drops and refreshes its target. Returns 1 when the caller should remove
   the moby. */
s32 amoeboid_tick(struct Moby *moby) {
    AmoeboidTickVars *pvars = moby->pvar;
    f32 old_health;
    if (moby->state == 0 && amoeboid_init(moby) != 0) return 1;
    if (pvars->damage.life_state == 2) {
        amoeboid_die(moby);
        return 1;
    }
    old_health = pvars->damage.health;
    if (enemy_take_hit(moby, pvars->unk_160, 0, 0, 0) != 0) amoeboid_alert_group(moby);
    if (pvars->damage.health < old_health) {
        pvars->alerted = 1;
        amoeboid_alert_group(moby);
    }
    enemy_infection_update(moby, &pvars->damage.health, 0);
    if (pvars->damage.swallowed != 0) {
        amoeboid_die(moby);
        return 1;
    }
    if (vec_distance_xy(&moby->position, hero_position) < 32.0f) {
        if (pvars->zone3 != -1 && pvars->target_valid != 1 && pvars->unk_32C == 0) {
            if (point_in_shape_group(hero_position, pvars->zone3) != 0) pvars->unk_32C = 1;
        }
    }
    if (pvars->damage.infected != 0) {
        enemy_roster_add(moby, 5);
        if (moby->behavior == 0) enemy_find_target(moby, pvars->zone, 0, 0, 0, 0, 3, 0, 0, 0, pvars->scale, 10.0f, 1.0f);
        else enemy_find_target(moby, pvars->zone2, 0, 0, 0, 0, 3, 0, 0, 0, pvars->scale2, 10.0f, 1.0f);
    } else {
        if (pvars->unk_3D4 == 0) {
            pvars->unk_32C = 1;
            enemy_roster_add(moby, 3);
            if (moby->behavior == 0) enemy_find_target(moby, pvars->zone, 0, 0, 0, 1, 3, 0, 0, 0, pvars->scale, 10.0f, 1.0f);
            else enemy_find_target(moby, pvars->zone2, 0, 0, 0, 1, 3, 0, 0, 0, pvars->scale2, 10.0f, 1.0f);
        } else {
            enemy_roster_add(moby, 3);
            if (moby->behavior == 0) enemy_find_target(moby, pvars->zone, 0, 0, 0, 0, 1, 0, 0, 0, pvars->scale, 10.0f, 1.0f);
            else enemy_find_target(moby, pvars->zone2, 0, 0, 0, 0, 1, 0, 0, 0, pvars->scale2, 10.0f, 1.0f);
        }
        if (pvars->zone != -1) {
            if (pvars->unk_32C == 0) return 0;
            if (point_in_shape_group(hero_position, pvars->zone) != 0) {
                pvars->unk_32C = 0;
                return 0;
            }
        }
        if (pvars->unk_32C != 0) {
            if (vec_distance_xy(&moby->position, hero_position) < pvars->scale) pvars->unk_32C = 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L08_003A7138 */

/* localdecomp:start func_L08_003A74A8 */
#include "vu0.h"


extern f32 amoeboid_scale;
__asm__(".extern D_L08_001DE29C, 4");
extern void moby_sounds_stop(void *, s32);

/* Initializes the enemy's pvars (walker settings, joint layer values, health 10 when none is
   set, home position) and starts it in state 13, or in state 1 when pvars +0x2DC is set. Returns
   0. */
s32 amoeboid_init(struct Moby *moby) {
    AmoeboidInitVars *pvars;

    pvars = moby->pvar;
    pvars->angle = rand_angle();
    pvars->unk_32C = 0;
    pvars->unk_34C = 0;
    moby->class_byte = 0;
    pvars->reaction.state = 0x10;
    pvars->reaction.behavior = 3;
    pvars->reaction.light_hit_sequence = 0xE;
    pvars->reaction.probe_range = 0.5f;
    pvars->reaction.probe_offset = 0.5f;
    pvars->reaction.death_sequence = 0x12;
    pvars->reaction.repel = 0.15f;
    pvars->reaction.no_flinch = 1;
    pvars->reaction.light_hit_key = 0;
    pvars->reaction.heavy_hit_key = 0;
    pvars->reaction.death_key = 0;
    pvars->reaction.finish_frame = 0xFF;
    pvars->home_position = moby->position;
    pvars->clearance = 0.5f;
    pvars->walker_radius = 1.25f;
    pvars->unk_9C = 0;
    pvars->step_up = 0.5f;
    pvars->step_down = 1.0f;
    pvars->max_slope = 1.4835298f;
    pvars->turn_limit = 0.34906584f;
    pvars->walker_flags |= 5;
    walker_set_params(moby, 0.0064000003f, 0.15f, 0.010053097f, 0.25132743f);
    pvars->damage.look_distance = 0x14;
    pvars->damage.look_height = 0xE;
    if (pvars->damage.max_health == 0) {
        pvars->damage.max_health = 10;
        pvars->damage.health = 10.0f;
    }
    pvars->damage.hit_sound = 1;
    pvars->damage.suckable = 0;
    pvars->damage.aim_height = 2.0f;
    moby->scale = ((AmoeboidClass *)moby->pclass)->unk_24 * amoeboid_scale;
    pvars->damage.life_state = 1;
    if (moby->cur_seq != 5) {
        moby_anim_blend(moby, 5, 0, 8);
    }
    moby_set_state(moby, 0xD, -1);
    if (pvars->unk_324 != -1) {
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
    }
    if (pvars->unk_2DC != 0) {
        moby_set_state(moby, 1, 0);
        if (moby->cur_seq != 0) {
            moby_anim_blend(moby, 0, 0, 8);
        }
    }
    return 0;
}
/* localdecomp:end func_L08_003A74A8 */

/* localdecomp:start func_L08_003A76C8 */
extern void moby_break_apart(void *m, s32 a, void *b, s32 c, s32 d, f32 x0, f32 x1, f32 x2,
                   f32 x3, f32 x4, u8 e, f32 x5, f32 x6, s32 f, s32 g);
extern void moby_killed(void *m, s32 a, s32 b);

/* Throws the moby's debris pieces and reports it as killed, which awards the kill's rewards. */
void amoeboid_die(void *moby) {
    moby_break_apart(moby, 0x1FFF, spark_zero_velocity, 1, 0x1E, 0.8f, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0);
    moby_killed(moby, 0, 3);
}
/* localdecomp:end func_L08_003A76C8 */

/* localdecomp:start func_L08_003A7750 */
#include "vu0.h"
extern s32 frame_counter;
__asm__(".extern D_L08_001DEDC0, 16");
extern u8 camera_position[];
extern f32 D_001DE2A0_sda;
__asm__(".extern D_001DE2A0_sda, 4");
extern f32 D_001DE2A4_sda;
__asm__(".extern D_001DE2A4_sda, 4");
extern void particle_spawn_smoke_puff(void *, void *, s32, s32, s32, s32, s32, s32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern void joint_layer_target_scale_by_flag(u8 *, void *, s32, s32, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void moby_bob(void *, void *, void *, f32, f32, f32);

/* Runs the enemy's per-frame upkeep: counts down its timers, emits two particles at joint point
   1, updates its joint layers and ground probe, and bobs it up and down. */
void amoeboid_upkeep(void *arg) {
    struct Moby *moby = arg;
    AmoeboidUpkeepVars *pvars = moby->pvar;
    vu0_v4 nozzle_position;
    vu0_v4 velocity;
    vu0_v4 v;
    s32 spin;

    timer_tick(&pvars->timer);
    timer_tick_short(&pvars->timer2);
    if (moby->state_time < 0xFFFF) moby->state_time++;
    *(vu0_q *)&v = 0;
    v.z = -(rand_range(2.5f, 3.5f) * 0.020000001f);
    velocity = v;
    moby_point_position(moby, 1, &nozzle_position);
    nozzle_position.z -= 0.25f;
    if (frame_counter & 1) {
        particle_spawn_smoke_puff(&nozzle_position, &velocity, 0xCF0000FF, 0xCF, (rand_int(0x12, 0x16) * 5 + 2) / 6, 0xA0, -10, 1);
    } else {
        particle_spawn_smoke_puff(&nozzle_position, &velocity, 0x6000FFFF, 0x80, (rand_int(0x14, 0x18) * 5 + 2) / 6, 0xD2, -10, 1);
    }
    spin = rand_int(0x14, 0x5A);
    particle_spawn_smoke_puff(&nozzle_position, &velocity, 0xEFFF7F4F, 0xFF0000, (rand_int(0xA, 0xF) * 5 + 2) / 6, spin, -spin, 1);
    if ((moby->prev_seq == 0x14 || moby->prev_seq == 0x16) && moby->behavior == 2) {
        moby_point_position(moby, 3, &v);
        pvars->unk_3B4 = -fast_atan2(vec_distance_xy(&v, &pvars->target_info.position), pvars->target_info.position.z - v.z);
    }
    joint_layer_drive(moby, pvars->layer2, 3, 0.0432f, 0.43200004f);
    joint_layer_target_scale_by_flag((u8 *)moby, pvars->layer, 4, 1, 2.5f);
    if (moby->in_view != 0 && vec_distance_squared(camera_position, &moby->position) < 576.0f) {
        moby_ground_probe(moby);
        moby->shadow_range = 0x16;
    }
    moby_bob(moby, &pvars->unk_310, &pvars->offset_x, D_001DE2A0_sda, D_001DE2A4_sda * 0.017453292f * 0.020000001f, -1.0f);
}
/* localdecomp:end func_L08_003A7750 */
