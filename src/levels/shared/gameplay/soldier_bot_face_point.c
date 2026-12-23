#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_05.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l05_001e2680.h"
#include "names/levels/single/d_l05_001e2700.h"
#include "names/variants/levels/shared/gameplay/soldier_bot_face_point.h"
#include "vu0.h"

typedef struct { u8 pad[0x3EC]; void *x3EC; u8 pad2[4]; s16 x3F4; } V_35EE8;
typedef struct { u8 pad[0x68]; V_35EE8 *x68; } O_35EE8;

/* localdecomp:start func_L05_00355DD8 */
extern f32 fast_atan2(f32, f32);
extern void walker_step_in_place_yaw(void *, f32);
extern void walker_frame_move_to(void *, void *);

/* Keeps the bot where it stands while turning it towards the point; with pvars +0x3DA set it
   only holds its position through the walker. */
void soldier_bot_face_point(u8 *moby, vu0_v4 *point) {
    vu0_v4 point_copy = *point;
    vu0_v4 offset;
    if (*(s16 *)(*(u8 **)(moby + 0x68) + 0x3DA) == 0) {
        f32 x = point_copy.x;
        f32 y = point_copy.y;
        walker_step_in_place_yaw(moby, fast_atan2(x - *(f32 *)(moby + 0x10), y - *(f32 *)(moby + 0x14)));
    } else {
        vec_sub_ab(&offset, &point_copy, moby + 0x10);
        walker_frame_move_to(moby, moby + 0x10);
    }
}
/* localdecomp:end func_L05_00355DD8 */

/* localdecomp:start func_L05_00355E58 */
typedef int u128_t __attribute__((mode(TI)));
typedef union { u128_t q; f32 f[4]; } Vec4;
extern f32 soldier_bot_distance_to_point(u8 *, Vec4 *);
extern s32 float_within(f32, f32, f32);
/* Returns 1 when the point is under 3 units away and about level with 1 unit above the moby
   (tolerance 1.5): probably melee range. */
s32 soldier_bot_point_in_close_range(u8 *moby, Vec4 *point) {
    s32 result = 0;
    Vec4 point_copy;
    point_copy = *point;
    if (soldier_bot_distance_to_point(moby, &point_copy) < 3.0f) {
        result = float_within(*(f32 *)(moby + 24) + 1.0f, point->f[2], 1.5f) != 0;
    }
    return result;
}
/* localdecomp:end func_L05_00355E58 */

/* localdecomp:start func_L05_00355EE8 */
extern s32 soldier_bot_is_flying(u8 *a0);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void soldier_bot_anim_blend();

/* Starts the bot's moving animation: on torso only (sequence 5) when flying, otherwise on legs
   and torso, sequence 5 or 6 by pvars +0x3F4. */
void soldier_bot_start_move_anim(O_35EE8 *moby) {
    V_35EE8 *pvars = moby->x68;
    if (soldier_bot_is_flying((u8 *)moby) == 0) {
        if (pvars->x3F4 != 0) {
            soldier_bot_anim_blend(moby, 5, 0, 8);
        } else {
            soldier_bot_anim_blend(moby, 6, 0, 8);
        }
    } else {
        moby_anim_blend(pvars->x3EC, 5, 0, 8);
    }
}
/* localdecomp:end func_L05_00355EE8 */

/* localdecomp:start func_L05_00355F60 */
extern s32 soldier_bot_has_line_of_fire(u8 *);
extern s32 soldier_bot_no_ally_in_line_of_fire(u8 *);

/* Returns whether the bot may fire: with pvars byte +0x5F set (infected) it needs a line of
   fire; otherwise it needs its group's firing turn (+0xBC zero) and no other Soldier Bot in the
   way. */
s32 soldier_bot_can_fire(u8 *moby) {
    s32 result;
    if ((*(u8 **)(moby + 104))[95] != 0) {
        return soldier_bot_has_line_of_fire(moby);
    }
    result = 0;
    if (moby[188] == 0) {
        result = soldier_bot_no_ally_in_line_of_fire(moby) != 0;
    }
    return result;
}
/* localdecomp:end func_L05_00355F60 */

/* localdecomp:start func_L05_00355FB0 */
extern s32 moby_group_total;
extern void *moby_groups[];
extern void alert_group_e81e0(s32, s32);
/* Takes the firing turn for the moby's group: if the moby's byte +0xBC is 0, sets it to 1 on
   every group member and back to 0 on the moby itself. */
void soldier_bot_claim_fire_turn(u8 *moby) {
    if (moby[188] == 0) {
        s32 group = moby[33];
        if (group < moby_group_total && moby_groups[group] != 0) {
            alert_group_e81e0(group, 1);
            moby[188] = 0;
        }
    }
}
/* localdecomp:end func_L05_00355FB0 */

/* localdecomp:start func_L05_00356018 */
extern void *moby_groups[];
extern s32 moby_group_total;
extern void alert_group_e81e0(s32, s32);
/* Gives up the firing turn: if the moby holds it (byte +0xBC is 0), clears that byte on every
   member of its group. */
void soldier_bot_release_fire_turn(u8 *moby) {
    if (moby[188] == 0) {
        u8 group = moby[33];
        if (group < moby_group_total && ((s32 *)&moby_groups)[group] != 0) {
            alert_group_e81e0(group, 0);
        }
    }
}
/* localdecomp:end func_L05_00356018 */

/* localdecomp:start func_L05_00356070 */
extern f32 frame_load;
extern f32 D_L05_001DF6D0;

/* Returns 1 when both floats D_L05_001DF6D0 and `frame_load` are below the limit. */
s32 frame_load_below(f32 limit) {
    s32 result;

    result = 0;
    if ((D_L05_001DF6D0 < limit) && (frame_load < limit)) {
        result = 1;
    }
    return result;
}
/* localdecomp:end func_L05_00356070 */

/* localdecomp:start func_L05_003560A8 */
__asm__(".extern D_L05_001DD600, 8");
extern u8 D_L05_001DD600[8];
/* When a1 is 2, stores 12 through a2 and returns the data at D_L05_001DD600; otherwise returns
   0. */
u8 *func_L05_003560A8(s32 a0, s32 a1, s32 *a2) {
    if (a1 == 2) {
        *a2 = 12;
        return D_L05_001DD600;
    }
    return 0;
}
/* localdecomp:end func_L05_003560A8 */

/* localdecomp:start func_L05_003560C8 */
typedef union Mo_60C8_ { u8 b[0x100]; s8 c[0x100]; s16 h[0x80]; u16 uh[0x80]; s32 i[0x40]; u32 u[0x40]; f32 f[0x40]; void *p[0x40]; union Pv_60C8_ *pv[0x40]; union Mo_60C8_ *mp[0x40]; u128_t q[0x10]; } Mo_60C8;
typedef union Pv_60C8_ { u8 b[0x420]; s8 c[0x420]; s16 h[0x210]; u16 uh[0x210]; s32 i[0x108]; u32 u[0x108]; f32 f[0x108]; void *p[0x108]; Mo_60C8 *mp[0x108]; u128_t q[0x42]; } Pv_60C8;
typedef struct { s32 n; s32 pad[3]; u128_t pt[1]; } MapPath;
typedef struct { u8 x0[2]; s16 n; u8 x4[0xC]; s32 *list; u8 x14[0x1C]; } MapArea;
typedef struct { u8 x0[0x30]; MapArea a[1]; } Zones_60C8;
typedef struct { u8 x0[0x30]; u128_t pos; u8 x40[0x40]; } MapCuboid;

extern s32 moby_group_total;
extern void *moby_groups[];
extern void moby_anim_blend(void *, s32, s32, s32);
extern void walker_frame_move_to(void *, void *);
extern s32 soldier_bot_is_flying(u8 *);
extern f32 soldier_bot_distance_to_point(u8 *, Vec4 *);
extern s32 soldier_bot_point_in_close_range(u8 *, Vec4 *);
extern s32 soldier_bot_can_fire(u8 *);
extern void soldier_bot_claim_fire_turn(u8 *);
extern void soldier_bot_release_fire_turn(u8 *);
extern void soldier_bot_anim_blend();
extern s32 soldier_bot_no_ally_in_line_of_fire(u8 *);
extern void soldier_bot_start_move_anim(O_35EE8 *);
extern s32 soldier_bot_update_common(u8 *);
extern void moby_sounds_stop(Mo_60C8 *, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void soldier_bot_destroy(u8 *, s32);
extern void moby_remove(u8 *);
extern s32 moby_substate_entered(Mo_60C8 *);
extern s32 rand_int(s32, s32);
extern s32 timer_tick_short_003560C8(void *);
extern s32 timer_tick_003560C8(void *);
extern s32 walker_frame_move_to_003560C8(void *, void *);
extern s32 soldier_bot_face_point_003560C8(u8 *, vu0_v4 *);
extern void moby_set_state(void *, s32, s32);
extern void teleport_fade_start(Mo_60C8 *, u8 *, u8 *, s32, s32, s32, s32, s32, s32, s32);
extern s32 enemy_knockback_update(Mo_60C8 *, u8 *);
extern s32 moby_state_entered(Mo_60C8 *);
extern void walker_set_params(Mo_60C8 *, f32, f32, f32, f32);
extern void walker_set_path(Mo_60C8 *, MapPath *, s32, s32);
extern s32 map_path_start_by_index(Mo_60C8 *, s32);
extern s32 walker_follow_path_by_index(Mo_60C8 *, s32);
extern s32 walker_turn_towards_point(Mo_60C8 *, void *);
extern void walker_turn_towards_direction(Mo_60C8 *, void *);
extern s32 rand_below(s32);
extern f32 *moby_damage_record(Mo_60C8 *);
extern s32 moby_group_count(s32, s32, s32);
extern s32 walker_jump_step(Mo_60C8 *, f32, f32, f32);
extern f32 moby_anim_frame_number(Mo_60C8 *);
extern void walker_step_in_place(Mo_60C8 *);
extern f32 vec_distance_xy(void *, void *);
extern f32 vec_distance(void *, void *);
extern s32 walker_step_facing_point(Mo_60C8 *, void *);
extern void walker_step(Mo_60C8 *, void *, f32);
extern f32 angle_between(f32, f32);
extern void walker_turn_towards(Mo_60C8 *, f32);
extern f32 rand_range(f32, f32);
extern void nav_goal_set_moby(Mo_60C8 *, Mo_60C8 *, u8 *);
extern void nav_goal_update(Mo_60C8 *, u8 *, s32, s32);
extern void walker_step_weaving(Mo_60C8 *, u8 *, f32);
extern s32 soldier_bot_target_ahead();
extern s32 soldier_bot_path_clear_high(Mo_60C8 *);
extern s32 soldier_bot_path_clear_low(Mo_60C8 *);
extern s32 func_L05_00355AE8(void *);
extern void nav_goal_set_point(Mo_60C8 *, Vec4 *, u8 *);
extern f32 dist2_xy(void *, void *);
extern void soldier_bot_pick_move_mode();
extern f32 soldier_bot_point_distance(Mo_60C8 *, Vec4 *, Vec4 *);
extern void soldier_bot_fire(u8 *);
extern s32 moby_is_point_in_front();
extern s32 func_L05_00355B80(void *);
extern s32 camera_scripted_cond(Mo_60C8 *);
extern f32 soldier_bot_distance_to_moby(Mo_60C8 *, Mo_60C8 *);
extern void moby_point_position(s32, s32, void *);
extern void vec_scale(void *, void *, f32);
extern void ball_damage_pushed(Mo_60C8 *, f32, Vec4 *, s32, f32, f32, s32, s32, s32);
extern void soldier_bot_torso_place();
extern void soldier_bot_frame_end(u8 *);

extern s32 game_mode_current;
extern s32 level_current;
extern s32 D_L05_001DBBE0;
extern s32 frame_counter;
extern u8 *moby_array;
extern MapPath *map_path_table[];
extern u8 *areas;
extern MapCuboid *cuboids;

/* Per-frame update of the Soldier Bot: its legs (this moby) and torso (pvars +0x3EC). Handles
   hiding and damage, alerting and shooting, the state machine that walks or flies it along paths
   and cuboids, then places the torso. */
void soldier_bot_update(Mo_60C8 *moby) {
    Pv_60C8 *pvars;
    s32 anim_done;
    Vec4 sp10;
    Vec4 sp20;
    Vec4 sp30;
    Vec4 sp40;
    Vec4 sp50;
    Vec4 sp60;

    pvars = moby->pv[0x68/4];
    if ((pvars->i[0x3A0/4] != 0) && ((moby->b[0x34] ^ 1) & 1)) {
        moby->i[0x98/4] = 0;
        moby->uh[0x34/2] = (moby->uh[0x34/2] | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
        if ((pvars != 0) && (pvars->mp[0x3EC/4] != 0)) {
            pvars->mp[0x3EC/4]->uh[0x34/2] |= 0x41;
            pvars->mp[0x3EC/4]->uh[0x34/2] &= 0xEFFF;
            pvars->mp[0x3EC/4]->i[0x98/4] = 0;
            moby_sounds_stop(pvars->mp[0x3EC/4], 1);
            pvars->mp[0x3EC/4]->uh[0x34/2] |= 4;
            pvars->mp[0x3EC/4]->uh[0x34/2] |= 2;
        }
    }
    if (soldier_bot_update_common(moby->b) != 0) {
        return;
    }
    if (game_mode_current == 2) {
        if ((moby->b[0x34] ^ 1) & 1) {
            moby->i[0x98/4] = 0;
            moby->uh[0x34/2] = (moby->uh[0x34/2] | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
            pvars->mp[0x3EC/4]->uh[0x34/2] |= 0x41;
            pvars->mp[0x3EC/4]->uh[0x34/2] &= 0xEFFF;
            pvars->mp[0x3EC/4]->i[0x98/4] = 0;
            moby_sounds_stop(pvars->mp[0x3EC/4], 1);
            pvars->i[0x400/4] = 1;
        }
        return;
    }
    if (pvars->i[0x400/4] != 0) {
        moby->uh[0x34/2] &= 0xFFBE;
        moby->uh[0x34/2] |= moby->mp[0x24/4]->uh[0x44/2] & 0x1000;
        moby->i[0x98/4] = moby->mp[0x24/4]->i[0x10/4];
        pvars->mp[0x3EC/4]->uh[0x34/2] &= 0xFFBE;
        pvars->mp[0x3EC/4]->uh[0x34/2] |= pvars->mp[0x3EC/4]->mp[0x24/4]->uh[0x44/2] & 0x1000;
        pvars->mp[0x3EC/4]->i[0x98/4] = pvars->mp[0x3EC/4]->mp[0x24/4]->i[0x10/4];
        pvars->i[0x400/4] = 0;
    }
    if (pvars->h[0x3DA/2] != 0) {
        moby->uh[0x34/2] |= 0x100;
    }
    if (pvars->f[0x30/4] <= 0.0f) {
        moby_play_sound(5, 0, moby);
        soldier_bot_destroy(moby->b, 0);
        moby_remove(moby->b);
        return;
    }
    if ((moby->b[0x34] ^ 1) & 1) {
        D_L05_001DBBE0 |= 1;
        if (moby->i[0x98/4] == 0) {
            moby->i[0x98/4] = moby->mp[0x24/4]->i[0x10/4];
            moby->uh[0x34/2] |= 0x1000;
        }
    }
    /* Sub-state: the alert and shooting posture, run alongside the state below. */
    switch (moby->b[0x95]) {
    case 0:
        if ((moby_substate_entered(moby) != 0) && (pvars->h[0x3D6/2] == 0)) {
            if (!((pvars->i[0x3A0/4] != 0) && (pvars->i[0x3C4/4] < 0))) {
                pvars->h[0x3D6/2] = (rand_int(0, 0x1E) * 5 + 2) / 6;
            }
            if (level_current != 0x11) {
                pvars->i[0x3C4/4] = 0;
            }
        }
        if ((pvars->h[0x234/2] == 1) && (timer_tick_short_003560C8(pvars->b + 0x3D6) != 0)) {
            if (pvars->i[0x3A0/4] != 0) {
                if (pvars->i[0x3C4/4] >= 0) {
                    moby->b[0x95] = 1;
                    break;
                }
                moby->uh[0x34/2] &= 0xFFBE;
                moby->uh[0x34/2] |= moby->mp[0x24/4]->uh[0x44/2] & 0x1000;
                moby->i[0x98/4] = moby->mp[0x24/4]->i[0x10/4];
                pvars->mp[0x3EC/4]->uh[0x34/2] &= 0xFFBE;
                pvars->mp[0x3EC/4]->uh[0x34/2] |= pvars->mp[0x3EC/4]->mp[0x24/4]->uh[0x44/2] & 0x1000;
                pvars->mp[0x3EC/4]->i[0x98/4] = pvars->mp[0x3EC/4]->mp[0x24/4]->i[0x10/4];
                pvars->i[0x3A0/4] = 0;
            }
            pvars->mp[0x3EC/4]->uh[0x34/2] &= 0xFFFD;
            pvars->mp[0x3EC/4]->uh[0x34/2] &= 0xFFFB;
            moby_set_state(moby, 0xA, 2);
        }
        break;
    case 1:
        if (pvars->i[0x3A0/4] != 0) {
            if (timer_tick_003560C8(pvars->b + 0x3C4) != 0) {
                teleport_fade_start(moby, moby->b + 0x10, moby->b + 0xF0, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                teleport_fade_start(pvars->mp[0x3EC/4], pvars->mp[0x3EC/4]->b + 0x10, pvars->mp[0x3EC/4]->b + 0xF0, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                pvars->i[0x3A0/4] = 0;
                moby_set_state(moby, 0xA, 2);
            }
        } else if (pvars->h[0x234/2] == 1) {
            moby_set_state(moby, 0xA, 2);
        } else if (timer_tick_003560C8(pvars->b + 0x3D0) != 0) {
            moby_set_state(moby, 1, 0);
        }
        break;
    case 2:
        if (moby_substate_entered(moby) != 0) {
            pvars->mp[0x3EC/4]->uh[0x34/2] &= 0xFFFD;
            pvars->mp[0x3EC/4]->uh[0x34/2] &= 0xFFFB;
            pvars->mp[0x3EC/4]->uh[0x34/2] &= 0xFFFE;
            pvars->mp[0x3EC/4]->uh[0x34/2] &= 0xFFBF;
            moby->uh[0x34/2] &= 0xFFBA;
        } else if ((pvars->h[0x234/2] != 1) && (pvars->i[0x3E0/4] != 2)) {
            moby_set_state(moby, 1, 1);
            soldier_bot_anim_blend(moby, 8, 0, 8);
            pvars->i[0x3D0/4] = (rand_int(0x244, 0x258) * 5 + 2) / 6;
            soldier_bot_release_fire_turn(moby->b);
        }
        break;
    case 3:
        if (moby_substate_entered(moby) != 0) {
            soldier_bot_release_fire_turn(moby->b);
            if ((moby->b[0x42] == 0x10) || (moby->b[0x43] == 0x10)) {
                moby->f[0x48/4] = 2.0f;
                pvars->mp[0x3EC/4]->f[0x48/4] = 2.0f;
            }
            moby_play_sound(7, 0, moby);
        }
        {
            s32 r = enemy_knockback_update(moby, pvars->b + 0x160);
            if (pvars->f[0x30/4] <= 0.0f) {
                soldier_bot_destroy(moby->b, 0);
                moby_play_sound(5, 0, moby);
                moby_remove(moby->b);
                return;
            }
            if (r & 2) {
                moby->f[0x48/4] = 1.0f;
                pvars->mp[0x3EC/4]->f[0x48/4] = 1.0f;
                moby_set_state(moby, 0xA, 2);
                if ((soldier_bot_is_flying(moby->b) == 0) && (soldier_bot_point_in_close_range(moby->b, (Vec4 *)(pvars->b + 0x220)) != 0)) {
                    moby_set_state(moby, 0x10, -1);
                    soldier_bot_anim_blend(moby, 0xF, 3, 2);
                }
            }
        }
        break;
    case 4:
    case 5:
        break;
    }
    /* Main state. */
    switch (moby->b[0x20]) {
    case 1:
        if (moby_state_entered(moby) != 0) {
            u8 a;
            u8 b;
            pvars->mp[0x3EC/4]->b[0x20] = 4;
            walker_set_params(moby, 0.012f, 0.052f, 0.020943953f, 0.17453294f);
            a = 0;
            b = 0;
            if ((pvars->i[0x390/4] != -1) && (moby->b[0x95] == 0)) {
                MapPath *p;
                f32 d;
                u8 c;
                if (pvars->i[0x3FC/4] != 0) {
                    a = 0x13;
                    b = 2;
                    pvars->i[0xA8/4] |= 0x414;
                } else {
                    a = 4;
                    b = 4;
                }
                p = map_path_table[pvars->i[0x390/4]];
                sp10.q = p->pt[0];
                d = soldier_bot_distance_to_point(moby->b, &sp10);
                sp20.q = *(u128_t *)((u8 *)p + p->n * 16);
                {
                    s32 t = soldier_bot_distance_to_point(moby->b, &sp20) < d;
                    c = t;
                }
                if (c) {
                    walker_set_path(moby, p, 0, p->n - 1);
                } else {
                    walker_set_path(moby, p, p->n - 1, 0);
                }
            } else {
                if (moby->b[0x95] != 0) {
                    a = 2;
                    b = 2;
                }
                if (pvars->i[0x3FC/4] != 0) {
                    b = 2;
                }
                if (moby->b[0x42] == 9) {
                    b = 8;
                    a = 8;
                } else if (moby->b[0x42] == 0xD) {
                    b = 0xC;
                    a = 0xC;
                } else if (pvars->mp[0x3EC/4]->b[0x42] == 9) {
                    a = 8;
                    b = 8;
                } else if (((pvars->mp[0x3EC/4]->b[0x42] == 8) || (pvars->mp[0x3EC/4]->b[0x42] == 0xC)) && (moby->b[0x42] != 0xFF)) {
                    b = pvars->mp[0x3EC/4]->b[0x42];
                    a = moby->b[0x42];
                }
                if (pvars->i[0x3FC/4] != 0) {
                    pvars->i[0xA8/4] |= 0x414;
                    a = 0x13;
                }
            }
            if ((b == 8) || (b == 0xC)) {
                pvars->mp[0x3EC/4]->b[0x20] = 0;
            }
            if (moby->b[0x43] != a) {
                moby_anim_blend(moby, a, 0, 8);
            }
            if (pvars->mp[0x3EC/4]->b[0x43] != b) {
                moby_anim_blend(pvars->mp[0x3EC/4], b, 0, 8);
            }
        }
        if ((pvars->i[0x390/4] != -1) && (moby->b[0x95] == 0)) {
            s32 r;
            if (pvars->h[0x3DA/2] != 0) {
                r = map_path_start_by_index(moby, pvars->i[0x390/4]);
            } else {
                r = walker_follow_path_by_index(moby, pvars->i[0x390/4]);
            }
            if (r != 0) {
                moby_set_state(moby, 1, -1);
            } else if (soldier_bot_is_flying(moby->b) != 0) {
                walker_turn_towards_point(moby, &map_path_table[pvars->i[0x390/4]]->pt[pvars->h[0x138/2]]);
            }
        } else if (rand_below(0xFA) == 0) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            pvars->mp[0x3EC/4]->b[0x20] = 4;
            if (soldier_bot_is_flying(moby->b) != 0) {
                moby_anim_blend(pvars->mp[0x3EC/4], 3, 0, 0xC);
            } else if (moby->b[0x95] == 0) {
                soldier_bot_anim_blend(moby, 1, 0, 8);
            } else {
                soldier_bot_anim_blend(moby, 3, 0, 8);
            }
        }
        if (pvars->mp[0x3EC/4]->b[0x60] & 2) {
            moby_set_state(moby, moby->b[0x94], -1);
        }
        break;
    case 3:
        if ((pvars->i[0x3A0/4] != 0) && ((moby->b[0x34] ^ 1) & 1)) {
            moby->i[0x98/4] = 0;
            moby->uh[0x34/2] = (moby->uh[0x34/2] | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
            pvars->mp[0x3EC/4]->uh[0x34/2] |= 0x41;
            pvars->mp[0x3EC/4]->uh[0x34/2] &= 0xEFFF;
            pvars->mp[0x3EC/4]->i[0x98/4] = 0;
            moby_sounds_stop(pvars->mp[0x3EC/4], 1);
            pvars->mp[0x3EC/4]->uh[0x34/2] |= 2;
            pvars->mp[0x3EC/4]->uh[0x34/2] |= 4;
        }
        pvars->mp[0x3EC/4]->b[0x20] = 0x10;
        if (frame_counter >= 3) {
            Mo_60C8 *t = (Mo_60C8 *)(moby_array + pvars->i[0x3A4/4] * 0x100);
            f32 *hp = moby_damage_record(t);
            if ((t == 0) || (t->b[0x20] == 0xFE) || (t->b[0x20] == 0xFD) || ((hp != 0) && (*hp <= 0.0f))) {
                pvars->q[0x350/16] = ((Mo_60C8 *)(moby_array + pvars->i[0x3A4/4] * 0x100))->q[1];
                if (timer_tick_003560C8(pvars->b + 0x3C4) != 0) {
                    pvars->i[0x3A0/4] = 0;
                    pvars->i[0x3A4/4] = -1;
                    moby_set_state(moby, 1, 0);
                    teleport_fade_start(moby, moby->b + 0x10, moby->b + 0xF0, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                    teleport_fade_start(pvars->mp[0x3EC/4], pvars->mp[0x3EC/4]->b + 0x10, pvars->mp[0x3EC/4]->b + 0xF0, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                    pvars->mp[0x3EC/4]->uh[0x34/2] |= 2;
                    pvars->mp[0x3EC/4]->uh[0x34/2] |= 4;
                }
            }
        }
        break;
    case 4:
        pvars->mp[0x3EC/4]->b[0x20] = 0x10;
        if ((frame_counter >= 3) && (moby_group_count(pvars->i[0x3A8/4], -1, 1) == 0)) {
            if (timer_tick_003560C8(pvars->b + 0x3C4) != 0) {
                pvars->i[0x3A0/4] = 0;
                moby_set_state(moby, 1, 0);
                teleport_fade_start(moby, moby->b + 0x10, moby->b + 0xF0, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                teleport_fade_start(pvars->mp[0x3EC/4], pvars->mp[0x3EC/4]->b + 0x10, pvars->mp[0x3EC/4]->b + 0xF0, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                pvars->mp[0x3EC/4]->uh[0x34/2] |= 2;
                pvars->mp[0x3EC/4]->uh[0x34/2] |= 4;
            }
        }
        break;
    case 5:
        pvars->mp[0x3EC/4]->b[0x20] = 0x10;
        if (moby_state_entered(moby) != 0) {
            pvars->i[0x3E4/4] = 0;
        }
        if (frame_counter >= 3) {
            if (pvars->i[0x3E4/4] == 0) {
                if (pvars->i[0x39C/4] > 0) {
                    pvars->i[0x3E4/4] = 1;
                    if (moby->b[0x21] != 0xFF) {
                        s16 *q = ((s16 **)moby_groups)[moby->b[0x21]];
                        while ((moby->b[0x21] != 0xFF) && (moby->b[0x21] <= moby_group_total) && (q != 0)
                               && ((q[-1] >= 0) || (q == ((s16 **)moby_groups)[moby->b[0x21]]))) {
                            Mo_60C8 *e = (Mo_60C8 *)(moby_array + ((*q & 0x7FFF) << 8));
                            if (e == 0) {
                                break;
                            }
                            if ((e->h[0xAA/2] == 0x1625) && (e->pv[0x68/4] != 0)) {
                                e->pv[0x68/4]->i[0x39C/4]--;
                            }
                            q++;
                        }
                    }
                }
                if (pvars->i[0x3E4/4] == 0) {
                    break;
                }
            }
            if (timer_tick_003560C8(pvars->b + 0x3C4) != 0) {
                pvars->i[0x3A0/4] = 0;
                moby_set_state(moby, 1, 0);
                teleport_fade_start(moby, moby->b + 0x10, moby->b + 0xF0, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                teleport_fade_start(pvars->mp[0x3EC/4], pvars->mp[0x3EC/4]->b + 0x10, pvars->mp[0x3EC/4]->b + 0xF0, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                pvars->mp[0x3EC/4]->uh[0x34/2] |= 2;
                pvars->mp[0x3EC/4]->uh[0x34/2] |= 4;
            }
        }
        break;
    case 7:
        pvars->mp[0x3EC/4]->b[0x20] = 0x10;
        break;
    case 8:
        if (moby_state_entered(moby) != 0) {
            pvars->f[0x1B8/4] = 2.0f;
            pvars->f[0x1BC/4] = 2.0f;
        }
        if (pvars->f[0x3B0/4] < 1.0f) {
            pvars->f[0x3B0/4] += 0.018000001f;
            if (pvars->f[0x3B0/4] > 1.0f) {
                pvars->f[0x3B0/4] = 1.0f;
            }
            moby->f[0x2C/4] = moby->mp[0x24/4]->f[0x24/4] * pvars->f[0x3B0/4];
            pvars->mp[0x3EC/4]->f[0x2C/4] = pvars->mp[0x3EC/4]->mp[0x24/4]->f[0x24/4] * pvars->f[0x3B0/4];
        }
        if (pvars->mp[0x3F0/4] != 0) {
            pvars->mp[0x3F0/4]->i[0x98/4] = 0;
        }
        if ((walker_jump_step(moby, 1.0f, 5.0f, 11.0f) != 0) || (moby_anim_frame_number(moby) > 20.0f)) {
            moby->f[0x48/4] = 1.0f;
            pvars->mp[0x3EC/4]->f[0x48/4] = 1.0f;
            walker_step_in_place(moby);
            pvars->f[0x1BC/4] = 0.5f;
            pvars->f[0x1B8/4] = 0.2f;
            if (pvars->h[0x3BA/2] != 0) {
                moby_set_state(moby, 9, 5);
                soldier_bot_anim_blend(moby, 4, 0, 8);
            } else {
                moby_set_state(moby, 1, 0);
                soldier_bot_anim_blend(moby, 0, 0, 8);
            }
        } else if (pvars->mp[0x3EC/4] != 0) {
            pvars->mp[0x3EC/4]->f[0x48/4] = moby->f[0x48/4];
        }
        if (pvars->mp[0x3F0/4] != 0) {
            pvars->mp[0x3F0/4]->i[0x98/4] = pvars->mp[0x3F0/4]->mp[0x24/4]->i[0x10/4];
        }
        break;
    case 9:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.012f, 0.052f, 0.020943953f, 0.17453294f);
        }
        if (vec_distance_xy(moby->b + 0x10, pvars->b + 0x360) > 0.5f) {
            walker_step_facing_point(moby, pvars->b + 0x360);
        } else {
            walker_step(moby, pvars->b + 0x360, pvars->f[0x3B4/4]);
        }
        if (pvars->h[0x234/2] == 1) {
            moby_set_state(moby, 0xA, 2);
        } else if (vec_distance_xy(moby->b + 0x10, pvars->b + 0x360) <= pvars->f[0xA4/4]) {
            if (pvars->f[0xA0/4] < fabs_asm(angle_between(moby->f[0xF8/4], pvars->f[0x3B4/4]))) {
                walker_turn_towards(moby, pvars->f[0x3B4/4]);
            } else {
                walker_set_params(moby, 0.012f, 0.15f, 0.020943953f, 0.17453294f);
                moby_set_state(moby, 1, 0);
                soldier_bot_anim_blend(moby, 0, 0, 8);
            }
        }
        break;
    case 10:
        if (moby_state_entered(moby) != 0) {
            f32 a;
            moby->b[0xBE] &= 0xFE;
            if (pvars->h[0x3F4/2] != 0) {
                walker_set_params(moby, 0.012f, 0.052f, 0.020943953f, 0.17453294f);
            } else if (soldier_bot_is_flying(moby->b) != 0) {
                walker_set_params(moby, 0.012f, 0.15f, 0.0069813174f, 0.17453294f);
            } else {
                walker_set_params(moby, 0.012f, 0.15f, 0.020943953f, 0.17453294f);
            }
            pvars->i[0x3E4/4] = 0;
            a = rand_range(5.0f, 10.0f) * 0.017453292f;
            if (rand_below(2) != 0) {
                a = -a;
            }
            pvars->f[0x3E8/4] = a;
        }
        /* Movement mode chosen by `soldier_bot_pick_move_mode`. */
        switch (pvars->u[0x3E0/4]) {
        case 0:
            {
                if (moby_state_entered(moby) != 0) {
                    pvars->mp[0x3EC/4]->b[0x20] = 4;
                    soldier_bot_start_move_anim((O_35EE8 *)moby);
                    nav_goal_set_moby(moby, pvars->mp[0x230/4], pvars->b + 0x250);
                }
                if (pvars->mp[0x230/4] != pvars->mp[0x2A0/4]) {
                    nav_goal_set_moby(moby, pvars->mp[0x230/4], pvars->b + 0x250);
                }
                nav_goal_update(moby, pvars->b + 0x250, 0, 0);
                walker_step_weaving(moby, pvars->b + 0x250, pvars->f[0x3E8/4]);
                if ((soldier_bot_target_ahead(moby) != 0) && (moby->uh[0x96/2] >= 0x33)
                    && ((moby->uh[0x96/2] >= 0x65) || (rand_below(0x32) == 0)) && (soldier_bot_path_clear_high(moby) != 0)) {
                    if (soldier_bot_no_ally_in_line_of_fire(moby->b) != 0) {
                        moby_set_state(moby, 0xB, -1);
                    }
                }
            }
            break;
        case 1:
            if (moby_state_entered(moby) != 0) {
                s16 s;
                pvars->mp[0x3EC/4]->b[0x20] = 4;
                s = pvars->h[0x3F4/2];
                pvars->h[0x3F4/2] = 0;
                walker_set_params(moby, 0.012f, 0.15f, 0.020943953f, 0.17453294f);
                soldier_bot_start_move_anim((O_35EE8 *)moby);
                pvars->h[0x3F4/2] = s;
                if (pvars->h[0x3DA/2] == 0) {
                    nav_goal_set_moby(moby, pvars->mp[0x230/4], pvars->b + 0x250);
                }
            }
            if (pvars->h[0x3DA/2] != 0) {
                walker_frame_move_to(moby, pvars->mp[0x230/4]->b + 0x10);
            } else {
                u8 *r = pvars->b + 0x250;
                if (pvars->mp[0x230/4] != pvars->mp[0x2A0/4]) {
                    nav_goal_set_moby(moby, pvars->mp[0x230/4], r);
                }
                nav_goal_update(moby, r, 0, 0);
                walker_step_weaving(moby, r, pvars->f[0x3E8/4]);
            }
            break;
        case 4:
            sp10.q = pvars->q[0x350/16];
            if (soldier_bot_distance_to_point(moby->b, &sp10) < 0.75f) {
                pvars->mp[0x3EC/4]->b[0x20] = 1;
                if ((soldier_bot_is_flying(moby->b) == 0) && (soldier_bot_path_clear_low(moby) == 0)) {
                    moby_set_state(moby, 0xD, -1);
                } else {
                    moby_set_state(moby, 0xB, -1);
                }
                if (soldier_bot_is_flying(moby->b) == 0) {
                    moby->i[0x48/4] = 0;
                }
                pvars->mp[0x3EC/4]->i[0x48/4] = 0;
                pvars->i[0x3DC/4] = 0;
            } else {
                s32 r;
                if (moby_state_entered(moby) != 0) {
                    pvars->mp[0x3EC/4]->b[0x20] = 4;
                    soldier_bot_start_move_anim((O_35EE8 *)moby);
                    if (pvars->h[0x3DA/2] == 0) {
                        sp20.q = pvars->q[0x350/16];
                        nav_goal_set_point(moby, &sp20, pvars->b + 0x250);
                    }
                }
                if (pvars->h[0x3DA/2] != 0) {
                    r = walker_frame_move_to_003560C8(moby, pvars->b + 0x350);
                } else {
                    nav_goal_update(moby, pvars->b + 0x250, 0, 0);
                    r = walker_step_facing_point(moby, pvars->b + 0x250);
                    if (soldier_bot_is_flying(moby->b) != 0) {
                        if (pvars->i[0x3E4/4] != 0) {
                            walker_turn_towards_point(moby, pvars->b + 0x220);
                        } else if (dist2_xy(moby->b + 0x10, pvars->b + 0x350) < 25.0f) {
                            vec_sub_ab(&sp20, pvars->b + 0x220, pvars->b + 0x350);
                            walker_turn_towards_direction(moby, &sp20);
                        } else {
                            walker_turn_towards_point(moby, pvars->b + 0x350);
                        }
                    }
                }
                if (r & 3) {
                    pvars->i[0xF0/4]++;
                }
                if (pvars->i[0xF0/4] > 0x32) {
                    pvars->q[0x350/16] = moby->q[1];
                }
            }
            break;
        case 3:
            {
                s32 r;
                if (moby_state_entered(moby) != 0) {
                    MapPath *p;
                    pvars->mp[0x3EC/4]->b[0x20] = 4;
                    soldier_bot_start_move_anim((O_35EE8 *)moby);
                    p = map_path_table[pvars->i[0x380/4]];
                    if (pvars->h[0x3F6/2] != 0) {
                        f32 d;
                        u8 c;
                        sp10.q = p->pt[0];
                        d = soldier_bot_distance_to_point(moby->b, &sp10);
                        sp20.q = *(u128_t *)((u8 *)p + p->n * 16);
                        {
                            s32 t = soldier_bot_distance_to_point(moby->b, &sp20) < d;
                            c = t;
                        }
                        if (c) {
                            walker_set_path(moby, map_path_table[pvars->i[0x380/4]], 0, p->n - 1);
                        } else {
                            walker_set_path(moby, map_path_table[pvars->i[0x380/4]], p->n - 1, 0);
                        }
                        pvars->h[0x3F6/2] = 0;
                    }
                }
                if (pvars->h[0x3DA/2] != 0) {
                    r = map_path_start_by_index(moby, pvars->i[0x380/4]);
                } else {
                    r = walker_follow_path_by_index(moby, pvars->i[0x380/4]);
                }
                if (soldier_bot_is_flying(moby->b) != 0) {
                    u8 *pf = pvars->b + 0x70;
                    if (pvars->i[0x3E4/4] != 0) {
                        walker_turn_towards_point(moby, pvars->b + 0x220);
                    } else if (dist2_xy(moby->b + 0x10, &map_path_table[pvars->i[0x380/4]]->pt[*(s16 *)(pf + 0xC8)]) < 25.0f) {
                        if (*(s16 *)(pf + 0xC8) > *(s16 *)(pf + 0xCA)) {
                            vec_sub_ab(&sp10, &map_path_table[pvars->i[0x380/4]]->pt[*(s16 *)(pf + 0xC8) - 1], &map_path_table[pvars->i[0x380/4]]->pt[*(s16 *)(pf + 0xC8)]);
                        } else if (*(s16 *)(pf + 0xCA) > *(s16 *)(pf + 0xC8)) {
                            vec_sub_ab(&sp10, &map_path_table[pvars->i[0x380/4]]->pt[*(s16 *)(pf + 0xC8) + 1], &map_path_table[pvars->i[0x380/4]]->pt[*(s16 *)(pf + 0xC8)]);
                        } else {
                            vec_sub_ab(&sp10, pvars->b + 0x220, &map_path_table[pvars->i[0x380/4]]->pt[*(s16 *)(pf + 0xC8)]);
                        }
                        walker_turn_towards_direction(moby, &sp10);
                    } else {
                        walker_turn_towards_point(moby, &map_path_table[pvars->i[0x380/4]]->pt[*(s16 *)(pf + 0xC8)]);
                    }
                }
                if (r != 0) {
                    pvars->i[0x3DC/4] = 0;
                    pvars->h[0x3F6/2] = 1;
                    if (soldier_bot_path_clear_high(moby) != 0) {
                        if ((soldier_bot_is_flying(moby->b) == 0) && (soldier_bot_path_clear_low(moby) == 0)) {
                            moby_set_state(moby, 0xD, -1);
                        } else {
                            moby_set_state(moby, 0xB, -1);
                        }
                    } else {
                        moby_set_state(moby, 0xA, -1);
                    }
                }
            }
            break;
        case 2:
            {
                s32 r;
                if (moby_state_entered(moby) != 0) {
                    MapPath *p;
                    pvars->mp[0x3EC/4]->b[0x20] = 4;
                    if ((pvars->i[0x3F8/4] != 0) && (soldier_bot_is_flying(moby->b) == 0) && (pvars->i[0x3FC/4] == 0)) {
                        moby_set_state(moby, 0x11, -1);
                    } else {
                        soldier_bot_start_move_anim((O_35EE8 *)moby);
                    }
                    p = map_path_table[pvars->i[0x384/4]];
                    if (soldier_bot_is_flying(moby->b) != 0) {
                        walker_set_params(moby, 0.012f, pvars->f[0x3BC/4] * 0.020000001f, 0.0069813174f, 0.17453294f);
                    }
                    if (pvars->h[0x3F6/2] != 0) {
                        f32 d;
                        u8 c;
                        sp10.q = p->pt[0];
                        d = soldier_bot_distance_to_point(moby->b, &sp10);
                        sp20.q = *(u128_t *)((u8 *)p + p->n * 16);
                        {
                            s32 t = soldier_bot_distance_to_point(moby->b, &sp20) < d;
                            c = t;
                        }
                        if (c) {
                            walker_set_path(moby, map_path_table[pvars->i[0x384/4]], 0, p->n - 1);
                        } else {
                            walker_set_path(moby, map_path_table[pvars->i[0x384/4]], p->n - 1, 0);
                        }
                        pvars->h[0x3F6/2] = 0;
                    }
                }
                if (pvars->h[0x3DA/2] != 0) {
                    r = map_path_start_by_index(moby, pvars->i[0x384/4]);
                } else {
                    r = walker_follow_path_by_index(moby, pvars->i[0x384/4]);
                }
                if (soldier_bot_is_flying(moby->b) != 0) {
                    u8 *pf = pvars->b + 0x70;
                    if (pvars->i[0x3E4/4] != 0) {
                        walker_turn_towards_point(moby, pvars->b + 0x220);
                    } else if (dist2_xy(moby->b + 0x10, &map_path_table[pvars->i[0x384/4]]->pt[*(s16 *)(pf + 0xC8)]) < 25.0f) {
                        if (*(s16 *)(pf + 0xC8) > *(s16 *)(pf + 0xCA)) {
                            vec_sub_ab(&sp10, &map_path_table[pvars->i[0x384/4]]->pt[*(s16 *)(pf + 0xC8) - 1], &map_path_table[pvars->i[0x384/4]]->pt[*(s16 *)(pf + 0xC8)]);
                        } else if (*(s16 *)(pf + 0xCA) > *(s16 *)(pf + 0xC8)) {
                            vec_sub_ab(&sp10, &map_path_table[pvars->i[0x384/4]]->pt[*(s16 *)(pf + 0xC8) + 1], &map_path_table[pvars->i[0x384/4]]->pt[*(s16 *)(pf + 0xC8)]);
                        } else {
                            vec_sub_ab(&sp10, pvars->b + 0x220, &map_path_table[pvars->i[0x384/4]]->pt[*(s16 *)(pf + 0xC8)]);
                        }
                        walker_turn_towards_direction(moby, &sp10);
                    } else {
                        walker_turn_towards_point(moby, &map_path_table[pvars->i[0x384/4]]->pt[*(s16 *)(pf + 0xC8)]);
                    }
                }
                if (r != 0) {
                    pvars->h[0x3F6/2] = 1;
                    pvars->i[0x384/4] = -1;
                    if (pvars->h[0x40C/2] != 0) {
                        pvars->h[0x3F4/2] = 0;
                    }
                    soldier_bot_pick_move_mode(moby);
                    moby_set_state(moby, 0xA, 2);
                    if ((pvars->i[0x3F8/4] != 0) && (pvars->i[0x3FC/4] == 0)) {
                        moby_set_state(moby, 0x12, -1);
                    }
                }
            }
            break;
        case 5:
            if (moby_state_entered(moby) != 0) {
                pvars->mp[0x3EC/4]->b[0x20] = 4;
                soldier_bot_start_move_anim((O_35EE8 *)moby);
                if (pvars->i[0x38C/4] != -1) {
                    if ((((Zones_60C8 *)areas)->a[pvars->i[0x38C/4]].n != 0) && (pvars->h[0x3F6/2] != 0)) {
                        s32 k;
                        pvars->h[0x3F6/2] = 0;
                        *(u128_t *)(pvars->b + 0x350) = *(u128_t *)((u8 *)cuboids + (**(s32 **)(areas + pvars->i[0x38C/4] * 0x30 + 0x40) << 7) + 0x30);
                        for (k = 0; k < ((Zones_60C8 *)areas)->a[pvars->i[0x38C/4]].n; k++) {
                            MapCuboid *s = &cuboids[(*(s32 **)(areas + pvars->i[0x38C/4] * 0x30 + 0x40))[k]];
                            f32 d;
                            u8 c;
                            sp10.q = s->pos;
                            sp20.q = pvars->q[0x220/16];
                            d = soldier_bot_point_distance(moby, &sp10, &sp20);
                            sp30.q = pvars->q[0x350/16];
                            sp40.q = *(u128_t *)(pvars->b + 0x220);
                            {
                                s32 r = (soldier_bot_point_distance(moby, &sp30, &sp40) < d)
                                    || (sp50.q = pvars->q[0x350/16], soldier_bot_distance_to_point(moby->b, &sp50) < 2.0f);
                                c = r;
                            }
                            if (c) {
                                sp60.q = s->pos;
                                if (soldier_bot_distance_to_point(moby->b, &sp60) > 2.0f) {
                                    pvars->q[0x350/16] = s->pos;
                                }
                            }
                        }
                    }
                }
            }
            if (soldier_bot_is_flying(moby->b) != 0) {
                if (vec_distance(moby->b + 0x10, pvars->b + 0x350) < 1.0f) {
                    pvars->i[0x3DC/4] = 0;
                    pvars->h[0x3F6/2] = 1;
                    if (soldier_bot_path_clear_high(moby) != 0) {
                        moby_set_state(moby, 0xB, -1);
                    } else {
                        moby_set_state(moby, 0xA, -1);
                    }
                } else {
                    walker_step_facing_point(moby, pvars->b + 0x350);
                    if (soldier_bot_is_flying(moby->b) != 0) {
                        if (pvars->i[0x3E4/4] != 0) {
                            walker_turn_towards_point(moby, pvars->b + 0x220);
                        } else if (dist2_xy(moby->b + 0x10, pvars->b + 0x350) < 25.0f) {
                            vec_sub_ab(&sp10, pvars->b + 0x220, pvars->b + 0x350);
                            walker_turn_towards_direction(moby, &sp10);
                        } else {
                            walker_turn_towards_point(moby, pvars->b + 0x350);
                        }
                    }
                }
            } else if (vec_distance_xy(moby->b + 0x10, pvars->b + 0x350) < 1.0f) {
                pvars->i[0x3DC/4] = 0;
                pvars->h[0x3F6/2] = 1;
                if (soldier_bot_path_clear_high(moby) != 0) {
                    if (soldier_bot_path_clear_low(moby) == 0) {
                        moby_set_state(moby, 0xD, -1);
                    } else {
                        moby_set_state(moby, 0xB, -1);
                    }
                } else {
                    moby_set_state(moby, 0xA, -1);
                }
            } else if (pvars->h[0x3DA/2] != 0) {
                walker_frame_move_to(moby, pvars->b + 0x350);
            } else {
                walker_step_facing_point(moby, pvars->b + 0x350);
            }
            break;
        }
        if (pvars->i[0x394/4] != 0) {
            if ((pvars->mp[0x3EC/4]->b[0x60] & 2) && (pvars->i[0x3E4/4] == 0) && (soldier_bot_target_ahead(moby) != 0)) {
                if ((soldier_bot_can_fire(moby->b) != 0) && (soldier_bot_path_clear_high(moby) != 0)) {
                    pvars->mp[0x3EC/4]->b[0x20] = 3;
                    soldier_bot_claim_fire_turn(moby->b);
                    moby_anim_blend(pvars->mp[0x3EC/4], 7, 0, 4);
                    pvars->mp[0x3EC/4]->f[0x48/4] = 2.0f;
                    pvars->i[0x3E4/4] = 1;
                    pvars->i[0x3DC/4] = 0;
                }
            } else if ((pvars->i[0x3E4/4] == 1) && (pvars->mp[0x3EC/4]->b[0x60] & 2)) {
                {
                    pvars->mp[0x3EC/4]->b[0x20] = 3;
                    moby_anim_blend(pvars->mp[0x3EC/4], 8, 0, 0);
                    pvars->mp[0x3EC/4]->f[0x48/4] = 2.0f;
                    pvars->i[0x3E4/4] = 2;
                    soldier_bot_fire(moby->b);
                }
            } else if ((pvars->i[0x3E4/4] == 2) && (pvars->mp[0x3EC/4]->b[0x60] & 2)) {
                {
                    pvars->mp[0x3EC/4]->b[0x20] = 3;
                    pvars->i[0x3DC/4]++;
                    if (pvars->i[0x3DC/4] >= 3) {
                        pvars->mp[0x3EC/4]->b[0x20] = 4;
                        pvars->i[0x3DC/4] = 0;
                        if (soldier_bot_is_flying(moby->b) != 0) {
                            moby_anim_blend(pvars->mp[0x3EC/4], 2, 0, 0xC);
                        } else if (pvars->h[0x3F4/2] != 0) {
                            moby_anim_blend(pvars->mp[0x3EC/4], 5, 0, 0xC);
                        } else {
                            moby_anim_blend(pvars->mp[0x3EC/4], 6, 0, 0xC);
                        }
                        pvars->mp[0x3EC/4]->f[0x48/4] = 1.0f;
                        pvars->i[0x3E4/4] = 3;
                    } else {
                        soldier_bot_fire(moby->b);
                    }
                }
            } else if ((pvars->i[0x3E4/4] == 3) && (pvars->mp[0x3EC/4]->b[0x60] & 2)) {
                {
                    pvars->i[0x3E4/4] = 0;
                    soldier_bot_release_fire_turn(moby->b);
                }
            }
        }
        if ((soldier_bot_is_flying(moby->b) == 0) && (soldier_bot_point_in_close_range(moby->b, (Vec4 *)(pvars->b + 0x220)) != 0)) {
            moby_set_state(moby, 0x10, -1);
        }
        break;
    case 11:
        if (moby_state_entered(moby) != 0) {
            if (soldier_bot_is_flying(moby->b) != 0) {
                moby_anim_blend(pvars->mp[0x3EC/4], 8, 0, 0x11);
            } else if ((pvars->mp[0x3EC/4]->b[0x42] != 8) && (pvars->mp[0x3EC/4]->b[0x42] != 0xC)
                       && (moby_is_point_in_front(moby, pvars->b + 0x220) == 0)) {
                if (func_L05_00355AE8(moby) != 0) {
                    soldier_bot_anim_blend(moby, 0xE, 0, 8);
                } else if (soldier_bot_path_clear_low(moby) != 0) {
                    soldier_bot_anim_blend(moby, 0xB, 0, 8);
                } else {
                    moby_set_state(moby, 0xD, -1);
                    break;
                }
            } else {
                if (((soldier_bot_distance_to_moby(moby, pvars->mp[0x230/4]) < 8.0f) || (rand_below(2) != 0)) && (soldier_bot_path_clear_low(moby) != 0)) {
                    if (func_L05_00355AE8(moby) == 0) {
                        soldier_bot_anim_blend(moby, 0xB, 0, 8);
                    } else {
                        if ((pvars->mp[0x3EC/4]->b[0x42] != 8) && (pvars->mp[0x3EC/4]->b[0x42] != 0xC)) {
                            moby_anim_blend(pvars->mp[0x3EC/4], 7, 0, 8);
                        } else {
                            moby_anim_blend(pvars->mp[0x3EC/4], 0xC, 0, 8);
                        }
                        moby_anim_blend(moby, 0xC, 0, 8);
                    }
                } else if (func_L05_00355AE8(moby) != 0) {
                    soldier_bot_anim_blend(moby, 0xE, 0, 8);
                } else {
                    u8 c = pvars->mp[0x3EC/4]->b[0x42];
                    if (c != 8) {
                        soldier_bot_anim_blend(moby, 7, 0, 8);
                    } else {
                        moby_anim_blend(pvars->mp[0x3EC/4], 8, 0, 8);
                        if (moby->b[0x42] != c) {
                            moby_anim_blend(moby, 7, 0, 8);
                        } else {
                            moby_anim_blend(moby, 8, 0, 8);
                        }
                    }
                }
            }
        }
        if (soldier_bot_is_flying(moby->b) != 0) {
            walker_turn_towards_point(moby, pvars->b + 0x220);
            pvars->mp[0x3EC/4]->b[0x20] = 2;
        }
        if (func_L05_00355B80(moby) != 0) {
            sp10.q = pvars->q[0x220/16];
            soldier_bot_face_point_003560C8(moby->b, (vu0_v4 *)&sp10);
            pvars->mp[0x3EC/4]->b[0x20] = 0;
        } else {
            camera_scripted_cond(moby);
            pvars->mp[0x3EC/4]->b[0x20] = 1;
        }
        if (soldier_bot_is_flying(moby->b) != 0) {
            anim_done = pvars->mp[0x3EC/4]->b[0x60] & 2;
        } else {
            anim_done = moby->b[0x60] & 2;
        }
        if (anim_done != 0) {
            if (func_L05_00355AE8(moby) != 0) {
                soldier_bot_anim_blend(moby, 0xC, 0, 0);
            } else {
                moby_anim_blend(pvars->mp[0x3EC/4], 8, 0, 0);
                if (soldier_bot_is_flying(moby->b) == 0) {
                    moby_anim_blend(moby, 8, 0, 0);
                }
            }
            moby_set_state(moby, 0xC, -1);
        }
        break;
    case 12:
        {
            pvars->mp[0x3EC/4]->b[0x20] = 3;
            pvars->i[0x3DC/4] = 0;
            if (soldier_bot_is_flying(moby->b) != 0) {
                walker_turn_towards_point(moby, pvars->b + 0x220);
            }
            if (moby_is_point_in_front(moby, pvars->b + 0x220) == 0) {
                sp10.q = pvars->q[0x220/16];
                soldier_bot_face_point_003560C8(moby->b, (vu0_v4 *)&sp10);
            } else {
                camera_scripted_cond(moby);
            }
            if ((soldier_bot_is_flying(moby->b) == 0) && (soldier_bot_point_in_close_range(moby->b, (Vec4 *)(pvars->b + 0x220)) != 0)) {
                moby_set_state(moby, 0x10, -1);
                break;
            }
            if ((moby->uh[0x96/2] >= 0x3F) && (soldier_bot_can_fire(moby->b) != 0)) {
                moby_set_state(moby, 0xE, -1);
                soldier_bot_claim_fire_turn(moby->b);
                break;
            }
            if ((moby->uh[0x96/2] < 0xFB) && (soldier_bot_target_ahead(moby) != 0)) {
                break;
            }
            if (pvars->i[0x3E0/4] == 4) {
                sp10.q = pvars->q[0x350/16];
                if (0.75f < soldier_bot_distance_to_point(moby->b, &sp10)) {
                    moby_set_state(moby, 0xA, -1);
                } else {
                    moby_set_state(moby, 0xB, -1);
                }
            } else {
                moby_set_state(moby, 0xA, -1);
            }
            pvars->h[0x3D8/2] = 0;
            soldier_bot_release_fire_turn(moby->b);
        }
        break;
    case 13:
        if (moby_state_entered(moby) != 0) {
            pvars->mp[0x3EC/4]->b[0x20] = 4;
            if (func_L05_00355AE8(moby) == 0) {
                pvars->i[0x3E4/4] = 0;
                moby_anim_blend(moby, 0xB, 0, 8);
                moby_anim_blend(pvars->mp[0x3EC/4], 2, 0, 8);
            } else {
                pvars->i[0x3E4/4] = 1;
                moby_anim_blend(moby, 0xC, 0, 8);
                moby_anim_blend(pvars->mp[0x3EC/4], 2, 0, 8);
            }
        }
        if ((func_L05_00355B80(moby) != 0) || (moby_is_point_in_front(moby, pvars->b + 0x220) == 0)) {
            sp10.q = pvars->q[0x220/16];
            soldier_bot_face_point_003560C8(moby->b, (vu0_v4 *)&sp10);
        } else {
            camera_scripted_cond(moby);
        }
        if ((pvars->i[0x3E4/4] == 0) && (moby->b[0x60] & 2)) {
            pvars->i[0x3E4/4] = 1;
            moby_anim_blend(moby, 0xC, 0, 8);
            moby_anim_blend(pvars->mp[0x3EC/4], 2, 0, 8);
        } else if ((pvars->i[0x3E4/4] == 1) && (moby->uh[0x96/2] >= 0x65)) {
            if ((pvars->b[0x5F] != 0) || ((moby->b[0xBC] == 0) && (soldier_bot_no_ally_in_line_of_fire(moby->b) != 0))) {
                soldier_bot_claim_fire_turn(moby->b);
                if ((soldier_bot_path_clear_low(moby) != 0)
                    && ((vec_distance_xy(moby->b + 0x10, pvars->mp[0x230/4]->b + 0x10) < 8.0f) || (rand_below(3) == 0))) {
                    moby_anim_blend(moby, 0xC, 0, 8);
                    moby_anim_blend(pvars->mp[0x3EC/4], 7, 0, 8);
                    pvars->i[0x3E4/4] = 3;
                } else {
                    moby_anim_blend(moby, 0xE, 0, 8);
                    moby_anim_blend(pvars->mp[0x3EC/4], 7, 0, 8);
                    pvars->i[0x3E4/4] = 3;
                }
            }
        } else if ((pvars->i[0x3E4/4] == 2) && (moby->b[0x60] & 2)) {
            {
                soldier_bot_anim_blend(moby, 8, 0, 8);
                pvars->i[0x3E4/4] = 3;
                moby->f[0x48/4] = 1.0f;
                pvars->mp[0x3EC/4]->f[0x48/4] = 1.0f;
            }
        } else if (pvars->i[0x3E4/4] == 3) {
            if ((moby->b[0x60] & 2) || (pvars->mp[0x3EC/4]->b[0x60] & 2)) {
                if (func_L05_00355AE8(moby) != 0) {
                    soldier_bot_anim_blend(moby, 0xC, 0, 0);
                } else {
                    soldier_bot_anim_blend(moby, 8, 0, 8);
                }
                moby_set_state(moby, 0xC, -1);
            }
        }
        break;
    case 14:
        if (moby_state_entered(moby) != 0) {
            pvars->i[0x3DC/4]++;
            soldier_bot_fire(moby->b);
            if (soldier_bot_is_flying(moby->b) == 0) {
                if (func_L05_00355AE8(moby) != 0) {
                    if (moby->b[0x43] != 0xD) {
                        moby_anim_blend(moby, 0xD, 0, 0);
                    }
                } else if (moby->b[0x43] != 9) {
                    moby_anim_blend(moby, 9, 0, 0);
                }
            }
            pvars->mp[0x3EC/4]->f[0x48/4] = 12.0f;
            moby->f[0x48/4] = 12.0f;
            if (pvars->i[0x3DC/4] == 5) {
                moby_anim_blend(pvars->mp[0x3EC/4], 9, 0, 0);
                pvars->mp[0x3EC/4]->f[0x48/4] = moby->f[0x48/4] = 1.0f;
            }
        }
        if (soldier_bot_is_flying(moby->b) != 0) {
            walker_turn_towards_point(moby, pvars->b + 0x220);
            pvars->mp[0x3EC/4]->b[0x20] = 0;
        } else {
            camera_scripted_cond(moby);
        }
        if (soldier_bot_is_flying(moby->b) != 0) {
            anim_done = pvars->mp[0x3EC/4]->b[0x60] & 2;
        } else {
            anim_done = moby->b[0x60] & 2;
        }
        if (anim_done != 0) {
            if (pvars->i[0x3DC/4] < 5) {
                moby_set_state(moby, 0xE, -1);
                break;
            }
            soldier_bot_release_fire_turn(moby->b);
            pvars->i[0x3DC/4] = 0;
            pvars->h[0x3D8/2] = 0;
            if (pvars->i[0x3E0/4] == 4) {
                if (soldier_bot_is_flying(moby->b) != 0) {
                    moby_set_state(moby, 0xC, -1);
                    moby_anim_blend(pvars->mp[0x3EC/4], 8, 0, 2);
                } else if (func_L05_00355AE8(moby) != 0) {
                    moby_set_state(moby, 0xC, -1);
                    soldier_bot_anim_blend(moby, 0xC, 0, 2);
                    break;
                } else {
                    soldier_bot_anim_blend(moby, 8, 0, 2);
                    if (soldier_bot_path_clear_low(moby) == 0) {
                        moby_set_state(moby, 0xD, -1);
                    } else {
                        moby_set_state(moby, 0xC, -1);
                    }
                    break;
                }
            } else if (soldier_bot_is_flying(moby->b) != 0) {
                moby_anim_blend(pvars->mp[0x3EC/4], 2, 0, 0x11);
            } else if (func_L05_00355AE8(moby) != 0) {
                soldier_bot_anim_blend(moby, 0xE, 0, 0);
            } else {
                soldier_bot_anim_blend(moby, 0xA, 0, 0);
            }
            moby_set_state(moby, 0xF, -1);
        }
        break;
    case 15:
        if (soldier_bot_is_flying(moby->b) != 0) {
            walker_turn_towards_point(moby, pvars->b + 0x220);
            pvars->mp[0x3EC/4]->b[0x20] = 0;
        } else if (func_L05_00355B80(moby) != 0) {
            sp10.q = pvars->q[0x220/16];
            soldier_bot_face_point_003560C8(moby->b, (vu0_v4 *)&sp10);
        } else {
            camera_scripted_cond(moby);
        }
        if (pvars->mp[0x3EC/4]->b[0x60] & 2) {
            moby_set_state(moby, 0xA, 2);
            if (soldier_bot_is_flying(moby->b) == 0) {
                moby->i[0x48/4] = 0;
            }
            pvars->mp[0x3EC/4]->i[0x48/4] = 0;
        }
        break;
    case 16:
        if (moby_state_entered(moby) != 0) {
            pvars->mp[0x3EC/4]->b[0x20] = 0;
            walker_set_params(moby, 0.012f, 0.15f, 0.020943953f, 0.17453294f);
            nav_goal_set_moby(moby, pvars->mp[0x230/4], pvars->b + 0x250);
            pvars->i[0x3E4/4] = 2;
            if ((moby->b[0x42] != 0xF) && (moby->b[0x43] != 0xF)) {
                soldier_bot_anim_blend(moby, 0xF, 0, 2);
            }
            moby->f[0x48/4] = 2.0f;
            pvars->mp[0x3EC/4]->f[0x48/4] = 2.0f;
        }
        if (pvars->i[0x3E4/4] == 0) {
            sp10.q = pvars->q[0x220/16];
            soldier_bot_face_point_003560C8(moby->b, (vu0_v4 *)&sp10);
            if (moby->b[0x60] & 2) {
                sp10.q = pvars->q[0x220/16];
                if (soldier_bot_distance_to_point(moby->b, &sp10) <= 2.5f) {
                    pvars->i[0x3E4/4] = 2;
                    soldier_bot_anim_blend(moby, 0xF, 0, 0);
                    moby->f[0x48/4] = 2.0f;
                    pvars->mp[0x3EC/4]->f[0x48/4] = 2.0f;
                } else {
                    pvars->i[0x3E4/4] = 1;
                    soldier_bot_anim_blend(moby, 6, 0, 0);
                }
            }
        } else if (pvars->i[0x3E4/4] == 1) {
            if (pvars->h[0x3DA/2] != 0) {
                walker_frame_move_to(moby, pvars->mp[0x230/4]->b + 0x10);
            } else {
                u8 *r = pvars->b + 0x250;
                if (pvars->mp[0x230/4] != pvars->mp[0x2A0/4]) {
                    nav_goal_set_moby(moby, pvars->mp[0x230/4], r);
                }
                nav_goal_update(moby, r, 0, 0);
                walker_step_facing_point(moby, r);
            }
            sp10.q = pvars->q[0x220/16];
            if (soldier_bot_distance_to_point(moby->b, &sp10) <= 2.5f) {
                pvars->i[0x3E4/4] = 2;
                soldier_bot_anim_blend(moby, 0xF, 0, 0);
                moby->f[0x48/4] = 2.0f;
                pvars->mp[0x3EC/4]->f[0x48/4] = 2.0f;
            }
        } else if (pvars->i[0x3E4/4] == 2) {
            f32 a = moby_anim_frame_number(moby);
            sp10.q = pvars->q[0x220/16];
            soldier_bot_face_point_003560C8(moby->b, (vu0_v4 *)&sp10);
            if ((a > 15.0f) && (a < 20.0f)) {
                moby_point_position((s32)pvars->mp[0x3EC/4], 0, &sp20);
                moby_point_position((s32)pvars->mp[0x3EC/4], 1, &sp10);
                vec_add_ab(&sp30, &sp10, &sp20);
                vec_scale(&sp30, &sp30, 0.5f);
                ball_damage_pushed(moby, 1.3f, &sp30, (pvars->b[0x5F] != 0) ? 0x10001 : 1, (f32)pvars->b[0x45], 1.5f, 0, 1, 0);
            }
            if (pvars->mp[0x3EC/4]->b[0x60] & 2) {
                if (moby->b[0x94] == 0xE) {
                    moby->b[0x94] = 0xF;
                } else if (moby->b[0x94] == 0xC) {
                    moby->b[0x94] = 0xB;
                }
                moby_set_state(moby, moby->b[0x94], -1);
            }
        }
        break;
    case 17:
        if (moby_state_entered(moby) != 0) {
            pvars->mp[0x3EC/4]->b[0x20] = 4;
            moby_anim_blend(moby, 0x12, 0, 8);
            moby_anim_blend(pvars->mp[0x3EC/4], 2, 0, 8);
            pvars->i[0xA8/4] |= 0x414;
        }
        camera_scripted_cond(moby);
        if (moby->b[0x60] & 2) {
            moby_anim_blend(moby, 0x13, 0, 8);
            moby_set_state(moby, moby->b[0x94], -1);
        }
        break;
    case 18:
        if (moby_state_entered(moby) != 0) {
            pvars->mp[0x3EC/4]->b[0x20] = 4;
            moby_anim_blend(pvars->mp[0x3EC/4], 2, 0, 8);
            pvars->i[0xA8/4] &= ~0x414;
        }
        walker_step_in_place(moby);
        if ((moby->b[0x42] != 0x14) && (moby->b[0x43] != 0x14)) {
            if ((moby->f[0x18/4] - pvars->f[0x100/4]) < 0.05f) {
                moby_anim_blend(moby, 0x14, 0, 8);
            }
        } else if (moby->b[0x60] & 2) {
            moby_set_state(moby, moby->b[0x94], -1);
            moby->i[0x48/4] = 0;
            pvars->mp[0x3EC/4]->i[0x48/4] = 0;
        }
        break;
    }
    if ((soldier_bot_is_flying(moby->b) != 0) && (pvars != 0) && (pvars->mp[0x3EC/4] != 0)) {
        pvars->mp[0x3EC/4]->b[0x20] &= 0xFE;
    }
    soldier_bot_torso_place(moby);
    soldier_bot_frame_end(moby->b);
}
/* localdecomp:end func_L05_003560C8 */

/* localdecomp:start func_L05_00358FF8 */
typedef struct {
    vu0_v4 v00, v10, v20, v30, v40, v50, v60, v70;
} SoldierBotJointMatrices;

typedef struct {
    u8 p0[0x10];
    vu0_v4 pos;
    u8 flags;
    u8 p21[0x9F];
    vu0_v4 vC0;
    vu0_v4 vD0;
    vu0_v4 vE0;
    vu0_v4 vF0;
} SoldierBotTorso;

typedef struct {
    u8 p0;
    u8 b1;
    u8 p2[0xE];
    vu0_v4 v10;
    u8 p20[0xC];
    f32 f2C;
    u8 p30[0xC];
    f32 f3C;
} SoldierBotJointLayer;

typedef struct {
    u8 p0[0x220];
    vu0_v4 v220;
    u8 p230[0x1BC];
    SoldierBotTorso *q;
    u8 p3F0[0x18];
    s16 h408;
    s16 h40A;
    u8 p40C[4];
    SoldierBotJointLayer r;
} P_00358FF8;

typedef struct {
    u8 p0[0x10];
    vu0_v4 pos;
    u8 p20[0xC];
    f32 f2C;
    u8 p30[4];
    u16 h34;
    u8 p36[0x32];
    P_00358FF8 *p;
    u8 p6C[0x54];
    vu0_v4 vC0;
    vu0_v4 vD0;
    vu0_v4 vE0;
    vu0_v4 vF0;
} M_00358FF8;

extern f32 soldier_bot_aim_pivot_height;
extern f32 soldier_bot_aim_pivot_height_anims_11_13;
extern f32 soldier_bot_aim_pitch_limit;
extern f32 soldier_bot_aim_min_forward;
extern f32 soldier_bot_torso_aim_turn_step;
extern f32 soldier_bot_torso_rest_turn_step;
extern f32 soldier_bot_torso_up_follow_step;
__asm__(".extern D_L05_001DD60C, 4");
__asm__(".extern D_L05_001DD610, 4");
__asm__(".extern D_L05_001DD614, 4");
__asm__(".extern D_L05_001DD618, 4");
__asm__(".extern D_L05_001DD61C, 4");
__asm__(".extern D_L05_001DD620, 4");
__asm__(".extern D_L05_001DD624, 4");

extern void mat3_from_euler_vu0(void *, void *);
extern void moby_pose_chain(void *, s32, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void mat4_from_mat3(void *, void *);
extern void mat4_multiply(void *, void *, void *);
extern f32 lensq_cc2e8(void *);
extern s32 float_within(f32, f32, f32);
extern f32 vec3_dot(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern s32 func_L05_00355B80(void *);
extern s32 func_L05_00355AE8(void *);
extern void matrix_invert_rotation(void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 fast_atan2(f32, f32);
extern void joint_layer_hook(void *, s32, void *);
extern f32 angle_spring(f32 *, f32, f32 *, f32, f32, f32, s32);
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);

/* Puts the Soldier Bot's torso on a joint of its legs with damped following, turns it towards
   the target or straight ahead within limits, and pitches the aiming joint layer. */
void soldier_bot_torso_place(M_00358FF8 *moby) {
    P_00358FF8 *pvars;
    SoldierBotTorso *torso;
    SoldierBotJointLayer *aim_layer;
    s16 *yaw_state;
    SoldierBotJointMatrices joint_matrix;
    vu0_v4 up, forward, vA0, vB0, vC0, vD0, vE0;
    s32 loc;
    f32 fa, fb;
    f32 f20, f21, f22, f23, len, dot, lenA, lenB;
    vu0_v4 *pc;

    pvars = moby->p;
    torso = pvars->q;
    yaw_state = &pvars->h40A;
    if (!(moby->h34 & 0x100)) {
        mat3_from_euler_vu0(&moby->vC0, &moby->vF0);
    }
    if (torso->flags & 8) {
        qzero(&torso->vF0);
        torso->flags &= 0xFC;
        pvars->h40A = 0;
        pvars->h408 = 0;
    }
    loc = 0;
    moby_pose_chain(moby, 1, &loc, &joint_matrix);
    vec_scale(&joint_matrix.v30, &joint_matrix.v30, moby->f2C * 0.0009765625f);
    mat4_from_mat3(&joint_matrix.v40, &moby->vC0);
    joint_matrix.v70 = moby->pos;
    mat4_multiply(&joint_matrix, &joint_matrix.v40, &joint_matrix);
    torso->pos = joint_matrix.v30;
    if (torso->flags & 0x10) {
        return;
    }
    if (torso->flags & 4) {
        up = joint_matrix.v20;
        if (pvars->h408 != 1) {
            vA0 = torso->vE0;
            vec_sub_ab(&vB0, &up, &vA0);
            lenA = lensq_cc2e8(&vB0);
            f20 = (((soldier_bot_torso_up_follow_step * 5.0f + 2.0f) / 6.0f) * ((soldier_bot_torso_up_follow_step * 5.0f + 2.0f) / 6.0f));
            if (float_within(0.0f, lenA, f20)) {
                pvars->h408 = 1;
            } else {
                pvars->h408 = 0;
                vec_scale(&vB0, &vB0, sqrt_asm(f20 / lenA));
                vec_add_ab(&up, &vB0, &vA0);
                vec_set_length(&up, &up, 1.0f);
            }
        }
    } else {
        up = joint_matrix.v60;
        if (pvars->h408 != 2) {
            vA0 = torso->vE0;
            vec_sub_ab(&vB0, &up, &vA0);
            lenB = lensq_cc2e8(&vB0);
            f20 = (((soldier_bot_torso_up_follow_step * 5.0f + 2.0f) / 6.0f) * ((soldier_bot_torso_up_follow_step * 5.0f + 2.0f) / 6.0f));
            if (float_within(0.0f, lenB, f20)) {
                pvars->h408 = 2;
            } else {
                pvars->h408 = 0;
                vec_scale(&vB0, &vB0, sqrt_asm(f20 / lenB));
                vec_add_ab(&up, &vB0, &vA0);
                vec_set_length(&up, &up, 1.0f);
            }
        }
    }
    *(vu0_q *)&torso->vE0 = *(vu0_q *)&up;
    f21 = (((soldier_bot_torso_aim_turn_step * 5.0f + 2.0f) / 6.0f) * ((soldier_bot_torso_aim_turn_step * 5.0f + 2.0f) / 6.0f));
    if (func_L05_00355B80(torso)) {
        f21 = f21 * 4.0f;
    }
    if (torso->flags & 1) {
        vec_sub_ba(&forward, &pvars->v220, &torso->pos);
        f23 = 0.0f;
        dot = vec3_dot(&up, &forward);
        vec_scale(&vA0, &up, dot);
        vec_sub_ba(&forward, &forward, &vA0);
        vB0 = joint_matrix.v40;
        dot = vec3_dot(&up, &vB0);
        vec_scale(&vA0, &up, dot);
        vec_sub_ab(&vB0, &vB0, &vA0);
        f20 = vec3_dot(&vB0, &forward);
        if (f20 < f23) {
            dot = lensq_cc2e8(&vB0);
            vec_scale(&vA0, &vB0, f20 / dot);
            vec_sub_ab(&forward, &forward, &vA0);
        }
        f22 = 1.0f;
        vec_set_length(&forward, &forward, f22);
        vC0 = torso->vC0;
        dot = vec3_dot(&forward, &vC0);
        if (dot < 0.96f) {
            *yaw_state = 0;
        }
        if (*yaw_state != 2) {
            dot = vec3_dot(&up, &vC0);
            vec_scale(&vA0, &up, dot);
            vec_sub_ba(&vC0, &vC0, &vA0);
            vec_set_length(&vC0, &vC0, f22);
            vec_sub_ab(&vD0, &forward, &vC0);
            f20 = lensq_cc2e8(&vD0);
            if (float_within(f23, f20, f21)) {
                *yaw_state = 2;
            } else {
                *yaw_state = 0;
                vec_scale(&vD0, &vD0, sqrt_asm(f21 / f20));
                vec_add_ab(&forward, &vD0, &vC0);
                vec_set_length(&forward, &forward, f22);
            }
        }
    } else {
        if (torso->flags & 4) {
            forward = joint_matrix.v00;
        } else {
            forward = joint_matrix.v40;
        }
        f22 = 1.0f;
        dot = vec3_dot(&up, &forward);
        vec_scale(&vA0, &up, dot);
        vec_sub_ab(&forward, &forward, &vA0);
        vec_set_length(&forward, &forward, f22);
        if (*yaw_state != 1) {
            vB0 = torso->vC0;
            dot = vec3_dot(&up, &vB0);
            vec_scale(&vA0, &up, dot);
            vec_sub_ba(&vB0, &vB0, &vA0);
            vec_set_length(&vB0, &vB0, f22);
            vec_sub_ab(&vC0, &forward, &vB0);
            len = lensq_cc2e8(&vC0);
            f20 = (((soldier_bot_torso_rest_turn_step * 5.0f + 2.0f) / 6.0f) * ((soldier_bot_torso_rest_turn_step * 5.0f + 2.0f) / 6.0f));
            if (float_within(0.0f, len, f20)) {
                *yaw_state = 1;
            } else {
                *yaw_state = 0;
                vec_scale(&vC0, &vC0, sqrt_asm(f20 / len));
                vec_add_ab(&forward, &vC0, &vB0);
                vec_set_length(&forward, &forward, f22);
            }
        }
    }
    torso->vC0 = forward;
    pc = &torso->vC0;
    vec3_cross(&torso->vD0, &forward, &up);
    aim_layer = &pvars->r;
    f21 = 0.0f;
    if (torso->flags & 2) {
        matrix_invert_rotation(&vA0, pc);
        f20 = soldier_bot_aim_pivot_height;
        if (func_L05_00355AE8(moby)) {
            f20 = soldier_bot_aim_pivot_height_anims_11_13;
        }
        vec_scale(&vD0, &moby->vE0, f20);
        vec_add_ba(&vE0, &vD0, &moby->pos);
        vec_sub_ba(&vD0, &pvars->v220, &vE0);
        vec_set_length(&vD0, &vD0, 1.0f);
        vec_rotate_by_matrix(&vD0, &vD0, &vA0);
        if (vD0.x < soldier_bot_aim_min_forward) {
            if (vD0.z < 0.0f) {
                f21 = -soldier_bot_aim_pitch_limit;
            } else {
                f21 = soldier_bot_aim_pitch_limit;
            }
        } else {
            f21 = fast_atan2(vD0.x, vD0.z);
        }
        f21 = f21 * 0.5f;
    }
    if (aim_layer->b1 == 0) {
        joint_layer_hook(torso, 5, aim_layer);
    }
    fa = aim_layer->f2C;
    fb = aim_layer->f3C;
    angle_spring(&fa, f21, &fb, 0.369333357f, 0.693333387f, 0.0f, 0);
    aim_layer->f2C = fa;
    aim_layer->f3C = fb;
    loc = 5;
    moby_pose_chain(torso, 1, &loc, &joint_matrix);
    matrix_invert_rotation(&vA0, &joint_matrix);
    aim_layer->v10 = vB0;
    vec_scale(&aim_layer->v10, &aim_layer->v10, fast_sin(fa));
    aim_layer->v10.w = fast_cos(fa);
}
/* localdecomp:end func_L05_00358FF8 */

/* localdecomp:start func_L05_00359878 */
typedef struct {
    u8 p0[0x20];
    u8 b20;
    u8 p21[0x30 - 0x21];
    unsigned long q30;
    u8 p38[0x43 - 0x38];
    u8 b43;
    u8 p44[0x62 - 0x44];
    u8 b62;
    u8 p63[0x68 - 0x63];
    void *p68;
    u8 p6C[0x94 - 0x6C];
    u8 b94;
    u8 b95;
    u8 p96[2];
    s32 w98;
    u8 p9C[0xA8 - 0x9C];
    u8 bA8;
} M_359878;

typedef struct {
    u8 p0[0x30];
    f32 f30;
    u8 p34[0x3E - 0x34];
    u8 b3E;
    u8 p3F[0x5E - 0x3F];
    u8 b5E;
    u8 b5F;
    u8 b60;
    u8 p61[0x160 - 0x61];
    u8 x160[0x370 - 0x160];
    s32 w370;
    f32 f374;
    s32 w378;
    f32 f37C;
    u8 p380[0x3D8 - 0x380];
    s16 h3D8;
    s16 h3DA;
    u8 p3DC[0x3EC - 0x3DC];
    M_359878 *x3EC;
    u8 p3F0[0x3FC - 0x3F0];
    s32 w3FC;
} C_359878;

extern s32 level_current;
extern s32 soldier_bot_init(u8 *);
extern void soldier_bot_destroy(u8 *, s32);
extern void soldier_bot_alert_group(u8 *);
extern void soldier_bot_release_fire_turn(u8 *);
extern void moby_remove(u8 *);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern s32 enemy_infection_update(void *, void *, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void get_moby_color(void *, s32 *, s32 *, s32 *);
extern void moby_set_colour(void *, s32, s32, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, f32, void *, s32, s32, s32, s32, s32, f32, f32, s32, s32);

/* Common part of the Soldier Bot update: first-frame setup, death, hit reactions, group
   alerting, infection, team listing and target search. Returns 1 when the caller should do
   nothing more this frame. */
s32 soldier_bot_update_common(u8 *moby_bytes) {
    M_359878 *moby = (M_359878 *)moby_bytes;
    C_359878 *pvars = (C_359878 *)moby->p68;
    s32 color[3];
    s32 reaction;
    s32 flying;
    u8 previous_state;
    f32 old_health;

    if (moby->b20 == 0 && soldier_bot_init(moby_bytes) != 0) {
        return 1;
    }
    if (level_current == 0xE) {
        moby->b62 = 0;
        if (pvars->x3EC != 0) {
            pvars->x3EC->b62 = 0;
        }
    }
    if (pvars->b60 != 0 || pvars->b5E != 0 || pvars->b3E == 2) {
        soldier_bot_destroy(moby_bytes, 0);
        moby_remove(moby_bytes);
        return 1;
    }
    flying = soldier_bot_is_flying(moby_bytes);
    old_health = pvars->f30;
    previous_state = moby->b94;
    reaction = func_L01_00452FB0(moby, pvars->x160, 0, 0, pvars->h3DA);
    if (old_health != pvars->f30) {
        soldier_bot_alert_group(moby_bytes);
    }
    if (reaction != 0) {
        if (reaction != 1) {
            if (moby->b94 == 2 || moby->b94 == 0x10 || moby->b94 == 0x11 || moby->b94 == 0x12) {
                moby->b94 = previous_state;
            }
            if (moby->b94 == 0xE) {
                moby->b94 = 0xF;
            } else if (moby->b94 == 0xC) {
                moby->b94 = 0xB;
            }
            if (moby->b43 < 0x12) {
                moby_anim_blend(pvars->x3EC, moby->b43, 0, 2);
            }
            if (flying != 0 || pvars->w3FC != 0) {
                moby_anim_blend(moby, 0x13, 0, 0);
            }
        }
    }
    moby->bA8 = 0xFF;
    if (pvars->x3EC != 0) {
        get_moby_color(moby, &color[0], &color[1], &color[2]);
        moby_set_colour(pvars->x3EC, color[0], color[1], color[2]);
    }
    enemy_infection_update(moby, &pvars->f30, 0);
    if (pvars->b5F != 0) {
        soldier_bot_release_fire_turn(moby_bytes);
        if ((moby->q30 & 0x104100000000UL) != 0x4100000000UL || moby->w98 != 0) {
            if (pvars->f30 > 0.0f) {
                enemy_roster_add(moby, 5);
            }
        }
        if (moby->b95 == 0) {
            enemy_find_target(moby, pvars->w370, pvars->f374, 0, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
            return 0;
        } else {
            enemy_find_target(moby, pvars->w378, pvars->f37C, 0, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
        }
        return 0;
    }
    if ((moby->q30 & 0x104100000000UL) != 0x4100000000UL || moby->w98 != 0) {
        if (pvars->f30 > 0.0f) {
            enemy_roster_add(moby, 3);
        }
    }
    if (pvars->h3D8 != 0) {
        enemy_find_target(moby, -1, 255.0f, 0, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 0);
    } else if (moby->b95 == 0) {
        enemy_find_target(moby, pvars->w370, pvars->f374, 0, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 0);
    } else {
        enemy_find_target(moby, pvars->w378, pvars->f37C, 0, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 0);
    }
    return 0;
}
/* localdecomp:end func_L05_00359878 */

/* localdecomp:start func_L05_00359C78 */
typedef struct { float x,y,z,w; } __attribute__((aligned(16))) V4_359C78;
typedef int Pair_359C78 __attribute__((mode(DI)));
typedef struct SoldierBotMoby SoldierBotMoby;
typedef struct SoldierBotPvars SoldierBotPvars;
typedef struct { char pad[0x24]; float scale; } SoldierBotMobyClass;
struct SoldierBotPvars {
 char pad0[48];
 float f30;
 short f34;
 char pad36[3];
 unsigned char f39;
 char pad3A[4];
 unsigned char f3E;
 unsigned char f3F;
 float f40;
 char pad44[20];
 unsigned char f58;
 char pad59[1];
 unsigned char f5A;
 char pad5B[21];
 float f70;
 float f74;
 float f78;
 float f7C;
 float f80;
 char pad84[24];
 float f9C;
 float fA0;
 char padA4[4];
 int fA8;
 int fAC;
 char padB0[192];
 unsigned char f170;
 unsigned char f171;
 unsigned char f172;
 char pad173[9];
 float f17C;
 float f180;
 float f184;
 float f188;
 float f18C;
 float f190;
 float f194;
 short f198;
 char pad19A[2];
 float f19C;
 char pad1A0[8];
 unsigned char f1A8;
 unsigned char f1A9;
 char pad1AA[14];
 float f1B8;
 float f1BC;
 char pad1C0[12];
 unsigned char f1CC;
 unsigned char f1CD;
 unsigned char f1CE;
 unsigned char f1CF;
 char pad1D0[7];
 unsigned char f1D7;
 unsigned char f1D8;
 unsigned char f1D9;
 char pad1DA[1];
 unsigned char f1DB;
 int f1DC;
 char pad1E0[96];
 SoldierBotMoby * f240;
 char pad244[284];
 V4_359C78 f360;
 char pad370[24];
 int f388;
 int f38C;
 char pad390[4];
 int f394;
 char pad398[4];
 int f39C;
 int f3A0;
 int f3A4;
 int f3A8;
 int f3AC;
 char pad3B0[4];
 float f3B4;
 short f3B8;
 char pad3BA[6];
 int f3C0;
 char pad3C4[4];
 int f3C8;
 char pad3CC[14];
 short f3DA;
 char pad3DC[16];
 SoldierBotMoby * f3EC;
 char pad3F0[6];
 short f3F6;
 char pad3F8[4];
 int f3FC;
 char pad400[4];
 int f404;
 char pad408[6];
 short f40E;
};
struct SoldierBotMoby {
 char pad0[0x10]; V4_359C78 position;
 char pad20[4]; SoldierBotMobyClass *model;
 char pad28[4]; float scale;
 unsigned char type,active; unsigned short classid,flags;
 char pad36[2]; Pair_359C78 packed;
 char pad40[0x28]; SoldierBotPvars *state;
 char pad6c[0x10]; short anim;
 char pad7e[0x1a]; int update;
 char pad9c[0x1c]; SoldierBotMoby *parent;
 char padbc[0x34]; V4_359C78 rotation;
};
extern SoldierBotMoby *moby_spawn(int,int);
extern void moby_update_bounds(void*);
extern void mat3_from_euler_vu0(void*,void*);
/* Hides the Soldier Bot and its torso: no collision, not drawn, sounds stopped, and two more
   flags set on the torso. */
static inline void show_359C78(SoldierBotMoby *moby, SoldierBotPvars *pvars) {
 moby->update=0;
 moby->flags=(moby->flags|0x41)&0xefff;
 moby_sounds_stop((Mo_60C8 *)moby,1);
 pvars->f3EC->flags|=0x41;
 pvars->f3EC->flags&=0xefff;
 pvars->f3EC->update=0;
 moby_sounds_stop((Mo_60C8 *)pvars->f3EC,1);
 pvars->f3EC->flags|=2;
 pvars->f3EC->flags|=4;
}
/* First-frame setup of the Soldier Bot: fills its pvars, spawns and attaches the torso moby
   (class 0x1610) and picks the starting state from the pvars. Returns 1 if no torso could be
   spawned and the bot was removed. */
s32 soldier_bot_init(u8 *moby_bytes) {
 SoldierBotMoby *moby=(SoldierBotMoby *)moby_bytes;
 SoldierBotPvars *pvars=moby->state;
 SoldierBotMoby *torso;
 pvars->f1A8=3;
 pvars->f3C0=(pvars->f3C0*5+2)/6;
 pvars->f170=6;
 pvars->f171=16;
 pvars->f172=17;
 pvars->f190=0.6875f;
 pvars->f194=0.9375f;
 pvars->f17C=0.30000001192092896f;
 pvars->f180=0.020000001415610313f;
 pvars->f184=0.006000000052154064f;
 pvars->f188=0.026000000536441803f;
 pvars->f18C=0.000800000037997961f;
 pvars->f19C=0.150000006f;
 pvars->f1CC=6;
 pvars->f1CD=12;
 pvars->fAC=pvars->f404;
 pvars->f1DB=27;
 pvars->f1CE=6;
 pvars->f1CF=12;
 pvars->f1BC=0.5f;
 pvars->f1B8=0.200000003f;
 pvars->f1DC=pvars->f404;
 pvars->f70=0.6875f;
 pvars->f74=0.3125f;
 pvars->f1D7=1;
 pvars->f1D8=0;
 pvars->f1D9=0;
 pvars->f198=0;
 pvars->f1A9=1;
 pvars->f78=1.25f;
 pvars->f7C=2.1875f;
 pvars->f80=1.658062816f;
 pvars->fA0=0.8726646304f;
 pvars->f9C=0.003920000046491623f;

 walker_set_params((Mo_60C8 *)moby,0.012000000104308128f,0.15000000596046448f,0.020943952724337578f,0.1745329350233078f);
 pvars->f58=20;
 pvars->f5A=14;
 if(!pvars->f34) {pvars->f34=10;pvars->f30=10.0f;}
 pvars->f3E=1;
 pvars->f39=0;
 pvars->f3F=0;
 pvars->f40=1.6f;
 torso=moby_spawn(0x1610,0x80);
 pvars->f3EC=torso;
 if(!torso) {moby_remove(moby_bytes);return 1;}
 if(pvars->f40E)torso->flags &=0xfbff;
 pvars->f3EC->parent=moby;
 pvars->f3EC->position=moby->position;
 pvars->f3EC->rotation=moby->rotation;
 pvars->f3EC->packed=moby->packed;
 moby_update_bounds(pvars->f3EC);
 pvars->f3EC->classid=moby->classid;
 pvars->f3EC->type=moby->type;
 pvars->f3EC->flags|=0x100;
 pvars->f3EC->position=moby->position;
 pvars->f3EC->rotation=moby->rotation;
 mat3_from_euler_vu0((char *)pvars->f3EC+0xc0,&pvars->f3EC->rotation);
 pvars->f240=pvars->f3EC;
 pvars->f3EC->anim=7;
 pvars->f3F6=1;
 moby->scale=moby->model->scale*1.25f;
 pvars->f3EC->scale=pvars->f3EC->model->scale*1.25f;
 if(pvars->f38C!=-1) {
  u8 *p=areas+pvars->f38C*0x30;
  if(*(short *)(p+0x32)==1) {
   int value=**(int **)(p+0x40);
   pvars->f38C=-1;
   pvars->f388=value;
  }
 }
 soldier_bot_pick_move_mode((Mo_60C8 *)moby);
 if(pvars->f3B8) {
  pvars->f360=moby->position;
  pvars->f3B4=moby->rotation.z;
  moby_set_state(moby,7,4);
  show_359C78(moby,pvars);
  goto configured;
 } else if(pvars->f3A4!=-1) {
  moby_set_state(moby,3,4);
  show_359C78(moby,pvars);
  goto configured;
 } else if(pvars->f3A8!=-1) {
  if(pvars->f3AC) {
   moby_set_state(moby,4,4);
   pvars->f3EC->flags|=2;
   pvars->f3EC->flags|=4;
  } else {
   moby_set_state(moby,5,4);
   pvars->f39C=0;
  }
  show_359C78(moby,pvars);
  goto configured;
 } else if(pvars->f3A0) {
  moby_set_state(moby,7,0);
  soldier_bot_anim_blend(moby,2,0,0);
  show_359C78(moby,pvars);
  goto configured;
 }

hidden:
 moby_set_state(moby,1,0);
 soldier_bot_anim_blend(moby,0,0,0);
configured:
 if(pvars->f3C8) {
  moby->update=0;
  moby->flags=(moby->flags|0x41)&0xefff;
  moby_sounds_stop((Mo_60C8 *)moby,1);
  pvars->f3EC->flags|=0x41;
  pvars->f3EC->flags&=0xefff;
  pvars->f3EC->update=0;
  moby_sounds_stop((Mo_60C8 *)pvars->f3EC,1);
  moby->flags|=6;
  pvars->f3EC->flags|=2;
  pvars->f3EC->flags|=4;
 }
 if(pvars->f3DA) {
  pvars->fA8|=4;
  pvars->f78=0.7f;
  pvars->f7C=0.7f;
  moby->flags|=0x100;
  pvars->f80=12.566371f;
  pvars->fA8|=1;
 }
 if(pvars->f3FC) {
  pvars->f394=1;
  pvars->f1BC=1.0f;
  pvars->f1B8=0.2f;
  moby_anim_blend(moby,19,0,0);
  moby_anim_blend(pvars->f3EC,2,0,0);
  moby_anim_blend(moby,19,0,1);
  moby_anim_blend(pvars->f3EC,2,0,1);
  pvars->fA8|=0x414;
 }
 return 0;
}
/* localdecomp:end func_L05_00359C78 */

/* localdecomp:start func_L05_0035A2B0 */
extern s32 moby_group_total_0035A2B0;
__asm__(".extern D_L05_001DFBD8_0035A2B0, 16");
extern u8 *moby_array_0035A2B0;
__asm__(".extern D_L05_001DFB9C_0035A2B0, 16");
extern u16 *moby_groups_0035A2B0[];

/* Returns the first Soldier Bot in state 7 in moby group n, or 0. */
u8 *soldier_bot_group_find_state7(s32 group) {
    u16 *member;
    u8 *moby;
    member = moby_groups_0035A2B0[group];
    for (;;) {
        if ((group & 0xFF) == 0xFF) break;
        if (moby_group_total_0035A2B0 < group) break;
        if (member == 0) break;
        if ((s16)member[-1] < 0 && member != moby_groups_0035A2B0[group]) break;
        moby = moby_array_0035A2B0 + ((*member & 0x7FFF) << 8);
        if (moby == 0)
            break;
        if (*(s16 *)(moby + 0xAA) == 0x1625 && moby[0x20] == 7)
            return moby;
        member++;
    }
    return 0;
}
/* localdecomp:end func_L05_0035A2B0 */

/* localdecomp:start func_L05_0035A380 */
extern void mat3_from_euler_vu0(void *, void *);
extern void vec_scale(void *, void *, f32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_cut(void *, s32, s32);

/* Deploys a hidden Soldier Bot at pos with the given yaw: restores drawing and collision for
   legs and torso, starts them at half size in state 8 and records the deploying moby in pvars
   +0x3F0. */
void soldier_bot_deploy(u8 *moby, u8 *pos, s32 deployer, f32 yaw)
{
    vu0_v4 rotation;
    u8 *pvars;

    qzero(&rotation);
    rotation.z = yaw;
    pvars = *(u8 **)(moby + 0x68);
    *(vu0_q *)(moby + 0x10) = *(vu0_q *)pos;
    *(vu0_v4 *)(moby + 0xF0) = rotation;
    mat3_from_euler_vu0(moby + 0xC0, &rotation);
    *(vu0_q *)(*(u8 **)(pvars + 0x3EC) + 0x10) = *(vu0_q *)pos;
    *(vu0_v4 *)(*(u8 **)(pvars + 0x3EC) + 0xF0) = rotation;
    mat3_from_euler_vu0(*(u8 **)(pvars + 0x3EC) + 0xC0, &rotation);
    *(u16 *)(moby + 0x34) &= ~0x41;
    *(u16 *)(moby + 0x34) |= *(u16 *)(*(u8 **)(moby + 0x24) + 0x44) & 0x1000;
    *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
    *(u16 *)(*(u8 **)(pvars + 0x3EC) + 0x34) &= ~0x41;
    *(u16 *)(*(u8 **)(pvars + 0x3EC) + 0x34) |= *(u16 *)(*(u8 **)(*(u8 **)(pvars + 0x3EC) + 0x24) + 0x44) & 0x1000;
    *(s32 *)(*(u8 **)(pvars + 0x3EC) + 0x98) = *(s32 *)(*(u8 **)(*(u8 **)(pvars + 0x3EC) + 0x24) + 0x10);
    (*(u8 **)(pvars + 0x3EC))[0x20] = 0xC;
    *(u16 *)(*(u8 **)(pvars + 0x3EC) + 0x34) &= ~2;
    *(u16 *)(*(u8 **)(pvars + 0x3EC) + 0x34) &= ~4;
    *(f32 *)(pvars + 0x3B0) = 0.5f;
    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * *(f32 *)(pvars + 0x3B0);
    *(f32 *)(*(u8 **)(pvars + 0x3EC) + 0x2C) = *(f32 *)(*(u8 **)(*(u8 **)(pvars + 0x3EC) + 0x24) + 0x24) * *(f32 *)(pvars + 0x3B0);
    *(s32 *)(pvars + 0x3F0) = deployer;
    vec_scale(pvars + 0x110, moby + 0xC0, 0.080000006f);
    *(s32 *)(pvars + 0x100) = 0;
    *(s32 *)(pvars + 0xF8) = 0;
    *(s32 *)(pvars + 0xFC) = 0;
    *(f32 *)(pvars + 0x118) = 0.040000003f;
    qzero(pvars + 0xC0);
    *(s32 *)(pvars + 0x148) = -1;
    moby_set_state(moby, 8, 5);
    moby_anim_cut(moby, 0x11, 1);
    moby_anim_cut(*(u8 **)(pvars + 0x3EC), 0x11, 1);
}
/* localdecomp:end func_L05_0035A380 */

/* localdecomp:start func_L05_0035A558 */
/* Clears the deploying moby recorded in pvars +0x3F0. */
void soldier_bot_clear_deployer(void *moby) {
    *(s32 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x3F0) = 0;
}
/* localdecomp:end func_L05_0035A558 */

/* localdecomp:start func_L05_0035A568 */
#include "vu0.h"

typedef struct {
    u8 pad[0x3E];
    u8 x3E;
    u8 pad3F[0x47 - 0x3F];
    u8 x47;
    u8 pad48[0x5E - 0x48];
    u8 x5E;
    u8 pad5F;
    u8 x60;
    u8 pad61[0x3EC - 0x61];
    u8 *x3EC;
    u8 pad2[4];
    s16 x3F4;
} V_35A568_0035A568;

extern s32 level_current;
extern s32 machine_gun_enemy_kill_count;
extern s32 moby_group_total_0035A568;
extern u8 *moby_array_0035A568;
extern void *moby_groups_0035A568[];
extern u8 triple_beam_aim_offset_from[8];
extern void skill_point_award(s32);
extern s32 frame_load_below_0035A568(f32);
extern void moby_debris_throw(void *, s32, u8 *, s32, s32, f32, f32, f32, f32, s32, f32, f32, s32, s32, f32);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_killed(void *, s32, s32);
extern void moby_remove(u8 *);
extern void soldier_bot_release_fire_turn_0035A568(u8 *);

/* Destroys the Soldier Bot: unless quiet, spawns the explosion, awards the kill and bumps pvars
   +0x39C on the group's other bots; then removes the torso and gives up the firing turn. It does
   not remove the legs moby. */
void soldier_bot_destroy(u8 *moby, s32 quiet) {
    V_35A568_0035A568 *pvars = *(V_35A568_0035A568 **)(moby + 0x68);
    u16 *member;
    u8 *other;

    if (level_current == 0x11 && (pvars->x60 != 0 || pvars->x47 == 0x87)) {
        machine_gun_enemy_kill_count = machine_gun_enemy_kill_count + 1;
        if (machine_gun_enemy_kill_count >= 0x28) {
            skill_point_award(0x13);
        }
    }
    if (quiet == 0) {
        if (pvars->x60 == 0 && pvars->x5E == 0) {
            if (pvars->x3E != 2) {
                vu0_v4 pos;
                s32 debris_variant = 1;
                s32 debris_mask = 7;
                s32 size;

                if (pvars->x3EC != 0) {
                    pos = *(vu0_v4 *)(pvars->x3EC + 0x10);
                    debris_mask = 0x7F;
                    debris_variant = 2;
                } else {
                    pos = *(vu0_v4 *)(moby + 0x10);
                }
                if (frame_load_below_0035A568(1.0f) != 0 || pvars->x3F4 != 0) {
                    debris_variant = 0;
                }
                if (frame_load_below_0035A568(1.4f) != 0) {
                    moby_debris_throw(moby, debris_mask, triple_beam_aim_offset_from, 3, debris_variant, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 1.0f);
                }
                size = pvars->x3F4 != 0 ? 3 : 7;
                explosion_spawn((u8 *)&pos, 0, size, size, size, size, size + 5, 0, 0.9f, 0.0f, 0.0f, 0.0f,
                                  0, 0, 0, 0, 0, 0, 0x10000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                                  0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            }
        }
        moby_killed(moby, 0, 3);
        if (moby[0x21] != 0xFF) {
            member = moby_groups_0035A568[moby[0x21]];
            while (moby[0x21] != 0xFF && moby[0x21] <= moby_group_total_0035A568 && member != 0 &&
                   ((s16)member[-1] >= 0 || member == moby_groups_0035A568[moby[0x21]])) {
                other = moby_array_0035A568 + ((*member & 0x7FFF) << 8);
                if (other == 0)
                    break;
                if (*(s16 *)(other + 0xAA) == 0x1625 && *(u8 **)(other + 0x68) != 0)
                    (*(s32 *)(*(u8 **)(other + 0x68) + 0x39C))++;
                member++;
            }
        }
    }
    if (pvars->x3EC != 0) {
        moby_remove(pvars->x3EC);
        pvars->x3EC = 0;
    }
    soldier_bot_release_fire_turn_0035A568(moby);
}
/* localdecomp:end func_L05_0035A568 */

/* localdecomp:start func_L05_0035A880 */
extern void timer_tick(void *);
extern void timer_tick_short(void *);
extern void joint_layer_target_scale_by_flag(void *a, void *b, s32 c, s32 d, f32 e);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(u8 *);
extern void soldier_bot_thruster_particles(u8 *);
extern void soldier_bot_draw_joint_glows(u8 *);
extern void soldier_bot_draw_thruster_glows(u8 *);
extern void draw_callback2_add(void *, u8 *);
extern u8 camera_position[];

/* End of the Soldier Bot's frame: ticks its timers, aims the joint layer, probes the ground when
   near and queues the glow draws (plus thruster effects when flying). */
void soldier_bot_frame_end(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    timer_tick(pvars + 0x3D0);
    timer_tick_short(pvars + 0x3D4);
    if (*(u16 *)(moby + 0x96) < 0xFFFF) {
        (*(u16 *)(moby + 0x96))++;
    }
    joint_layer_target_scale_by_flag(*(void **)(pvars + 0x3EC), pvars + 0x2D0, 3, 1, 2.5f);
    if (moby[0x31] != 0) {
        if (vec_distance_squared(camera_position, moby + 0x10) < 576.0f) {
            moby_ground_probe(moby);
            moby[0x6F] = 0x16;
        }
        if (moby[0x31] != 0) {
            if (soldier_bot_is_flying(moby)) {
                soldier_bot_thruster_particles(moby);
                draw_callback2_add(soldier_bot_draw_thruster_glows, moby);
            }
            draw_callback2_add(soldier_bot_draw_joint_glows, moby);
        }
    }
}
/* localdecomp:end func_L05_0035A880 */

/* localdecomp:start func_L05_0035A980 */
extern u8 *moby_array;

/* Alerts the bot's moby group: sets pvars +0x3D8 on members of the same class and pvars +0x8D8
   on class 0x1619 members. A bot with no group sets only its own. */
void soldier_bot_alert_group(u8 *moby) {
    u16 *member;
    u8 *other;
    if (moby[0x21] == 0xFF) {
        *(s16 *)(*(u8 **)(moby + 0x68) + 0x3D8) = 1;
        return;
    }
    member = moby_groups[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= moby_group_total && member != 0 &&
           ((s16)member[-1] >= 0 || member == moby_groups[moby[0x21]])) {
        other = moby_array + ((*member & 0x7FFF) << 8);
        if (other == 0)
            break;
        if (*(s16 *)(other + 0xAA) == *(s16 *)(moby + 0xAA))
            *(s16 *)(*(u8 **)(other + 0x68) + 0x3D8) = 1;
        if (*(s16 *)(other + 0xAA) == 0x1619)
            *(s32 *)(*(u8 **)(other + 0x68) + 0x8D8) = 1;
        member++;
    }
}
/* localdecomp:end func_L05_0035A980 */

/* localdecomp:start func_L05_0035AA68 */
typedef struct { u8 pad[0x3EC]; void *x3EC; } V_359930;
typedef struct { u8 pad[0x68]; V_359930 *x68; } O_359930;
extern void moby_anim_blend(void *, s32, s32, s32);
/* Blends both the legs and the torso to the same animation; the three arguments are sequence,
   keyframe and ticks. */
void soldier_bot_anim_blend(O_359930 *moby, s32 sequence, s32 keyframe, s32 ticks) {
    V_359930 *pvars = moby->x68;
    moby_anim_blend(moby, sequence, keyframe, ticks);
    moby_anim_blend(pvars->x3EC, sequence, keyframe, ticks);
}
/* localdecomp:end func_L05_0035AA68 */

/* localdecomp:start func_L05_0035AAC8 */
extern s32 soldier_bot_point_in_close_range(u8 *a0, Vec4 *a1);
typedef struct { u8 pad[0x68]; u8 *x68; } O_359990;
extern s32 moby_is_point_in_front(O_359990 *, u8 *);
/* Returns 1 when the target point (pvars +0x220) is not in close range and is in front of the
   bot. */
s32 soldier_bot_target_ahead(O_359990 *moby) {
    s32 result = 0;
    u8 *target = moby->x68 + 0x220;
    if (((s32 (*)(O_359990 *, u8 *))soldier_bot_point_in_close_range)(moby, target) == 0) {
        result = moby_is_point_in_front(moby, target) != 0;
    }
    return result;
}
/* localdecomp:end func_L05_0035AAC8 */

/* localdecomp:start func_L05_0035AB28 */
extern void vec_set_length(void *, void *, f32);
extern u8 *coll_hit_moby[];
extern s32 coll_line(void *, void *, s32, void *, s32);

/* Casts a line 3 units towards the target, level, from height h above the moby. Returns 1 if it
   is clear or hits the target moby or a Soldier Bot. */
s32 soldier_bot_short_line_check(u8 *moby, f32 height)
{
    vu0_v4 from;
    vu0_v4 to;
    u8 *pvars;
    u8 *hit_moby;
    s32 result;

    *(vu0_q *)&from = *(vu0_q *)(moby + 0x10);
    pvars = *(u8 **)(moby + 0x68);
    from.z += height;
    vec_sub_ba(&to, pvars + 0x220, &from);
    to.z = 0.0f;
    vec_set_length(&to, &to, 3.0f);
    vec_add_ab(&to, &to, &from);
    if (coll_line(&from, &to, 0x10, moby, 0) == 0) {
        return 1;
    }
    hit_moby = coll_hit_moby[0];
    result = 0;
    if (hit_moby != 0 && (*(s16 *)(hit_moby + 0xAA) == 0x1625 || hit_moby == *(u8 **)(pvars + 0x230))) {
        result = 1;
    }
    return result;
}
/* localdecomp:end func_L05_0035AB28 */

/* localdecomp:start func_L05_0035AC08 */
extern void moby_point_position(s32, s32, void *);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);

/* Returns 1 when the line from the torso's point 0 to the target is clear or hits the target
   moby. A class 0x186D moby hit by it is put in state 4 unless in state 2 or 5. */
s32 soldier_bot_has_line_of_fire(u8 *moby)
{
    u8 *pvars;
    vu0_v4 muzzle;
    vu0_v4 target;
    u8 *hit_moby;
    s32 hit;
    s32 result;

    pvars = *(u8 **)(moby + 0x68);
    moby_point_position(*(s32 *)(pvars + 0x3EC), 0, &muzzle);
    *(vu0_q *)&target = *(vu0_q *)(pvars + 0x220);
    moby_list_coll_on();
    hit = coll_line(&muzzle, &target, 0x10, moby, 0);
    if (hit != 0) {
        hit_moby = coll_hit_moby[0];
        if (hit_moby != 0 && *(s16 *)(hit_moby + 0xAA) == 0x186D && hit_moby[0x20] != 2 && hit_moby[0x20] != 5) {
            hit_moby[0x20] = 4;
        }
    }
    moby_list_coll_off();
    if (hit == 0) {
        return 1;
    }
    {
        u8 *blocker = coll_hit_moby[0];
        result = 0;
        if (blocker != 0) {
            result = blocker == *(u8 **)(pvars + 0x230);
        }
    }
    return result;
}
/* localdecomp:end func_L05_0035AC08 */

/* localdecomp:start func_L05_0035ACD8 */
extern u8 *coll_hit_moby[];
extern void moby_point_position(s32, s32, void *);
extern s32 coll_line(void *, void *, s32, void *, s32);

/* Returns 0 only when the line from the torso's point 0 to the target hits a Soldier Bot that is
   not the target, otherwise 1. */
s32 soldier_bot_no_ally_in_line_of_fire(u8 *moby)
{
    u8 *pvars;
    u8 *hit_moby;
    s32 muzzle[4];

    pvars = *(u8 **)(moby + 104);
    moby_point_position(*(s32 *)(pvars + 1004), 0, muzzle);
    if (coll_line(muzzle, pvars + 544, 0, moby, 0)) {
        hit_moby = coll_hit_moby[0];
        if (hit_moby != 0 && *(s16 *)(hit_moby + 170) == 5669) {
            return hit_moby == *(u8 **)(pvars + 560);
        }
    }
    return 1;
}
/* localdecomp:end func_L05_0035ACD8 */

/* localdecomp:start func_L05_0035AD60 */
extern s32 rand_below(s32);
extern s32 soldier_bot_has_line_of_fire(u8 *);
extern void vec_random_direction_length(void *, f32, f32);
extern void moby_point_position(s32, s32, void *);
extern void moby_joint_matrix(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void projectile_1c33_spawn(void *, void *, void *, void *, f32);
extern s32 moby_play_sound(s32, s32, void *);

/* Fires one shot (class 0x1C33) from the torso towards the target, scattered at random about one
   time in four unless there is a line of fire, and plays sound 3. */
void soldier_bot_fire(u8 *moby)
{
    u8 *pvars;
    vu0_v4 muzzle;
    vu0_v4 velocity;
    vu0_v4 barrel;
    vu0_v4 target;
    vu0_v4 scatter;
    vu0_v4 muzzle_matrix[4];

    pvars = *(u8 **)(moby + 0x68);
    target = *(vu0_v4 *)(pvars + 0x220);
    /* Without a line of fire, one shot in four gets the random offset. */
    if (rand_below(4) == 0 && soldier_bot_has_line_of_fire(moby) == 0) {
        vec_random_direction_length(&scatter, 0.8f, 1.2f);
        if (rand_below(2)) {
            scatter.x = -scatter.x;
        }
        if (rand_below(2)) {
            scatter.y = -scatter.y;
        }
        vec_add_ab(&target, &target, &scatter);
    }
    moby_point_position(*(s32 *)(pvars + 0x3EC), 0, &muzzle);
    moby_joint_matrix(*(void **)(pvars + 0x3EC), 0, muzzle_matrix);
    vec_set_length(&barrel, muzzle_matrix, 0.1f);
    vec_add_ba(&muzzle, &muzzle, &barrel);
    vec_sub_ab(&velocity, &target, &muzzle);
    vec_set_length(&velocity, &velocity, 0.200000018f);
    projectile_1c33_spawn(moby, *(void **)(pvars + 0x230), &muzzle, &velocity, pvars[0x44]);
    moby_play_sound(3, 0, moby);
}
/* localdecomp:end func_L05_0035AD60 */

/* localdecomp:start func_L05_0035AEC8 */
#include "vu0.h"
extern u8 *cuboids_0035AEC8;
__asm__(".extern D_L05_001DFC80_0035AEC8, 4");
typedef struct { u8 pad[0x2]; s16 h2; u8 pad4[0x2C]; } T_35AEC8;
extern T_35AEC8 *areas_0035AEC8;
__asm__(".extern D_L05_001DF7CC_0035AEC8, 16");
typedef struct {
    u8 pad0[0x350];
    vu0_q q350;
    u8 pad360[0x20];
    s32 f380;
    s32 f384;
    s32 f388;
    s32 f38C;
    u8 pad390[8];
    s32 f398;
    u8 pad39c[8];
    s32 f3A4;
    u8 pad3a8[0x38];
    s32 f3E0;
    u8 pad3e4[0x18];
    s32 f3FC;
} S_35AEC8;
typedef struct {
    u8 pad0[0x10];
    vu0_q q10;
    u8 pad20[0x48];
    S_35AEC8 *s;
} O_35AEC8;
/* Picks the movement mode (pvars +0x3E0) from which paths, cuboid or area the pvars name, and
   sets the destination at +0x350 when the mode is a single point. */
void soldier_bot_pick_move_mode(O_35AEC8 *moby) {
    S_35AEC8 *pvars = moby->s;
    T_35AEC8 *area;
    pvars->f3E0 = 1;
    if (pvars->f384 != -1) {
        pvars->f3E0 = 2;
    } else if (pvars->f388 != -1) {
        pvars->f3E0 = 4;
        pvars->q350 = *(vu0_q *)((u8 *)((pvars->f388 << 7) + (s32)cuboids_0035AEC8) + 0x30);
    } else if (pvars->f380 != -1) {
        pvars->f3E0 = 3;
    } else if (pvars->f38C != -1 && (area = areas_0035AEC8 + pvars->f38C, area[1].h2 != 0)) {
        pvars->f3E0 = 5;
    } else if (pvars->f398 != 0 || pvars->f3FC != 0) {
        pvars->f3E0 = 4;
        pvars->q350 = moby->q10;
    }
    if (pvars->f3A4 != -1 && *(long *)&pvars->f380 == -1 && *(long *)&pvars->f388 == *(long *)&pvars->f380) {
        pvars->f3E0 = 4;
    }
}
/* localdecomp:end func_L05_0035AEC8 */

/* localdecomp:start func_L05_0035AFB8 */
/* PROVISIONAL, VU0 j-constraint form (docs/wiki/Matching-Patterns.md, "VU0 j-form") */
/* The add, the copy into t and the sub interleave with the call setup, so each VU0 instruction is
 * its own statement. The copy loads into y, the add's used-up operand, so it stays after the vadd;
 * t and d are TImode operands (as in "*(vu0_q *)&d = ..." copies) so the sub loads p before t. */
extern void moby_point_position(s32, s32, void *);
extern void moby_joint_matrix(void *, s32, void *);
extern void vec4_transform(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_jitter(void *, f32);
extern f32 rand_range(f32, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 rand_below(s32);
extern u8 *particle_spawn_type_56(void *, void *, void *, s32, s32);
extern vu0_v4 view_position;
__asm__(".extern D_L05_001DD670, 8");
extern u8 soldier_bot_thruster_offsets[8];
__asm__(".extern D_L05_001DD650, 8");
extern u8 soldier_bot_thruster_particle_spec[8];

/* Emits the flying bot's exhaust: five particles at each of two offsets from the torso's point
   2, thrown downward in the bot's axes with a little jitter. */
void soldier_bot_thruster_particles(u8 *moby)
{
    u8 *pvars;
    s32 i;
    s32 j;
    vu0_v4 velocity;
    vu0_v4 position;
    vu0_v4 joint_matrix[4];
    vu0_v4 offset;
    vu0_v4 d;
    vu0_v4 t;

    pvars = *(u8 **)(moby + 0x68);
    *(vu0_q *)&velocity = 0;
    for (i = 0; i < 2; i++) {
        moby_point_position(*(s32 *)(pvars + 0x3EC), 2, &position);
        moby_joint_matrix(*(void **)(pvars + 0x3EC), 2, joint_matrix);
        vec4_transform(&offset, soldier_bot_thruster_offsets + i * 0x10, joint_matrix);
        {
            vu0_q x, y, a, u, w;
            __asm__("lqc2 %0, %1" : "=j"(x) : "m"(position));
            __asm__("lqc2 %0, %1" : "=j"(y) : "m"(offset));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(a) : "j"(x), "j"(y));
            __asm__("lqc2 %0, %1" : "=j"(y) : "m"(view_position));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_q *)&t) : "j"(y));
            __asm__("sqc2 %1, %0" : "=m"(position) : "j"(a));
            __asm__("lqc2 %0, %1" : "=j"(u) : "m"(position));
            __asm__("lqc2 %0, %1" : "=j"(w) : "m"(*(vu0_q *)&t));
            __asm__("vsub.xyz %0, %1, %2" : "=j"(u) : "j"(w), "j"(u));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_q *)&d) : "j"(u));
        }
        vec_set_length(&d, &d, 0.0f);
        vec_add_ab(&position, &position, &d);
        for (j = 0; j < 5; j++) {
            vec_jitter(&position, 0.0f);
            velocity.x = rand_range(0.0f, 0.0f) * 0.020000001f;
            velocity.y = rand_range(0.0f, 0.0f) * 0.020000001f;
            velocity.z = rand_range(-15.0f, -16.0f) * 0.020000001f;
            vec_rotate_by_matrix(&velocity, &velocity, moby + 0xC0);
            particle_spawn_type_56(&position, &velocity, soldier_bot_thruster_particle_spec, rand_below(2), rand_below(3) - 1);
        }
    }
}
/* localdecomp:end func_L05_0035AFB8 */
