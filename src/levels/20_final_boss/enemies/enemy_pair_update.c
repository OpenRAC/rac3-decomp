#include "common.h"
#include "names/levels/data_20.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "pvars/final_boss.h"
#include "structs/moby.h"
#include "structs/enemies_types.h"

/* localdecomp:start func_L20_003FA478 */
#include "vu0.h"
extern s32 enemy_pair_update_common(struct Moby *);
extern void moby_remove(void *);
extern s32 moby_substate_entered(void *);
extern s32 moby_state_entered(void *);
extern s32 rand_int(s32, s32);
extern s32 timer_tick_short(void *);
extern void enemy_pair_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void teleport_fade_start(void *, void *, void *, s32, s32, s32, s32, s32, s32, s32);
extern s32 enemy_knockback_update(void *, void *);
extern void enemy_pair_killed(void *);
/* The four floats follow the first argument in the prototype: arguments are evaluated and
   moved in parameter order, and this puts retail's f12 move and constant registers where they are. */
extern s32 explosion_spawn(u8 *, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_debris_throw(s32, s32, u8 *, s32, s32, f32, f32, f32, f32, s32, f32, f32, s32, s32, f32);
extern u8 *moby_spawn(s32, s32);
extern void moby_follow_parent(u8 *, struct Moby *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void math_lerp_vec4(void *, void *, void *, f32);
extern void moby_joint_matrix(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 vec_length_xy(void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern void megabot_spawn_shot(void *, void *, void *, s32, f32, f32);
extern u8 *particle_spawn_sparkle(f32 *, f32, s32, f32, f32, s32, s32, s32, f32 *, s32);
extern void walker_step_facing_point(void *, void *);
extern s32 point_in_shape_group(void *, s32);
extern void enemy_pair_frame_end(void *);
/* the sdata attribute makes gcc emit the address as one `la` (lui and addiu adjacent) */
extern u8 final_boss_zero_vector[] __attribute__((section(".sdata")));
extern s32 frame_counter;
__asm__(".extern D_L20_001DEBEC, 4");
__asm__(".extern D_L20_001DEBF0, 4");
extern s32 final_boss_phase_two_started;
extern s32 final_boss_defeated;

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
} EnemyPairUpdateJointMtx;


/* Update for an enemy made of two mobys, itself and a partner at pvar 0x2EC. It runs the attack
   animations by sub-state, explodes when killed, and while the partner is in animation 0xB
   sweeps its aim toward the target and fires effects from its joints; after about 200 frames of
   that the partner switches to animation 0x11 and then resets its aim. */
void enemy_pair_update(struct Moby *moby) {
    struct EnemyPairVars *pvars;
    vu0_v4 tmp_a;
    vu0_v4 tmp_b;
    u8 joint_mtx[0x30];
    vu0_v4 joint_pos;
    s32 target_visible;
    s32 result;
    f32 xy_length;
    f32 one;
    u8 *vp;
    vu0_v4 *ep;

    pvars = moby->pvar;
    result = enemy_pair_update_common(moby);
    if (result != 0) {
        goto L225;
    }
    if (final_boss_phase_two_started == 0) {
        return;
    }
    if (final_boss_defeated != 0) {
        moby_remove(&pvars->part->bsphere);
        pvars->unk_240 = 0;
        goto L225;
    }
    target_visible = 1;
    switch (moby->behavior) {
    case 0:
        if (moby_substate_entered(moby) != 0) {
            pvars->timer_2E6 = (rand_int(0, 0x1E) * 5 + 2) / 6;
        }
        if (pvars->target_info.valid == 1) {
            if (timer_tick_short(&pvars->timer_2E6) != 0) {
                enemy_pair_anim_blend(moby, 1, 0, 8);
                moby_set_state(moby, 3, 2);
                if (pvars->unk_2F8 == 0) {
                    goto Lpost;
                }
                teleport_fade_start(moby, &moby->position, &moby->rotation, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                teleport_fade_start(&pvars->part->bsphere, &pvars->part->position, &pvars->part->rotation, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                goto Lpost;
            }
        }
        if (pvars->unk_2E8 == 0) {
            goto Lpost;
        }
        if (timer_tick_short(&pvars->timer_2E6) == 0) {
            goto Lpost;
        }
        moby_set_state(moby, 2, 1);
        pvars->unk_2E8 = 0;
        if (!(pvars->timer_2E0 < 0xFA)) {
            goto Lpost;
        }
        pvars->timer_2E0 = (rand_int(0x1E0, 0x258) * 5 + 2) / 6;
        goto Lpost;
    case 1:
        if (pvars->target_info.valid == 1) {
            goto L244;
        }
        if (pvars->timer_2E0 != 0) {
            goto Lpost;
        }
        moby_set_state(moby, 1, 0);
        goto Lpost;
    case 2:
        if (pvars->target_info.valid == 1) {
            goto Lpost;
        }
        if (moby_substate_entered(moby) != 0) {
            goto Lpost;
        }
        goto L249;
    case 3:
        result = enemy_knockback_update(moby, &pvars->reaction);
        if ((result & 1) == 0) {
            if (!(pvars->damage.health <= 0.0f)) {
                goto L229;
            }
        }
        one = 1.0f;
        enemy_pair_killed(moby);
        explosion_spawn(&moby->position, one, 0.0f, 0.0f, 2.0f, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        moby_debris_throw((s32)moby, 0x7FFF, final_boss_zero_vector, 2, 3, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, one);
        if ((u16)(moby->uid - 0x3F) >= 2) {
            moby_follow_parent(moby_spawn(0x1E09, 0x80), moby);
        }
L225:
        moby_remove(moby);
        return;
L229:
        if ((result & 2) == 0) {
            goto Lpost;
        }
        if (pvars->target_info.valid != 1) {
            goto L249;
        }
        enemy_pair_anim_blend(moby, 0x14, 0, 8);
        moby_anim_blend(&pvars->part->bsphere, 0xB, 0, 8);
L244:
        moby_set_state(moby, 4, 2);
        goto Lpost;
L249:
        moby_set_state(moby, 2, 1);
        pvars->timer_2E0 = (rand_int(0x244, 0x258) * 5 + 2) / 6;
        goto Lpost;
    default:
        break;
    }
Lpost:
    if (pvars->part->prev_seq == 0xB) {
        if ((frame_counter & 3) == (((s32)moby >> 8) & 3)) {
            tmp_a = pvars->point2;
            tmp_b = pvars->target_info.position;
            math_lerp_vec4(&pvars->point2, &tmp_a, &tmp_b, 0.075f);
            vp = joint_mtx;
            moby_joint_matrix(&pvars->part->bsphere, pvars->joint, vp);
            vec_sub_ab(&tmp_a, &pvars->point2, &joint_pos);
            vec_set_length(&tmp_a, &tmp_a, 0.70000005f);
            ep = &joint_pos;
            xy_length = vec_length_xy(vp);
            megabot_spawn_shot(moby, ep, &tmp_a, 3, -fast_atan2(xy_length, ((EnemyPairUpdateJointMtx *)joint_mtx)->unk_08), 10.0f);
            particle_spawn_sparkle((f32 *)ep, 4.0f, 8, 5.0f, 0.0f, 0x5F005F00, 0, 2, (f32 *)final_boss_zero_vector, 0);
            pvars->joint = pvars->joint + 1;
            if (pvars->joint >= 6) {
                pvars->joint = 0;
            }
        }
        pvars->unk_2F0 = pvars->unk_2F0 + 1;
        if (pvars->unk_2F0 >= 0xC9) {
            moby_anim_blend(&pvars->part->bsphere, 0x11, 0, 8);
        }
    }
    if (pvars->part->prev_seq == 0x11) {
        pvars->unk_2F0 = 0;
        if (pvars->part->anim_flags & 2) {
            pvars->point2 = pvars->target_info.position;
            vec_sub_ab(&tmp_a, &pvars->point2, &moby->position);
            tmp_a.z = 0.0f;
            vec_set_length(&tmp_a, &tmp_a, -8.0f);
            vec_add_ab(&pvars->point2, &pvars->point2, &tmp_a);
            moby_anim_blend(&pvars->part->bsphere, 0xB, 0, 0xC);
        }
    }
    switch (moby->state) {
    case 1:
    case 2:
        break;
    case 3:
        if ((moby->anim_flags & 2) == 0) {
            goto Lend;
        }
        enemy_pair_anim_blend(moby, 0x14, 0, 8);
        moby_anim_blend(&pvars->part->bsphere, 0xB, 0, 8);
        moby_set_state(moby, 4, -1);
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            pvars->point2 = pvars->target_info.position;
            vec_sub_ab(&tmp_a, &pvars->point2, &moby->position);
            tmp_a.z = 0.0f;
            vec_set_length(&tmp_a, &tmp_a, -8.0f);
            vec_add_ab(&pvars->point2, &pvars->point2, &tmp_a);
        }
        if (moby->prev_seq == 5) {
            walker_step_facing_point(moby, &pvars->target_info.position);
        }
        target_visible = 1;
        if (pvars->zone_314 != -1) {
            if (point_in_shape_group(&pvars->target_info.position, pvars->zone_314) != 0) {
                target_visible = 0;
            }
        }
        if (target_visible == 0) {
            goto L474;
        }
        if ((u16)(moby->uid - 0x3F) < 2) {
            goto L474;
        }
        if (!(vec_distance_xy(&moby->position, &pvars->target_info.position) < 15.0f)) {
            goto L482;
        }
        if (!(angle_between(moby->rotation.z, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y)) < 0.08726646f)) {
            goto L482;
        }
L474:
        if (moby->cur_seq == 2) {
            goto L482;
        }
        moby_anim_blend(moby, 2, 0, 8);
L482:
        if (target_visible == 0) {
            goto L500;
        }
        if ((u16)(moby->uid - 0x3F) < 2) {
            goto L500;
        }
        if (20.0f < vec_distance_xy(&moby->position, &pvars->target_info.position)) {
            goto L517;
        }
L500:
        if (!(0.7853982f < angle_between(moby->rotation.z, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y)))) {
            goto Lend;
        }
L517:
        if (moby->cur_seq == 5) {
            goto Lend;
        }
        moby_anim_blend(moby, 5, 0, 8);
        break;
    case 5:
        break;
    }
Lend:
    enemy_pair_frame_end(moby);
}
/* localdecomp:end func_L20_003FA478 */

/* localdecomp:start func_L20_003FACD8 */
extern s32 enemy_pair_init(void *);
extern void group_alert_same_class(void *);
extern s32 enemy_take_hit(void *, void *, s32, s32, s32);
extern s32 enemy_infection_update(void *, void *, s32);
extern void moby_attach_to_joint(void *, s32, s32, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Per-frame shared enemy work: first-update setup, hit reaction and group alert, infection,
   holding the partner, roster entry and target search, which depend on whether it is infected.
   Returns 1 when the moby should be removed, else 0. */
s32 enemy_pair_update_common(struct Moby *moby) {
    struct EnemyPairVars *pvars = moby->pvar;

    if (moby->state == 0 && enemy_pair_init(moby) != 0) return 1;
    if (pvars->damage.life_state == 2) goto done;
    if (enemy_take_hit(moby, &pvars->reaction, 0, 0, 0) != 0) group_alert_same_class(moby);
    enemy_infection_update(moby, &pvars->damage, 0);
    if (pvars->damage.swallowed != 0) {
done:
        enemy_pair_killed(moby);
        return 1;
    }
    moby_attach_to_joint(moby, (s32)pvars->part, 0, 0);
    if (pvars->damage.infected != 0) {
        if ((*(unsigned long *)&moby->update_dist & 0x104100000000ul) != 0x4100000000ul || moby->collision != 0) {
            enemy_roster_add(moby, 5);
        }
        if (moby->behavior == 0) enemy_find_target(moby, pvars->zone_2D0, 0, 0, 0, 0, 3, 0, 0, 0, pvars->scale_2D4, 10.0f, 1.0f);
        else enemy_find_target(moby, pvars->zone_2D8, 0, 0, 0, 0, 3, 0, 0, 0, pvars->scale_2DC, 10.0f, 1.0f);
    } else {
        if ((*(unsigned long *)&moby->update_dist & 0x104100000000ul) != 0x4100000000ul || moby->collision != 0) {
            enemy_roster_add(moby, 3);
        }
        if (moby->behavior == 0) enemy_find_target(moby, pvars->zone_2D0, 0, 0, 0, 0, 1, 0, 0, 1, pvars->scale_2D4, 10.0f, 1.0f);
        else enemy_find_target(moby, pvars->zone_2D8, 0, 0, 0, 0, 1, 0, 0, 1, pvars->scale_2DC, 10.0f, 1.0f);
    }
    return 0;
}
/* localdecomp:end func_L20_003FACD8 */

/* localdecomp:start func_L20_003FAF10 */
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_sounds_stop(void *, s32);

/* First-update setup: fills the pvars with movement, health and attack settings, spawns the
   partner moby (class 0x1E00), doubles both scales and sets the starting state and animation.
   Always returns 0. */
s32 enemy_pair_init(void *moby_arg)
{
    EnemyPairMoby *moby = moby_arg;
    EnemyPairPvars *pvars = (EnemyPairPvars *)moby->pvars;
    u8 one;

    pvars->unk_190 = 0.5f;
    pvars->unk_170 = 6;
    pvars->unk_1A8 = 3;
    pvars->unk_19C = 0.15f;
    one = 1;
    pvars->unk_1DB = 0xFF;
    pvars->unk_194 = 0.5f;
    pvars->unk_70 = 0.7f;
    pvars->unk_74 = 0.5f;
    pvars->unk_78 = 0.75f;
    pvars->unk_7C = 1.0f;
    pvars->unk_80 = 1.4835298f;
    pvars->unk_A0 = 0.34906584f;
    pvars->unk_9C = 0.00392f;
    pvars->unk_1D7 = one;
    pvars->unk_1D8 = 0;
    pvars->unk_1D9 = 0;
    pvars->unk_1DA = 0;
    if (moby->uid != 0x25) {
        pvars->unk_AC = pvars->unk_310;
    }
    walker_set_params(moby, 0.0056000003f, 0.10000001f, 0.010053097f, 0.25132743f);
    pvars->unk_58 = 0x14;
    pvars->unk_5A = 0xE;
    if (pvars->unk_34 == 0) {
        pvars->unk_34 = 100;
        pvars->unk_30 = 100.0f;
    }
    pvars->unk_39 = one;
    pvars->unk_3E = one;
    pvars->unk_40 = 2.0f;
    pvars->child = (EnemyPairMoby *)moby_spawn(0x1E00, 0x80);
    if (pvars->child) {
        pvars->child2 = pvars->child;
    }
    moby_follow_parent((u8 *)pvars->child, moby);
    moby->draw_dist = 0xFF;
    moby->scale = moby->pclass->unk_24 + moby->pclass->unk_24;
    pvars->child->scale = pvars->child->pclass->unk_24 + pvars->child->pclass->unk_24;
    moby_set_state(moby, 1, 0);
    enemy_pair_anim_blend(moby, 0, 0, 0);
    if (pvars->unk_2F8) {
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
    }
    return 0;
}
/* localdecomp:end func_L20_003FAF10 */
