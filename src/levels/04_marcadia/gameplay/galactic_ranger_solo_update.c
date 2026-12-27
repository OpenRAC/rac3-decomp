#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "pvars/marcadia.h"
#include "structs/marcadia_records.h"
#include "structs/moby.h"

/* localdecomp:start func_L04_003CD2C0 */
#include "vu0.h"

extern s32 galactic_ranger_solo_prelude(struct Moby *a0);
extern void galactic_ranger_solo_remove(struct Moby *arg0, s32 arg1);
extern void galactic_ranger_solo_timers_tick(u8 *);
extern void galactic_ranger_solo_set_sequence(u8 *, s32, s32, s32);
extern void galactic_ranger_solo_hover(u8 *, struct GalacticRangerSoloVars *);
extern void galactic_ranger_solo_jets_draw();
extern void moby_killed_default(void *a0);
extern s32 moby_substate_entered(u8 *);
extern s32 moby_state_entered(u8 *);
extern void moby_set_state(u8 *, s32, s32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern s32 timer_tick(void *);
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec_scale(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern void moby_point_position(void *, s32, void *);
extern s32 walker_turn_towards(u8 *, f32);
extern void walker_set_params(u8 *, f32, f32, f32, f32);
extern s32 anim_frame_reached(void *, f32);
extern u8 *galactic_ranger_shot_spawn(u8 *, void *, void *, s32, s32, s32, s32, f32, f32);
extern f32 rand_range_signed(f32, f32);
extern void particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 enemy_knockback_update(u8 *, void *);
extern void crate_debris_spawn(void *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                              f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                              s32 h, s32 k);
extern struct Moby *explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void walker_step(u8 *, void *, f32);
extern f32 moby_anim_frame_number(u8 *);
extern void draw_callback_add(void *, void *);
extern void galactic_ranger_jets_smoke(u8 *, struct GalacticRangerSoloVars *);
extern void walker_step_in_place(u8 *);
extern u8 hero_position[];
extern s32 hero_moby[];
extern u8 zero_vector[8];
extern f32 galactic_ranger_solo_runup_speed;
extern f32 galactic_ranger_solo_runup_accel;
__asm__(".extern D_L04_001DE9F0, 4");
__asm__(".extern D_L04_001DE9F4, 4");

/* Update of a two-part Galactic Ranger that acts on its own (legs, with the torso moby at pvar
   +0x300). The sub-state picks what to do next and the state runs it, including firing Ranger
   shots at its target, dying, and taking off and flying. */
void galactic_ranger_solo_update(struct Moby *moby) {
    struct GalacticRangerSoloVars *pvars = moby->pvar;
    vu0_v4 point;
    vu0_v4 direction;
    vu0_v4 jittered_target;
    f32 f;
    s32 knockback;

    if (galactic_ranger_solo_prelude(moby) != 0) {
        galactic_ranger_solo_remove(moby, 1);
        return;
    }
    switch (moby->behavior) {
    case 0:
        if (moby->state != 0xC) {
            if ((moby_substate_entered(moby) != 0) || ((moby->state == 2) && (moby->prev_state == 9))) {
                if ((moby->prev_state != 9) && (vec_distance_xy(&moby->position, hero_position) < pvars->scale_2E4)) {
                    moby_set_state(moby, 9, -1);
                } else {
                    pvars->timer_2F4 = rand_int(0, 0x2D);
                    moby_set_state(moby, 3, -1);
                }
            }
            if ((pvars->target_info.valid == 1) && (timer_tick(&pvars->timer_2F4) != 0)) {
                if (rand_below(5) != 0) {
                    moby_set_state(moby, 1, 1);
                } else {
                    moby_set_state(moby, 1, 2);
                }
            }
        }
        break;
    case 1:
        if (moby->state != 0xC) {
            if ((moby_substate_entered(moby) != 0) || ((moby->state == 2) && (moby->prev_state == 0xA) && (pvars->unk_2FC <= 0))) {
                pvars->timer_2F4 = rand_int(0x3C, 0x78);
                pvars->timer_2F0 = rand_int(0x12C, 0x258);
                pvars->unk_2FC = rand_int(2, 4);
                moby_set_state(moby, 5, -1);
            }
            if (moby->state == 4) {
                if (pvars->target_info.valid == 1) {
                    if (timer_tick(&pvars->timer_2F4) != 0) {
                        moby_set_state(moby, 6, -1);
                    }
                } else {
                    if (timer_tick(&pvars->timer_2F0) != 0) {
                        moby_set_state(moby, 1, 0);
                    }
                }
            } else if (moby->state == 2) {
                if ((moby->prev_state == 4) || (moby->prev_state == 5)) {
                    moby_set_state(moby, 4, -1);
                } else if (moby->prev_state == 6) {
                    moby_set_state(moby, 7, -1);
                } else if (moby->prev_state == 7) {
                    moby_set_state(moby, 0xA, -1);
                } else if (moby->prev_state == 0xA) {
                    if (pvars->target_info.valid == 1) {
                        pvars->unk_2FC = pvars->unk_2FC - 1;
                        moby_set_state(moby, 7, -1);
                    } else {
                        moby_set_state(moby, 1, 1);
                    }
                }
            }
        }
        break;
    case 2:
        if (moby->state != 0xC) {
            if (moby_substate_entered(moby) != 0) {
                moby_set_state(moby, 7, -1);
            }
            if (moby->state == 2) {
                if (moby->prev_state == 7) {
                    moby_set_state(moby, 8, -1);
                } else {
                    moby_set_state(moby, 1, 1);
                }
            }
        }
        break;
    }

    switch (moby->state) {
    case 3:
        if (moby_state_entered(moby) != 0) {
            galactic_ranger_solo_set_sequence(moby, 0, 0, 8);
        }
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            galactic_ranger_solo_set_sequence(moby, 0xC, 0, 2);
        }
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 5:
        if (moby_state_entered(moby) != 0) {
            galactic_ranger_solo_set_sequence(moby, 0xB, 0, 2);
        }
        if (moby->anim_flags & 2) {
            galactic_ranger_solo_set_sequence(moby, 0xC, 0, 2);
            moby_set_state(moby, 2, -1);
        }
        break;
    case 6:
        if (moby_state_entered(moby) != 0) {
            galactic_ranger_solo_set_sequence(moby, 0xD, 0, 2);
        }
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 7:
        if (moby_state_entered(moby) != 0) {
            galactic_ranger_solo_set_sequence(moby, 6, 0, 7);
        }
        f = fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y);
        walker_turn_towards(moby, f);
        f = fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y);
        if (angle_between(moby->rotation.z, f) < 0.05235988f) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 8:
        if (moby_state_entered(moby) != 0) {
            galactic_ranger_solo_set_sequence(moby, 4, 0, 7);
        }
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 9:
        if (moby_state_entered(moby) != 0) {
            galactic_ranger_solo_set_sequence(moby, 5, 0, 7);
        }
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 10:
        if (moby_state_entered(moby) != 0) {
            galactic_ranger_solo_set_sequence(moby, 2, 0, 2);
        }
        if ((anim_frame_reached(pvars->torso, 0.5f) != 0) && (pvars->target_info.target != hero_moby[0])) {
            moby_point_position(pvars->torso, 0, &point);
            vec_sub_ab(&direction, &pvars->target_info.position, &point);
            if ((pvars->unk_30C != 0) && (rand_below(0x64) < 0x1A)) {
                vec_sub_ab(&direction, &pvars->target_info.position, &point);
                galactic_ranger_shot_spawn(moby, &point, &direction, 0x60FF1010, 0x60DDDDDD, 0x7F1010, 0xFF1010, (f32)pvars->damage.damage, 0.65f);
            } else {
                jittered_target = pvars->target_info.position;
                jittered_target.x += rand_range_signed(0.0f, 0.5f);
                jittered_target.y += rand_range_signed(0.0f, 0.5f);
                jittered_target.z += 1.0f;
                vec_sub_ab(&direction, &jittered_target, &point);
                galactic_ranger_shot_spawn(moby, &point, &direction, 0x60FF1010, 0x60DDDDDD, 0x7F1010, 0xFF1010, 0.0f, 0.65f);
            }
            f = rand_range(8.0f, 10.0f);
            particle_spawn_ember(&point, zero_vector, 0x11, 0x50, 0xDD0040, 0, f * 0.25f * 210000.0f, 600.0f, 0.95f, 0.0f, 0.0f);
            f = f * 0.15f;
            particle_spawn_ember(&point, zero_vector, 0x11, 0x50, 0xDDDDDD, 0, f * 210000.0f, 600.0f, 0.95f, 0.0f, 0.0f);
        }
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 12:
        knockback = enemy_knockback_update(moby, &pvars->reaction);
        if (pvars->unk_30E == 0) {
            pvars->damage.health = pvars->damage.max_health;
        }
        if ((knockback & 1) || (pvars->damage.health <= 0.0f)) {
            crate_debris_spawn(moby, 0xF, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            crate_debris_spawn(pvars->torso, 0xF, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            moby_killed_default(moby);
            explosion_spawn(&moby->position, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, 1.0f, 0.0f, 0.0f, 0.0f,
                              0, 0, 0, 0, 0, 0, 0x10000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            galactic_ranger_solo_remove(moby, 1);
            return;
        }
        if (knockback & 2) {
            moby->pending_flags &= 0xFD;
            moby_set_state(moby, 1, -1);
        }
        break;
    case 13:
        if ((pvars->timer_2F4 != 0) && (timer_tick(&pvars->timer_2F4) != 0)) {
            moby_set_state(moby, 0xE, -1);
        }
        break;
    case 14:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, galactic_ranger_solo_runup_accel * 0.00040000002f, galactic_ranger_solo_runup_speed * 0.020000001f, 0.010053097f, 0.25132743f);
            pvars->walker.flags |= 1;
            galactic_ranger_solo_set_sequence(moby, 7, rand_int(0, 6), 8);
        }
        direction.x = fast_cos(pvars->yaw);
        direction.y = fast_sin(pvars->yaw);
        direction.z = 0.0f;
        vec_scale(&point, &direction, 10.0f);
        vec_add_ab(&point, &point, &moby->position);
        walker_step(moby, &point, pvars->yaw);
        if (pvars->leave_distance < direction.x * moby->position.x + direction.y * moby->position.y) {
            if (30.0f < moby->position.z - pvars->walker.ground_z) {
                moby_set_state(moby, 0xF, -1);
            }
        }
        break;
    case 15:
        if (moby_state_entered(moby) != 0) {
            pvars->yaw += rand_range(-0.08726646f, 0.08726646f);
            pvars->walker.velocity.x = fast_cos(pvars->yaw) * 0.20000002f;
            pvars->walker.velocity.y = fast_sin(pvars->yaw) * 0.20000002f;
            pvars->walker.velocity.z = 0.16000001f;
            *(s32 *)&pvars->walker.ground_z = 0;
            pvars->walker.ground_moby = 0;
            qzero(&pvars->walker.ground_normal);
            pvars->walker.ground_surface = 0;
            pvars->walker.ground_material = -1;
            galactic_ranger_solo_set_sequence(moby, 0xE, 2, 8);
        }
        galactic_ranger_solo_hover(moby, pvars);
        if (moby->anim_flags & 2) {
            pvars->timer_2F4 = 0;
            galactic_ranger_solo_set_sequence(moby, 0xF, 0, 4);
            moby_set_state(moby, 0x10, -1);
        }
        break;
    case 16:
        galactic_ranger_solo_hover(moby, pvars);
        if (pvars->timer_2F4 != 0) {
            if (timer_tick(&pvars->timer_2F4) != 0) {
                moby_set_state(moby, 0x11, -1);
            }
        } else {
            if (moby->position.z - pvars->walker.ground_z < 32.0f) {
                pvars->timer_2F4 = rand_int(1, 0x1E);
            }
        }
        break;
    case 17:
        if (moby_state_entered(moby) != 0) {
            pvars->timer_2F4 = 0;
            galactic_ranger_solo_set_sequence(moby, 0x10, 0, 4);
        }
        galactic_ranger_solo_hover(moby, pvars);
        if (moby->cur_seq == 0x10) {
            if (8.0f < moby_anim_frame_number(moby)) {
                draw_callback_add(galactic_ranger_solo_jets_draw, moby);
                pvars->timer_2F4 += 1;
            }
        }
        galactic_ranger_jets_smoke(moby, pvars);
        if (moby->anim_flags & 2) {
            galactic_ranger_solo_set_sequence(moby, 0x11, 0, 4);
            moby_set_state(moby, 0x12, -1);
        }
        break;
    case 18:
        galactic_ranger_solo_hover(moby, pvars);
        draw_callback_add(galactic_ranger_solo_jets_draw, moby);
        galactic_ranger_jets_smoke(moby, pvars);
        if (moby->position.z - pvars->walker.ground_z < 0.5f) {
            moby_set_state(moby, 0x13, -1);
        }
        break;
    case 19:
        if (moby_state_entered(moby) != 0) {
            pvars->timer_2F4 = 0;
            pvars->walker.flags &= ~1;
            galactic_ranger_solo_set_sequence(moby, 0x12, 0, 4);
        }
        walker_step_in_place(moby);
        draw_callback_add(galactic_ranger_solo_jets_draw, moby);
        pvars->timer_2F4 += 1;
        galactic_ranger_jets_smoke(moby, pvars);
        if (moby->anim_flags & 2) {
            galactic_ranger_solo_set_sequence(moby, 0, 0, 1);
            moby_set_state(moby, 3, 0);
        }
        break;
    }
    galactic_ranger_solo_timers_tick(moby);
}
/* localdecomp:end func_L04_003CD2C0 */

/* localdecomp:start func_L04_003CE120 */
extern s32 galactic_ranger_solo_init(struct Moby *a0);
extern s32 galactic_ranger_solo_take_damage(u8 *a0, u8 *a1, s32 a2);
extern void enemy_group_alert_same_class(void *a0);
extern void moby_attach_to_joint(void *a0, void *a1, s32 a2, s32 a3);
extern f32 vec_distance_squared(void *a0, void *a1);
extern void moby_ground_probe(void *a0);
extern s32 point_in_cuboid(void *a0, s32 a1, s32 a2);
extern void enemy_roster_add(void *a0, s32 a1);
extern void enemy_find_target(void *a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9, f32 f1, f32 f2, f32 f3);
extern u8 camera_transform_marcadia[];
__asm__(".extern D_L04_001E2840, 16");
__asm__(".extern D_001A4C60, 16");

/* The common first part of the ranger's frame: initializes it, handles hits, keeps the torso
   attached, notes whether the hero is in its two cuboids, joins the enemy roster and looks for a
   target. Returns 1 when the ranger is gone and the update should stop. */
s32 galactic_ranger_solo_prelude(struct Moby *moby) {
    struct GalacticRangerSoloVars *pvars = moby->pvar;
    struct GalacticRangerSoloTorso *torso;
    f32 distance;

    if (moby->state == 0) {
        if (galactic_ranger_solo_init(moby) != 0) {
            return 1;
        }
    }
    if (galactic_ranger_solo_take_damage(moby, &pvars->reaction, 0) != 0) {
        enemy_group_alert_same_class(moby);
    }
    if (pvars->damage.swallowed != 0) {
        moby_killed_default(moby);
        return 1;
    }
    if (pvars->torso != 0) {
        torso = pvars->torso;
        torso->light = moby->light;
        moby_attach_to_joint(moby, pvars->torso, 0, 0);
        torso = pvars->torso;
        if (torso->unk_31 != 0) {
            distance = vec_distance_squared(camera_transform_marcadia, &torso->unk_10);
            if (distance < 576.0f) {
                moby_ground_probe(pvars->torso);
                ((struct Moby *) pvars->torso)->shadow_range = 0x16;
            }
        }
    }
    if (moby->in_view != 0) {
        distance = vec_distance_squared(camera_transform_marcadia, &moby->position);
        if (distance < 576.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 0x16;
        }
    }
    pvars->unk_30C = (pvars->cuboid_index != -1) && (point_in_cuboid(hero_position, pvars->cuboid_index, 0) != 0);
    pvars->unk_30E = (pvars->cuboid_index2 != -1) && (point_in_cuboid(hero_position, pvars->cuboid_index2, 0) != 0);
    enemy_roster_add(moby, 1);
    if (moby->state == 0) {
        enemy_find_target(moby, pvars->zone_2E8, 0, 0, 1, 1, 3, 0, 0, 0, pvars->scale_2EC, 10.0f, 1.0f);
    } else {
        enemy_find_target(moby, pvars->zone_2E0, 0, 0, 1, 1, 3, 0, 0, 0, pvars->scale_2E4, 10.0f, 1.0f);
    }
    return 0;
}
/* localdecomp:end func_L04_003CE120 */

/* localdecomp:start func_L04_003CE348 */

typedef struct GalacticRangerSoloVarsLocal {
    u8 pad0[0x30];
    f32 health;
    s16 max_health;
    u8 pad36[0x2];
    u8 team;
    u8 unk_39;
    u8 pad3A[0x6];
    f32 aim_height;
    u8 damage;
    u8 pad45[0x13];
    u8 look_distance;
    u8 pad59[0x1];
    u8 look_height;
    u8 pad5B[0x15];
    f32 walker_radius;
    f32 clearance;
    f32 step_up;
    f32 step_down;
    f32 max_slope;
    u8 pad84[0x18];
    f32 gravity;
    f32 turn_limit;
    u8 pad_A4[0x5c];
    s32 unk_100;
    u8 pad_104[0x6c];
    u8 state;
    u8 light_hit_sequence;
    u8 heavy_hit_sequence;
    u8 pad173[0x3];
    u8 death_sequence;
    u8 pad177[0x19];
    f32 probe_range;
    f32 probe_offset;
    s16 flags;
    u8 pad19A[0x2];
    f32 repel;
    u8 pad1A0[0x8];
    u8 behavior;
    u8 pad1A9[0x2E];
    u8 no_flinch;
    u8 light_hit_key;
    u8 heavy_hit_key;
    u8 death_key;
    u8 finish_frame;
    u8 pad1DC[0x64];
    s32 unk_240;
    u8 pad244[0xA];
    u8 unk_24E;
    u8 unk_24F;
    u8 pad250[0x80];
    vu0_q unk_2D0;
    u8 pad2E0[0x10];
    s32 unk_2F0;
    s32 unk_2F4;
    s32 unk_2F8;
    u8 pad2FC[0x4];
    void * unk_300;
    s32 unk_304;
    s32 unk_308;
    s16 unk_30C;
    s16 unk_30E;
} GalacticRangerSoloVars;

extern struct Moby *moby_spawn(s32 a0, s32 a1);
extern s32 moby_follow_parent(void *a0, u8 *a1);
extern void (**class_vtable_get_kind0(s32 a0, s32 a1))(u8 *);
extern void moby_remove(void *a0);
extern void galactic_ranger_solo_set_sequence(u8 *a0, s32 a1, s32 a2, s32 a3);
extern void moby_set_state(u8 *a0, s32 a1, s32 a2);

/* Initializes the ranger: home position, hit and walker settings, default health and the torso
   moby (class 0x19C1). Then either hands it to class 0x19E1's handler or starts it in state 3.
   Returns 0. */
s32 galactic_ranger_solo_init(struct Moby *moby) {
    struct GalacticRangerSoloVars *pvars = moby->pvar;
    s16 health;
    vu0_q position;
    struct Moby *torso;
    void (**handlers)(u8 *);

    position = *(vu0_q *)&moby->position;
    pvars->reaction.flags = 0;
    *(vu0_q *)&pvars->position = position;
    moby->collision = moby->pclass->collision;
    health = pvars->damage.max_health;
    pvars->reaction.behavior = 255;
    pvars->reaction.probe_range = 0.5f;
    pvars->reaction.light_hit_key = 2;
    pvars->reaction.death_key = 0;
    pvars->reaction.finish_frame = 255;
    pvars->reaction.death_sequence = 255;
    pvars->reaction.light_hit_sequence = 255;
    pvars->reaction.state = 12;
    pvars->reaction.probe_offset = 0.5f;
    pvars->reaction.repel = 0.15f;
    pvars->reaction.no_flinch = 1;
    pvars->reaction.heavy_hit_key = 2;
    pvars->reaction.heavy_hit_sequence = 255;
    pvars->walker.radius = 0.75f;
    pvars->walker.clearance = 0.2f;
    pvars->walker.step_up = 1.0f;
    pvars->walker.step_down = 1.75f;
    pvars->walker.max_slope = 1.3089969f;
    pvars->walker.turn_limit = 0.34906584f;
    pvars->walker.gravity = 0.00392f;
    pvars->damage.look_distance = 20;
    pvars->damage.look_height = 14;

    if (health == 0 || pvars->damage.health <= 0.0f) {
        pvars->damage.max_health = 10;
        pvars->damage.health = 10.0f;
    }
    if (pvars->damage.damage == 0) {
        pvars->damage.damage = 1;
    }
    pvars->damage.aim_height = 2.0f;
    pvars->damage.team = 1;
    pvars->damage.hit_sound = 1;
    if (pvars->torso == 0) {
        torso = moby_spawn(0x19C1, 0x80);
        pvars->torso = torso;
        moby_follow_parent(torso, moby);
    }

    pvars->unk_30C = (pvars->cuboid_index == -1);
    pvars->unk_30E = (pvars->cuboid_index2 == -1);
    pvars->timer_2F0 = 0;
    pvars->timer_2F4 = 0;
    pvars->unk_2F8 = 0;
    if (pvars->unk_240 > 0) {
        handlers = class_vtable_get_kind0(0x19E1, 0x6C);
        pvars->unk_240 = -1;
        galactic_ranger_solo_set_sequence(moby, 0, 0, 1);
        pvars->unk_24E = 11;
        pvars->unk_24F = 4;
        (*handlers)(moby);
        if (pvars->torso != 0) {
            moby_remove(pvars->torso);
            pvars->torso = 0;
        }
    } else {
        moby_set_state(moby, 3, 0);
        galactic_ranger_solo_set_sequence(moby, 0, 0, 1);
    }
    return 0;
}
/* localdecomp:end func_L04_003CE348 */

/* localdecomp:start func_L04_003CE5A8 */

/* Removes the ranger and its torso. If pvar +0x240 is set it is handed to class 0x19E1's
   handlers instead (the second one only when arg1 is non-zero). */
void galactic_ranger_solo_remove(struct Moby *moby, s32 notify) {
    struct GalacticRangerSoloVars *pvars = moby->pvar;
    void (**handlers)(u8 *);

    if (pvars->torso != 0) {
        moby_remove(pvars->torso);
        pvars->torso = 0;
    }
    if (pvars->unk_240 != 0) {
        handlers = class_vtable_get_kind0(6625, 108);
        (*handlers)(moby);
        if (notify != 0) {
            handlers[1](moby);
        }
    } else {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L04_003CE5A8 */
