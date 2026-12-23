#include "common.h"
#include "names/levels/data_20.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L20_003FA478 */
#include "vu0.h"
typedef struct {
    u8 p0[0x30];
    f32 f30;
    u8 p34[0x1EC];
    vu0_v4 v220;
    u8 p230[4];
    s16 h234;
    u8 p236[10];
    s32 w240;
    u8 p244[0x9C];
    s32 w2E0;
    u8 p2E4[2];
    s16 h2E6;
    s32 w2E8;
    u8 *p2EC;
    s32 w2F0;
    s32 w2F4;
    s32 w2F8;
    u8 p2FC[4];
    vu0_v4 v300;
    u8 p310[4];
    s32 w314;
} S_3FA478;
extern s32 enemy_pair_update_common(u8 *);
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
extern void moby_follow_parent(u8 *, u8 *);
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

/* Update for an enemy made of two mobys, itself and a partner at pvar 0x2EC. It runs the attack
   animations by sub-state, explodes when killed, and while the partner is in animation 0xB
   sweeps its aim toward the target and fires effects from its joints; after about 200 frames of
   that the partner switches to animation 0x11 and then resets its aim. */
void enemy_pair_update(u8 *moby) {
    S_3FA478 *pvars;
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

    pvars = *(S_3FA478 **)(moby + 0x68);
    result = enemy_pair_update_common(moby);
    if (result != 0) {
        goto L225;
    }
    if (final_boss_phase_two_started == 0) {
        return;
    }
    if (final_boss_defeated != 0) {
        moby_remove(pvars->p2EC);
        pvars->w240 = 0;
        goto L225;
    }
    target_visible = 1;
    switch (moby[0x95]) {
    case 0:
        if (moby_substate_entered(moby) != 0) {
            pvars->h2E6 = (rand_int(0, 0x1E) * 5 + 2) / 6;
        }
        if (pvars->h234 == 1) {
            if (timer_tick_short(&pvars->h2E6) != 0) {
                enemy_pair_anim_blend(moby, 1, 0, 8);
                moby_set_state(moby, 3, 2);
                if (pvars->w2F8 == 0) {
                    goto Lpost;
                }
                teleport_fade_start(moby, moby + 0x10, moby + 0xF0, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                teleport_fade_start(pvars->p2EC, pvars->p2EC + 0x10, pvars->p2EC + 0xF0, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                goto Lpost;
            }
        }
        if (pvars->w2E8 == 0) {
            goto Lpost;
        }
        if (timer_tick_short(&pvars->h2E6) == 0) {
            goto Lpost;
        }
        moby_set_state(moby, 2, 1);
        pvars->w2E8 = 0;
        if (!(pvars->w2E0 < 0xFA)) {
            goto Lpost;
        }
        pvars->w2E0 = (rand_int(0x1E0, 0x258) * 5 + 2) / 6;
        goto Lpost;
    case 1:
        if (pvars->h234 == 1) {
            goto L244;
        }
        if (pvars->w2E0 != 0) {
            goto Lpost;
        }
        moby_set_state(moby, 1, 0);
        goto Lpost;
    case 2:
        if (pvars->h234 == 1) {
            goto Lpost;
        }
        if (moby_substate_entered(moby) != 0) {
            goto Lpost;
        }
        goto L249;
    case 3:
        result = enemy_knockback_update(moby, (u8 *)pvars + 0x160);
        if ((result & 1) == 0) {
            if (!(pvars->f30 <= 0.0f)) {
                goto L229;
            }
        }
        one = 1.0f;
        enemy_pair_killed(moby);
        explosion_spawn(moby + 0x10, one, 0.0f, 0.0f, 2.0f, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        moby_debris_throw((s32)moby, 0x7FFF, final_boss_zero_vector, 2, 3, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, one);
        if ((u16)(*(u16 *)(moby + 0xB2) - 0x3F) >= 2) {
            moby_follow_parent(moby_spawn(0x1E09, 0x80), moby);
        }
L225:
        moby_remove(moby);
        return;
L229:
        if ((result & 2) == 0) {
            goto Lpost;
        }
        if (pvars->h234 != 1) {
            goto L249;
        }
        enemy_pair_anim_blend(moby, 0x14, 0, 8);
        moby_anim_blend(pvars->p2EC, 0xB, 0, 8);
L244:
        moby_set_state(moby, 4, 2);
        goto Lpost;
L249:
        moby_set_state(moby, 2, 1);
        pvars->w2E0 = (rand_int(0x244, 0x258) * 5 + 2) / 6;
        goto Lpost;
    default:
        break;
    }
Lpost:
    if (pvars->p2EC[0x42] == 0xB) {
        if ((frame_counter & 3) == (((s32)moby >> 8) & 3)) {
            *(vu0_q *)&tmp_a = *(vu0_q *)&pvars->v300;
            *(vu0_q *)&tmp_b = *(vu0_q *)&pvars->v220;
            math_lerp_vec4(&pvars->v300, &tmp_a, &tmp_b, 0.075f);
            vp = joint_mtx;
            moby_joint_matrix(pvars->p2EC, pvars->w2F4, vp);
            vec_sub_ab(&tmp_a, &pvars->v300, &joint_pos);
            vec_set_length(&tmp_a, &tmp_a, 0.70000005f);
            ep = &joint_pos;
            xy_length = vec_length_xy(vp);
            megabot_spawn_shot(moby, ep, &tmp_a, 3, -fast_atan2(xy_length, *(f32 *)(joint_mtx + 8)), 10.0f);
            particle_spawn_sparkle((f32 *)ep, 4.0f, 8, 5.0f, 0.0f, 0x5F005F00, 0, 2, (f32 *)final_boss_zero_vector, 0);
            pvars->w2F4 = pvars->w2F4 + 1;
            if (pvars->w2F4 >= 6) {
                pvars->w2F4 = 0;
            }
        }
        pvars->w2F0 = pvars->w2F0 + 1;
        if (pvars->w2F0 >= 0xC9) {
            moby_anim_blend(pvars->p2EC, 0x11, 0, 8);
        }
    }
    if (pvars->p2EC[0x42] == 0x11) {
        pvars->w2F0 = 0;
        if (pvars->p2EC[0x60] & 2) {
            *(vu0_q *)&pvars->v300 = *(vu0_q *)&pvars->v220;
            vec_sub_ab(&tmp_a, &pvars->v300, moby + 0x10);
            tmp_a.z = 0.0f;
            vec_set_length(&tmp_a, &tmp_a, -8.0f);
            vec_add_ab(&pvars->v300, &pvars->v300, &tmp_a);
            moby_anim_blend(pvars->p2EC, 0xB, 0, 0xC);
        }
    }
    switch (moby[0x20]) {
    case 1:
    case 2:
        break;
    case 3:
        if ((moby[0x60] & 2) == 0) {
            goto Lend;
        }
        enemy_pair_anim_blend(moby, 0x14, 0, 8);
        moby_anim_blend(pvars->p2EC, 0xB, 0, 8);
        moby_set_state(moby, 4, -1);
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            *(vu0_q *)&pvars->v300 = *(vu0_q *)&pvars->v220;
            vec_sub_ab(&tmp_a, &pvars->v300, moby + 0x10);
            tmp_a.z = 0.0f;
            vec_set_length(&tmp_a, &tmp_a, -8.0f);
            vec_add_ab(&pvars->v300, &pvars->v300, &tmp_a);
        }
        if (moby[0x42] == 5) {
            walker_step_facing_point(moby, (u8 *)pvars + 0x220);
        }
        target_visible = 1;
        if (pvars->w314 != -1) {
            if (point_in_shape_group((u8 *)pvars + 0x220, pvars->w314) != 0) {
                target_visible = 0;
            }
        }
        if (target_visible == 0) {
            goto L474;
        }
        if ((u16)(*(u16 *)(moby + 0xB2) - 0x3F) < 2) {
            goto L474;
        }
        if (!(vec_distance_xy(moby + 0x10, (u8 *)pvars + 0x220) < 15.0f)) {
            goto L482;
        }
        if (!(angle_between(*(f32 *)(moby + 0xF8), fast_atan2(pvars->v220.x - *(f32 *)(moby + 0x10), pvars->v220.y - *(f32 *)(moby + 0x14))) < 0.08726646f)) {
            goto L482;
        }
L474:
        if (moby[0x43] == 2) {
            goto L482;
        }
        moby_anim_blend(moby, 2, 0, 8);
L482:
        if (target_visible == 0) {
            goto L500;
        }
        if ((u16)(*(u16 *)(moby + 0xB2) - 0x3F) < 2) {
            goto L500;
        }
        if (20.0f < vec_distance_xy(moby + 0x10, (u8 *)pvars + 0x220)) {
            goto L517;
        }
L500:
        if (!(0.7853982f < angle_between(*(f32 *)(moby + 0xF8), fast_atan2(pvars->v220.x - *(f32 *)(moby + 0x10), pvars->v220.y - *(f32 *)(moby + 0x14))))) {
            goto Lend;
        }
L517:
        if (moby[0x43] == 5) {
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
extern void enemy_pair_killed(void *);
extern void group_alert_same_class(void *);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern s32 enemy_infection_update(void *, void *, s32);
extern void moby_attach_to_joint(void *, s32, s32, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Per-frame shared enemy work: first-update setup, hit reaction and group alert, infection,
   holding the partner, roster entry and target search, which depend on whether it is infected.
   Returns 1 when the moby should be removed, else 0. */
s32 enemy_pair_update_common(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    if (moby[0x20] == 0 && enemy_pair_init(moby) != 0) return 1;
    if (pvars[0x3E] == 2) goto done;
    if (func_L01_00452FB0(moby, pvars + 0x160, 0, 0, 0) != 0) group_alert_same_class(moby);
    enemy_infection_update(moby, pvars + 0x30, 0);
    if (pvars[0x5E] != 0) {
done:
        enemy_pair_killed(moby);
        return 1;
    }
    moby_attach_to_joint(moby, *(s32 *)(pvars + 0x2EC), 0, 0);
    if (pvars[0x5F] != 0) {
        if ((*(unsigned long *)(moby + 0x30) & 0x104100000000ul) != 0x4100000000ul || *(s32 *)(moby + 0x98) != 0) {
            enemy_roster_add(moby, 5);
        }
        if (moby[0x95] == 0) enemy_find_target(moby, *(s32 *)(pvars + 0x2D0), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(pvars + 0x2D4), 10.0f, 1.0f);
        else enemy_find_target(moby, *(s32 *)(pvars + 0x2D8), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(pvars + 0x2DC), 10.0f, 1.0f);
    } else {
        if ((*(unsigned long *)(moby + 0x30) & 0x104100000000ul) != 0x4100000000ul || *(s32 *)(moby + 0x98) != 0) {
            enemy_roster_add(moby, 3);
        }
        if (moby[0x95] == 0) enemy_find_target(moby, *(s32 *)(pvars + 0x2D0), 0, 0, 0, 0, 1, 0, 0, 1, *(f32 *)(pvars + 0x2D4), 10.0f, 1.0f);
        else enemy_find_target(moby, *(s32 *)(pvars + 0x2D8), 0, 0, 0, 0, 1, 0, 0, 1, *(f32 *)(pvars + 0x2DC), 10.0f, 1.0f);
    }
    return 0;
}
/* localdecomp:end func_L20_003FACD8 */

/* localdecomp:start func_L20_003FAF10 */
typedef struct { u8 p0[0x24]; f32 f24; } EnemyPairClass;
typedef struct {
    u8 p0[0x24]; EnemyPairClass *p24; u8 p28[4]; f32 f2C; u8 p30[2]; s16 h32; u16 h34;
    u8 p36[0x32]; u8 *p68; u8 p6C[0x2C]; s32 w98; u8 p9C[0x16]; s16 hB2;
} EnemyPairMoby;
typedef struct {
    u8 p0[0x30]; f32 f30; s16 h34; u8 p36[3]; u8 b39; u8 p3A[4]; u8 b3E; u8 p3F[1]; f32 f40;
    u8 p44[0x14]; u8 b58; u8 p59; u8 b5A; u8 p5B[0x15]; f32 f70; f32 f74; f32 f78; f32 f7C; f32 f80;
    u8 p84[0x18]; f32 f9C; f32 fA0; u8 pA4[8]; s32 wAC; u8 pB0[0xC0]; u8 b170; u8 p171[0x1F];
    f32 f190; f32 f194; u8 p198[4]; f32 f19C; u8 p1A0[8]; u8 b1A8; u8 p1A9[0x2E];
    u8 b1D7; u8 b1D8; u8 b1D9; u8 b1DA; u8 b1DB; u8 p1DC[0x64]; void *w240; u8 p244[0xA8];
    EnemyPairMoby *w2EC; u8 p2F0[8]; s32 w2F8; u8 p2FC[0x14]; s32 w310;
} EnemyPairPvars;
extern void walker_set_params(void *, f32, f32, f32, f32);
extern u8 *moby_spawn(s32, s32);
extern void moby_follow_parent(u8 *, u8 *);
extern void moby_set_state(void *, s32, s32);
extern void enemy_pair_anim_blend(void *, s32, s32, s32);
extern void moby_sounds_stop(void *, s32);

/* First-update setup: fills the pvars with movement, health and attack settings, spawns the
   partner moby (class 0x1E00), doubles both scales and sets the starting state and animation.
   Always returns 0. */
s32 enemy_pair_init(void *moby_arg)
{
    EnemyPairMoby *moby = (EnemyPairMoby *)moby_arg;
    EnemyPairPvars *pvars = (EnemyPairPvars *)moby->p68;
    u8 one;

    pvars->f190 = 0.5f;
    pvars->b170 = 6;
    pvars->b1A8 = 3;
    pvars->f19C = 0.15f;
    one = 1;
    pvars->b1DB = 0xFF;
    pvars->f194 = 0.5f;
    pvars->f70 = 0.7f;
    pvars->f74 = 0.5f;
    pvars->f78 = 0.75f;
    pvars->f7C = 1.0f;
    pvars->f80 = 1.4835298f;
    pvars->fA0 = 0.34906584f;
    pvars->f9C = 0.00392f;
    pvars->b1D7 = one;
    pvars->b1D8 = 0;
    pvars->b1D9 = 0;
    pvars->b1DA = 0;
    if (moby->hB2 != 0x25) {
        pvars->wAC = pvars->w310;
    }
    walker_set_params(moby, 0.0056000003f, 0.10000001f, 0.010053097f, 0.25132743f);
    pvars->b58 = 0x14;
    pvars->b5A = 0xE;
    if (pvars->h34 == 0) {
        pvars->h34 = 100;
        pvars->f30 = 100.0f;
    }
    pvars->b39 = one;
    pvars->b3E = one;
    pvars->f40 = 2.0f;
    pvars->w2EC = (EnemyPairMoby *)moby_spawn(0x1E00, 0x80);
    if (pvars->w2EC) {
        pvars->w240 = pvars->w2EC;
    }
    moby_follow_parent((u8 *)pvars->w2EC, (u8 *)moby);
    moby->h32 = 0xFF;
    moby->f2C = moby->p24->f24 + moby->p24->f24;
    pvars->w2EC->f2C = pvars->w2EC->p24->f24 + pvars->w2EC->p24->f24;
    moby_set_state(moby, 1, 0);
    enemy_pair_anim_blend(moby, 0, 0, 0);
    if (pvars->w2F8) {
        moby->w98 = 0;
        moby->h34 = (moby->h34 | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
    }
    return 0;
}
/* localdecomp:end func_L20_003FAF10 */
