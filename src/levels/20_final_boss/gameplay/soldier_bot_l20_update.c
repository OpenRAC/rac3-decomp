#include "common.h"
#include "names/levels/data_20.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "names/variants/levels/20_final_boss/gameplay/soldier_bot_l20_update.h"

typedef struct { u8 pad0[0x394]; s32 x394; u8 pad1[0x5C]; s16 x3F4; } SoldierBotL20AnimVars;
typedef struct { u8 pad0[0x68]; SoldierBotL20AnimVars *x68; } SoldierBotL20Moby;

typedef int u128_t __attribute__((mode(TI)));
typedef union Mo_ { u8 b[0x100]; s8 c[0x100]; s16 h[0x80]; u16 uh[0x80]; s32 i[0x40]; u32 u[0x40]; f32 f[0x40]; void *p[0x40]; union Pv_ *pv[0x40]; union Mo_ *mp[0x40]; u128_t q[0x10]; } Mo;
typedef union Pv_ { u8 b[0x400]; s8 c[0x400]; s16 h[0x200]; u16 uh[0x200]; s32 i[0x100]; u32 u[0x100]; f32 f[0x100]; void *p[0x100]; Mo *mp[0x100]; u128_t q[0x40]; } Pv;
typedef struct { s32 n; s32 pad[3]; u128_t pt[1]; } Path;
typedef struct { u8 x0[2]; s16 n; u8 x4[0xC]; s32 *list; u8 x14[0x1C]; } Area;
typedef struct { u8 x0[0x30]; Area a[1]; } Zones;
typedef struct { u8 x0[0x30]; u128_t pos; u8 x40[0x40]; } Spot;
typedef struct { u8 p0[2]; s16 cnt; u8 p4[0xC]; s32 *list; u8 p14[0x1C]; } ShapeGroup;
typedef struct { u8 hdr[0x30]; ShapeGroup e[1]; } ShapeGroupTable;

/* localdecomp:start func_L20_003FB630 */
extern s32 soldier_bot_l20_in_thruster_anim(void *);
extern void soldier_bot_anim_blend(void *, s32, s32, s32);

/* Blends the moby to its idle animation, unless it is in animation 0x12 or 0x13: 6 when pvar
   0x3F4 is 0, otherwise 5 or 4 depending on whether pvar 0x394 is set. */
void soldier_bot_l20_start_idle_anim(SoldierBotL20Moby *moby) {
    SoldierBotL20AnimVars *pvars;

    pvars = moby->x68;
    if (soldier_bot_l20_in_thruster_anim(moby) != 0) {
        return;
    }
    if (pvars->x3F4 != 0) {
        if (pvars->x394 != 0) {
            soldier_bot_anim_blend(moby, 5, 0, 8);
        } else {
            soldier_bot_anim_blend(moby, 4, 0, 8);
        }
    } else {
        soldier_bot_anim_blend(moby, 6, 0, 8);
    }
}
/* localdecomp:end func_L20_003FB630 */

/* localdecomp:start func_L20_003FB6A8 */
/* `soldier_bot_l20_update`: a two-moby enemy's per-frame update on the final boss level (the moby and its
   partner moby at pvar 0x3EC), a switch on the moby's mode (m+0x95: 0-5) and one on its state (m+0x20:
   1-18, with switch 3 on pvar 0x3E0 in state 10); 0.64 to `soldier_bot_update`, whose helpers
   func_L05_00355AE8..00355DD8 it calls. Written from retail with an m2c draft (Opus, 2026-11-08),
   finished by Opus r0/s3/b1 (2026-11-13/14).
   Needs @ps2as on its file (the inline lui/ori/mtc1 float constants), vu0.h's fabs_asm (state 9's
   abs.s) and the .extern size hints for the $gp scalars.
   What mattered at the end:
   - no pos/tgt locals for m+0x10 and pv+0x350/0x360: every use is the expression, and GCSE's reaching
     register for m+0x10 is retail's $s6 in states 9 and 10 (state 9's addiu $v0 / move $a0 / move $s6
     triple is that copy; a C local gives one instruction less or the wrong register);
   - state 13's two animation calls each in their own arm with the arm's tail (partner call, state
     store): retail cross-jumps the identical tails, which a call falling through to a label (the
     scheduler's USE after it) prevents;
   - the moby array indexed as Mo[] (sizeof 0x100), sp90 an array (its address recomputed per call),
     state 18's two-statement clear, case 6's record tested through the full expression at each use
     and the q[0x350] store through a raw u128 cast (retail reloads `shape_group_table` after it). */


extern void explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void teleport_fade_start(Mo *, u8 *, u8 *, s32, s32, s32, s32, s32, s32, s32);
extern s32 soldier_bot_l20_update_common(Mo *);
extern void fe_func_003C2880(Mo *);
extern s32 class_sound_play(s32, s32, Mo *, s32);
extern void soldier_bot_l20_remove(Mo *, s32);
extern s32 moby_substate_entered(Mo *);
extern s32 moby_state_entered(Mo *);
extern s32 fe_func_00382498(s32, s32);
extern s32 fe_func_00382468(s32);
extern f32 fe_func_003824E0(f32, f32);
extern void moby_sounds_stop(Mo *, s32);
extern s32 fe_func_0038CB00(u8 *);
extern void moby_set_state(Mo *, s32, s32);
extern void soldier_bot_anim_blend(void *, s32, s32, s32);
extern void alert_group_e81e0(s32, s32);
extern s32 fe_func_003A52A0(s32, s32, Mo *);
extern s32 enemy_knockback_update(Mo *, u8 *);
extern s32 soldier_bot_l20_in_thruster_anim(void *);
extern f32 soldier_bot_distance_to_moby(Mo *, Mo *);
extern void walker_set_params(Mo *, f32, f32, f32, f32);
extern f32 soldier_bot_distance_to_point(Mo *, u128_t *);
extern f32 soldier_bot_point_distance(Mo *, u128_t *, u128_t *);
extern s32 soldier_bot_face_point(Mo *, u128_t *);
extern void walker_set_path(Mo *, Path *, s32, s32);
extern void fe_func_003C3A10(Mo *, s32, s32, s32);
extern s32 map_path_start_by_index(Mo *, s32);
extern s32 walker_follow_path_by_index(Mo *, s32);
extern u8 *fe_func_00382348(Mo *);
extern s32 fe_func_0038CAD0(u8 *);
extern s32 moby_group_count(s32, s32, s32);
extern s32 walker_jump_step(Mo *, f32, f32, f32);
extern void walker_step_in_place(Mo *);
extern f32 fe_func_0038CF38(void *, void *);
extern f32 fe_func_0038CF00(void *, void *);
extern void walker_step_facing_point(Mo *, u8 *);
extern void walker_step(Mo *, u8 *, f32);
extern f32 fe_func_0038DBA0(f32, f32);
extern f32 fe_func_0038D160(f32, f32);
extern void walker_turn_towards(Mo *, f32);
extern void soldier_bot_l20_alert_group(Mo *);
extern void soldier_bot_l20_start_idle_anim(SoldierBotL20Moby *);
extern void nav_goal_set_moby(Mo *, Mo *, u8 *);
extern void nav_goal_update(Mo *, u8 *, s32, s32);
extern void walker_step_weaving(Mo *, u8 *, f32);
extern s32 soldier_bot_l20_target_ahead(Mo *);
extern s32 soldier_bot_path_clear_high(Mo *);
extern s32 soldier_bot_path_clear_low(Mo *);
extern s32 func_L05_00355AE8(Mo *);
extern s32 soldier_bot_l20_no_ally_in_line_of_fire(Mo *);
extern void walker_frame_move_to(Mo *, u8 *);
extern void nav_goal_set_point(Mo *, u128_t *, u8 *);
extern void soldier_bot_l20_pick_mode(Mo *);
extern void soldier_bot_l20_fire(Mo *);
extern s32 soldier_bot_l20_walker_move(Mo *);
extern f32 moby_anim_frame_number(Mo *);
extern void fe_func_003C2F58(Mo *, s32, u128_t *);
extern void segment_closest_point(u128_t *, u128_t *, u128_t *, u8 *);
extern s32 ball_damage_pushed(Mo *, f32, u128_t *, s32, f32, f32, s32, s32, s32);
extern void soldier_bot_l20_frame_end(Mo *);

extern s32 final_boss_phase_two_started;
extern s32 final_boss_defeated;
extern f32 soldier_bot_l20_combat_speed;
extern f32 soldier_bot_l20_combat_accel;
extern f32 soldier_bot_l20_combat_turn_speed;
extern f32 soldier_bot_l20_combat_turn_accel;
extern f32 soldier_bot_l20_patrol_speed;
extern f32 soldier_bot_l20_patrol_accel;
extern f32 soldier_bot_l20_patrol_turn_speed;
extern f32 soldier_bot_l20_patrol_turn_accel;
extern f32 soldier_bot_l20_flight_speed;
extern f32 soldier_bot_l20_flight_accel;
extern f32 soldier_bot_l20_flight_turn_speed;
extern f32 soldier_bot_l20_flight_turn_accel;
extern f32 soldier_bot_l20_launch_grow_step;
extern f32 soldier_bot_l20_jump_takeoff_frame;
extern f32 soldier_bot_l20_jump_apex_frame;
extern f32 soldier_bot_l20_jump_land_frame;
extern f32 soldier_bot_l20_repeat_fire_anim_speed;
extern f32 soldier_bot_l20_melee_reach;
extern f32 soldier_bot_l20_melee_anim_speed;
extern f32 soldier_bot_l20_melee_push;
extern f32 soldier_bot_l20_melee_hit_radius;
extern f32 soldier_bot_l20_moving_fire_anim_speed;
extern f32 soldier_bot_l20_ready_anim_speed;
extern f32 soldier_bot_l20_melee_start_distance;
extern f32 soldier_bot_l20_low_shot_distance;
extern f32 soldier_bot_l20_melee_hit_first_frame;
extern f32 soldier_bot_l20_melee_hit_last_frame;
extern f32 soldier_bot_l20_aim_tolerance_degrees;
extern f32 D_L20_001DF664;
extern f32 soldier_bot_l20_land_anim_height;
extern s32 soldier_bot_l20_ready_timeout;
extern s32 soldier_bot_l20_fire_delay;
extern s32 frame_counter;
extern u8 *shape_group_table;
extern Spot *cuboid_table;
extern Mo *moby_array;
extern Mo *moby_array_d;
extern s32 moby_group_total;
extern s32 moby_group_total_d;
extern s16 *moby_groups[];
extern Path *map_path_table[];

__asm__(".extern D_L20_001DEBEC, 4");
__asm__(".extern D_L20_001DEBF0, 4");
__asm__(".extern D_L20_001DF5C0, 4");
__asm__(".extern D_L20_001DF5C4, 4");
__asm__(".extern D_L20_001DF5C8, 4");
__asm__(".extern D_L20_001DF5CC, 4");
__asm__(".extern D_L20_001DF5D0, 4");
__asm__(".extern D_L20_001DF5D4, 4");
__asm__(".extern D_L20_001DF5D8, 4");
__asm__(".extern D_L20_001DF5DC, 4");
__asm__(".extern D_L20_001DF5E0, 4");
__asm__(".extern D_L20_001DF5E4, 4");
__asm__(".extern D_L20_001DF5E8, 4");
__asm__(".extern D_L20_001DF5EC, 4");
__asm__(".extern D_L20_001DF610, 4");
__asm__(".extern D_L20_001DF618, 4");
__asm__(".extern D_L20_001DF61C, 4");
__asm__(".extern D_L20_001DF620, 4");
__asm__(".extern D_L20_001DF628, 4");
__asm__(".extern D_L20_001DF634, 4");
__asm__(".extern D_L20_001DF638, 4");
__asm__(".extern D_L20_001DF63C, 4");
__asm__(".extern D_L20_001DF640, 4");
__asm__(".extern D_L20_001DF644, 4");
__asm__(".extern D_L20_001DF648, 4");
__asm__(".extern D_L20_001DF64C, 4");
__asm__(".extern D_L20_001DF654, 4");
__asm__(".extern D_L20_001DF658, 4");
__asm__(".extern D_L20_001DF65C, 4");
__asm__(".extern D_L20_001DF660, 4");
__asm__(".extern D_L20_001DF664, 4");
__asm__(".extern D_L20_001DF670, 4");
__asm__(".extern D_L20_001DF668, 4");
__asm__(".extern D_L20_001DF66C, 4");
__asm__(".extern D_L20_001E02D8, 4");
__asm__(".extern D_L20_001E029C, 4");

#include "vu0.h"

/* Returns 1 if a is less than b, else 0. */
static __inline__ s32 f_lt(f32 a, f32 b) { return a < b; }
/* Returns 1 if a is less than or equal to b, else 0. */
static __inline__ s32 f_le(f32 a, f32 b) { return a <= b; }

/* Per-frame update of a two-moby enemy (itself and the partner at pvar 0x3EC): handles death,
   then animation and state changes by sub-state and state, covering waking on a trigger, path
   following, attacks and the dive with damage. */
void soldier_bot_l20_update(Mo *moby) {
    Pv *pvars;
    u128_t sp90[1];
    u128_t spA0;
    u128_t spB0;
    u128_t spC0;
    u128_t spD0;
    u128_t spE0;

    pvars = moby->pv[0x68/4];
    if ((pvars->i[0x3C8/4] != 0) && (moby->b[0x20] == 7)) {
        return;
    }
    if (soldier_bot_l20_update_common(moby) != 0) {
        fe_func_003C2880(moby);
        return;
    }
    if (final_boss_phase_two_started == 0) {
        return;
    }
    if (final_boss_defeated != 0) {
        fe_func_003C2880(pvars->mp[0x3EC/4]);
        fe_func_003C2880(moby);
        return;
    }
    if (pvars->h[0x3DA/2] != 0) {
        moby->uh[0x34/2] |= 0x100;
    }
    if (pvars->f[0x30/4] <= 0.0f) {
        class_sound_play(9, 0, pvars->mp[0x3EC/4], 0x1610);
        soldier_bot_l20_remove(moby, 0);
        explosion_spawn(moby->b + 0x10, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, 1.0f, 0.0f, 0.0f, 0.0f,
                          0, 0, 0, 0, 0, 0, 0x10000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        fe_func_003C2880(moby);
        return;
    }
    switch (moby->b[0x95]) {
    case 0:
        if ((moby_substate_entered(moby) != 0) && (pvars->h[0x3D6/2] == 0)) {
            pvars->h[0x3D6/2] = (fe_func_00382498(0, 0x1E) * 5 + 2) / 6;
        }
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
        if (((pvars->h[0x234/2] == 1) && (fe_func_0038CB00(pvars->b + 0x3D6) != 0)) || (pvars->h[0x3D8/2] != 0)) {
            pvars->mp[0x3EC/4]->uh[0x34/2] &= 0xFFFD;
            pvars->mp[0x3EC/4]->uh[0x34/2] &= 0xFFFB;
            moby_set_state(moby, 0xA, 2);
            if (pvars->i[0x3A0/4] != 0) {
                teleport_fade_start(moby, moby->b + 0x10, moby->b + 0xF0, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                teleport_fade_start(pvars->mp[0x3EC/4], pvars->mp[0x3EC/4]->b + 0x10, pvars->mp[0x3EC/4]->b + 0xF0, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                pvars->i[0x3A0/4] = 0;
            }
        }
        break;
    case 1:
        if ((pvars->h[0x234/2] == 1) || (pvars->h[0x3D8/2] != 0)) {
            moby_set_state(moby, 0xA, 2);
        }
        break;
    case 2:
        if (moby_substate_entered(moby) != 0) {
            pvars->mp[0x3EC/4]->uh[0x34/2] &= 0xFFFD;
            pvars->mp[0x3EC/4]->uh[0x34/2] &= 0xFFFB;
            pvars->mp[0x3EC/4]->uh[0x34/2] &= 0xFFFE;
            pvars->mp[0x3EC/4]->uh[0x34/2] &= 0xFFBF;
            moby->uh[0x34/2] &= 0xFFBA;
        } else if (pvars->h[0x234/2] != 1) {
            moby_set_state(moby, 1, 1);
            soldier_bot_anim_blend(moby, 8, 0, 8);
            pvars->i[0x3D0/4] = (fe_func_00382498(0x244, 0x258) * 5 + 2) / 6;
            if (moby->b[0xBC] == 0) {
                if ((moby->b[0x21] < moby_group_total_d) && (moby_groups[moby->b[0x21]] != 0)) {
                    alert_group_e81e0(moby->b[0x21], 0);
                }
            }
        }
        break;
    case 3:
        if (moby_substate_entered(moby) != 0) {
            if (moby->b[0xBC] == 0) {
                if ((moby->b[0x21] < moby_group_total_d) && (moby_groups[moby->b[0x21]] != 0)) {
                    alert_group_e81e0(moby->b[0x21], 0);
                }
            }
            if ((moby->b[0x42] == 0x10) || (moby->b[0x43] == 0x10)) {
                moby->f[0x48/4] = D_L20_001DF664;
                pvars->mp[0x3EC/4]->f[0x48/4] = D_L20_001DF664;
            }
            fe_func_003A52A0(4, 0, moby);
        }
        {
        s32 r = enemy_knockback_update(moby, pvars->b + 0x160);
        if (pvars->f[0x30/4] <= 0.0f) {
            soldier_bot_l20_remove(moby, 0);
            fe_func_003A52A0(5, 0, moby);
            explosion_spawn(moby->b + 0x10, 0, 0xA, 0xA, 0xA, 0xA, 0x1E, 0, 0.5f, 0.0f, 0.0f, 0.0f,
                              0, 0, 0, 0, 0, 0, 0x10000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            fe_func_003C2880(moby);
            return;
        }
        if (r & 2) {
            moby_set_state(moby, 0xA, 2);
            if ((soldier_bot_l20_in_thruster_anim(moby) == 0) && (soldier_bot_distance_to_moby(moby, pvars->mp[0x230/4]) < soldier_bot_l20_melee_start_distance)) {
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
    switch (moby->b[0x20]) {
    case 1:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, soldier_bot_l20_patrol_accel * 0.00040000002f, soldier_bot_l20_patrol_speed * 0.020000001f,
                              soldier_bot_l20_patrol_turn_accel * 0.017453292f * 0.00040000002f, soldier_bot_l20_patrol_turn_speed * 0.017453292f * 0.020000001f);
            if (pvars->i[0x390/4] != -1) {
                Path *p;
                f32 d;
                u8 c;
                soldier_bot_anim_blend(moby, 4, 0, 8);
                p = map_path_table[pvars->i[0x390/4]];
                sp90[0] = p->pt[0];
                d = soldier_bot_distance_to_point(moby, sp90);
                spA0 = *(u128_t *)((u8 *)p + p->n * 16);
                c = f_lt(soldier_bot_distance_to_point(moby, &spA0), d);
                if (c) {
                    walker_set_path(moby, p, 0, p->n - 1);
                } else {
                    walker_set_path(moby, p, p->n - 1, 0);
                }
            } else if (pvars->i[0x3FC/4] != 0) {
                fe_func_003C3A10(moby, 0x13, 0, 0);
                fe_func_003C3A10(pvars->mp[0x3EC/4], 2, 0, 0);
                pvars->i[0xA8/4] |= 0x404;
            } else if (moby->b[0x95] == 1) {
                soldier_bot_anim_blend(moby, 0, 0, 8);
            } else {
                soldier_bot_anim_blend(moby, 2, 0, 8);
            }
        }
        if (pvars->i[0x390/4] != -1) {
            s32 r;
            if (pvars->h[0x3DA/2] != 0) {
                r = map_path_start_by_index(moby, pvars->i[0x390/4]);
            } else {
                r = walker_follow_path_by_index(moby, pvars->i[0x390/4]);
            }
            if (r != 0) {
                moby_set_state(moby, 1, -1);
            }
        } else if (fe_func_00382468(0xFA) == 0) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            if (soldier_bot_l20_in_thruster_anim(moby) != 0) {
                if (moby->b[0x95] == 1) {
                    fe_func_003C3A10(pvars->mp[0x3EC/4], 1, 0, 8);
                } else {
                    fe_func_003C3A10(pvars->mp[0x3EC/4], 3, 0, 8);
                }
            } else if (moby->b[0x95] == 1) {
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
        if (frame_counter >= 3) {
            Mo *t = &moby_array[pvars->i[0x3A4/4]];
            f32 *hp = (f32 *)fe_func_00382348(t);
            if ((t == 0) || (t->b[0x20] == 0xFE) || (t->b[0x20] == 0xFD) || ((hp != 0) && (*hp <= 0.0f))) {
                pvars->q[0x350/16] = moby_array_d[pvars->i[0x3A4/4]].q[1];
                if (fe_func_0038CAD0(pvars->b + 0x3C4) != 0) {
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
        if ((frame_counter >= 3) && (moby_group_count(pvars->i[0x3A8/4], -1, 1) == 0)) {
            if (fe_func_0038CAD0(pvars->b + 0x3C4) != 0) {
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
        if (moby_state_entered(moby) != 0) {
            pvars->i[0x3E4/4] = 0;
        }
        if (frame_counter >= 3) {
            if (pvars->i[0x3E4/4] == 0) {
                if (pvars->i[0x39C/4] > 0) {
                    s16 *l;
                    pvars->i[0x3E4/4] = 1;
                    l = moby_groups[moby->b[0x21]];
                    if ((l != 0) && (moby->b[0x21] < moby_group_total)) {
                        s16 *q = l;
                        do {
                            moby_array[*q & 0x7FFF].pv[0x68/4]->i[0x39C/4]--;
                        } while (*q++ >= 0);
                    }
                }
                if (pvars->i[0x3E4/4] == 0) {
                    break;
                }
            }
            if (fe_func_0038CAD0(pvars->b + 0x3C4) != 0) {
                pvars->i[0x3A0/4] = 0;
                moby_set_state(moby, 1, 0);
                teleport_fade_start(moby, moby->b + 0x10, moby->b + 0xF0, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                teleport_fade_start(pvars->mp[0x3EC/4], pvars->mp[0x3EC/4]->b + 0x10, pvars->mp[0x3EC/4]->b + 0xF0, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                pvars->mp[0x3EC/4]->uh[0x34/2] |= 2;
                pvars->mp[0x3EC/4]->uh[0x34/2] |= 4;
            }
        }
        break;
    case 8:
        if (moby_state_entered(moby) != 0) {
            pvars->f[0x1B8/4] = 2.0f;
            pvars->f[0x1BC/4] = 2.0f;
        }
        if (pvars->f[0x3B0/4] < 1.0f) {
            pvars->f[0x3B0/4] += soldier_bot_l20_launch_grow_step;
            if (pvars->f[0x3B0/4] > 1.0f) {
                pvars->f[0x3B0/4] = 1.0f;
            }
            moby->f[0x2C/4] = ((Mo *)moby->p[0x24/4])->f[0x24/4] * pvars->f[0x3B0/4];
            pvars->mp[0x3EC/4]->f[0x2C/4] = ((Mo *)pvars->mp[0x3EC/4]->p[0x24/4])->f[0x24/4] * pvars->f[0x3B0/4];
        }
        if (pvars->mp[0x3F0/4] != 0) {
            pvars->mp[0x3F0/4]->i[0x98/4] = 0;
        }
        if (walker_jump_step(moby, soldier_bot_l20_jump_takeoff_frame, soldier_bot_l20_jump_apex_frame, soldier_bot_l20_jump_land_frame) != 0) {
            moby->f[0x48/4] = 1.0f;
            pvars->mp[0x3EC/4]->f[0x48/4] = 1.0f;
            walker_step_in_place(moby);
            pvars->f[0x1BC/4] = 0.3f;
            pvars->i[0x1B8/4] = 0;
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
            pvars->mp[0x3F0/4]->i[0x98/4] = ((Mo *)pvars->mp[0x3F0/4]->p[0x24/4])->i[0x10/4];
        }
        break;
    case 9:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, soldier_bot_l20_patrol_accel * 0.00040000002f, soldier_bot_l20_patrol_speed * 0.020000001f,
                              soldier_bot_l20_patrol_turn_accel * 0.017453292f * 0.00040000002f, soldier_bot_l20_patrol_turn_speed * 0.017453292f * 0.020000001f);
        }
        {
        if (fe_func_0038CF38(moby->b + 0x10, pvars->b + 0x360) > 0.5f) {
            walker_step_facing_point(moby, pvars->b + 0x360);
        } else {
            walker_step(moby, pvars->b + 0x360, pvars->f[0x3B4/4]);
        }
        if (pvars->h[0x234/2] == 1) {
            moby_set_state(moby, 0xA, 2);
        } else if (fe_func_0038CF38(moby->b + 0x10, pvars->b + 0x360) <= pvars->f[0xA4/4]) {
            if (pvars->f[0xA0/4] < fabs_asm(fe_func_0038DBA0(moby->f[0xF8/4], pvars->f[0x3B4/4]))) {
                walker_turn_towards(moby, pvars->f[0x3B4/4]);
            } else {
                walker_set_params(moby, soldier_bot_l20_combat_accel * 0.00040000002f, soldier_bot_l20_combat_speed * 0.020000001f,
                                  soldier_bot_l20_combat_turn_accel * 0.017453292f * 0.00040000002f, soldier_bot_l20_combat_turn_speed * 0.017453292f * 0.020000001f);
                moby_set_state(moby, 1, 0);
                soldier_bot_anim_blend(moby, 0, 0, 8);
            }
        }
        }
        break;
    case 10:
        if (moby_state_entered(moby) != 0) {
            f32 a;
            moby->b[0xBE] &= 0xFE;
            soldier_bot_l20_alert_group(moby);
            if (pvars->h[0x3F4/2] != 0) {
                walker_set_params(moby, soldier_bot_l20_patrol_accel * 0.00040000002f, soldier_bot_l20_patrol_speed * 0.020000001f,
                                  soldier_bot_l20_patrol_turn_accel * 0.017453292f * 0.00040000002f, soldier_bot_l20_patrol_turn_speed * 0.017453292f * 0.020000001f);
            } else if (soldier_bot_l20_in_thruster_anim(moby) != 0) {
                walker_set_params(moby, soldier_bot_l20_flight_accel * 0.00040000002f, soldier_bot_l20_flight_speed * 0.020000001f,
                                  soldier_bot_l20_flight_turn_accel * 0.017453292f * 0.00040000002f, soldier_bot_l20_flight_turn_speed * 0.017453292f * 0.020000001f);
            } else {
                walker_set_params(moby, soldier_bot_l20_combat_accel * 0.00040000002f, soldier_bot_l20_combat_speed * 0.020000001f,
                                  soldier_bot_l20_combat_turn_accel * 0.017453292f * 0.00040000002f, soldier_bot_l20_combat_turn_speed * 0.017453292f * 0.020000001f);
            }
            pvars->i[0x3E4/4] = 0;
            a = fe_func_003824E0(5.0f, 10.0f) * 0.017453292f;
            if (fe_func_00382468(2) != 0) {
                a = -a;
            }
            pvars->f[0x3E8/4] = a;
        }
        switch (pvars->u[0x3E0/4]) {
        case 0:
            {
            if (moby_state_entered(moby) != 0) {
                soldier_bot_l20_start_idle_anim(moby);
                nav_goal_set_moby(moby, pvars->mp[0x230/4], pvars->b + 0x250);
            }
            if (pvars->mp[0x230/4] != pvars->mp[0x2A0/4]) {
                nav_goal_set_moby(moby, pvars->mp[0x230/4], pvars->b + 0x250);
            }
            nav_goal_update(moby, pvars->b + 0x250, 0, 0);
            walker_step_weaving(moby, pvars->b + 0x250, pvars->f[0x3E8/4]);
            if (soldier_bot_l20_target_ahead(moby) != 0) {
                if ((moby->uh[0x96/2] >= 0x33) && ((moby->uh[0x96/2] >= 0x65) || (fe_func_00382468(0x32) == 0)) && (soldier_bot_path_clear_high(moby) != 0)) {
                    if (soldier_bot_l20_no_ally_in_line_of_fire(moby) != 0) {
                        moby_set_state(moby, 0xB, -1);
                    }
                }
            }
            }
            break;
        case 1:
            if (moby_state_entered(moby) != 0) {
                soldier_bot_l20_start_idle_anim(moby);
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
            sp90[0] = pvars->q[0x350/16];
            if (soldier_bot_distance_to_point(moby, sp90) < 0.75f) {
                if ((soldier_bot_l20_in_thruster_anim(moby) == 0) && (soldier_bot_path_clear_low(moby) == 0)) {
                    moby_set_state(moby, 0xD, -1);
                } else {
                    moby_set_state(moby, 0xB, -1);
                }
                moby->i[0x48/4] = 0;
                pvars->mp[0x3EC/4]->i[0x48/4] = 0;
                pvars->i[0x3DC/4] = 0;
            } else {
                if (moby_state_entered(moby) != 0) {
                    soldier_bot_l20_start_idle_anim(moby);
                    if (pvars->h[0x3DA/2] == 0) {
                        spA0 = pvars->q[0x350/16];
                        nav_goal_set_point(moby, &spA0, pvars->b + 0x250);
                    }
                }
                if (pvars->h[0x3DA/2] != 0) {
                    walker_frame_move_to(moby, pvars->b + 0x350);
                } else {
                    u8 *r = pvars->b + 0x250;
                    nav_goal_update(moby, r, 0, 0);
                    walker_step_facing_point(moby, r);
                }
            }
            break;
        case 5:
            sp90[0] = pvars->q[0x350/16];
            if (soldier_bot_distance_to_point(moby, sp90) < 0.75f) {
                pvars->i[0x388/4] = -1;
                soldier_bot_l20_pick_mode(moby);
                moby_set_state(moby, 0xA, 2);
            } else {
                if (moby_state_entered(moby) != 0) {
                    soldier_bot_l20_start_idle_anim(moby);
                    if (pvars->h[0x3DA/2] == 0) {
                        spA0 = pvars->q[0x350/16];
                        nav_goal_set_point(moby, &spA0, pvars->b + 0x250);
                    }
                }
                if (pvars->h[0x3DA/2] != 0) {
                    walker_frame_move_to(moby, pvars->b + 0x350);
                } else {
                    u8 *r = pvars->b + 0x250;
                    nav_goal_update(moby, r, 0, 0);
                    walker_step_facing_point(moby, r);
                }
            }
            break;
        case 3:
            if (moby_state_entered(moby) != 0) {
                Path *p;
                soldier_bot_l20_start_idle_anim(moby);
                p = map_path_table[pvars->i[0x380/4]];
                if (pvars->h[0x3F6/2] != 0) {
                    f32 d;
                    u8 c;
                    sp90[0] = p->pt[0];
                    d = soldier_bot_distance_to_point(moby, sp90);
                    spA0 = *(u128_t *)((u8 *)p + p->n * 16);
                    c = f_lt(soldier_bot_distance_to_point(moby, &spA0), d);
                    if (c) {
                        walker_set_path(moby, map_path_table[pvars->i[0x380/4]], 0, p->n - 1);
                    } else {
                        walker_set_path(moby, map_path_table[pvars->i[0x380/4]], p->n - 1, 0);
                    }
                    pvars->h[0x3F6/2] = 0;
                }
            }
            {
            s32 r;
            if (pvars->h[0x3DA/2] != 0) {
                r = map_path_start_by_index(moby, pvars->i[0x380/4]);
            } else {
                r = walker_follow_path_by_index(moby, pvars->i[0x380/4]);
            }
            if (r != 0) {
                pvars->i[0x3DC/4] = 0;
                pvars->h[0x3F6/2] = 1;
                if (soldier_bot_path_clear_high(moby) != 0) {
                    if ((soldier_bot_l20_in_thruster_anim(moby) == 0) && (soldier_bot_path_clear_low(moby) == 0)) {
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
            if (moby_state_entered(moby) != 0) {
                Path *p;
                if (pvars->i[0x3F8/4] != 0) {
                    if ((soldier_bot_l20_in_thruster_anim(moby) == 0) && (pvars->i[0x3FC/4] == 0)) {
                        moby_set_state(moby, 0x11, -1);
                    }
                } else {
                    soldier_bot_l20_start_idle_anim(moby);
                }
                p = map_path_table[pvars->i[0x384/4]];
                if (soldier_bot_l20_in_thruster_anim(moby) != 0) {
                    walker_set_params(moby, soldier_bot_l20_flight_accel * 0.00040000002f, pvars->f[0x3BC/4] * 0.020000001f,
                                      soldier_bot_l20_flight_turn_accel * 0.017453292f * 0.00040000002f, soldier_bot_l20_flight_turn_speed * 0.017453292f * 0.020000001f);
                }
                if (pvars->h[0x3F6/2] != 0) {
                    f32 d;
                    u8 c;
                    sp90[0] = p->pt[0];
                    d = soldier_bot_distance_to_point(moby, sp90);
                    spA0 = *(u128_t *)((u8 *)p + p->n * 16);
                    c = f_lt(soldier_bot_distance_to_point(moby, &spA0), d);
                    if (c) {
                        walker_set_path(moby, map_path_table[pvars->i[0x384/4]], 0, p->n - 1);
                    } else {
                        walker_set_path(moby, map_path_table[pvars->i[0x384/4]], p->n - 1, 0);
                    }
                    pvars->h[0x3F6/2] = 0;
                }
            }
            {
            s32 r;
            if (pvars->h[0x3DA/2] != 0) {
                r = map_path_start_by_index(moby, pvars->i[0x384/4]);
            } else {
                r = walker_follow_path_by_index(moby, pvars->i[0x384/4]);
            }
            if (r != 0) {
                pvars->h[0x3F6/2] = 1;
                pvars->i[0x384/4] = -1;
                soldier_bot_l20_pick_mode(moby);
                moby_set_state(moby, 0xA, 2);
                if ((pvars->i[0x3F8/4] != 0) && (pvars->i[0x3FC/4] == 0)) {
                    moby_set_state(moby, 0x12, -1);
                }
            }
            }
            break;
        case 6:
            {
            s32 ok = moby_state_entered(moby);
            if (ok != 0) {
                soldier_bot_l20_start_idle_anim(moby);
                if (pvars->i[0x38C/4] != -1) {
                    if ((((ShapeGroupTable *)shape_group_table)->e[pvars->i[0x38C/4]].cnt != 0) && (pvars->h[0x3F6/2] != 0)) {
                        s32 k;
                        pvars->h[0x3F6/2] = 0;
                        *(u128_t *)(pvars->b + 0x350) = *(u128_t *)((u8 *)cuboid_table + (**(s32 **)(shape_group_table + pvars->i[0x38C/4] * 0x30 + 0x40) << 7) + 0x30);
                        for (k = 0; k < ((ShapeGroupTable *)shape_group_table)->e[pvars->i[0x38C/4]].cnt; k++) {
                            Spot *s = &cuboid_table[(*(s32 **)(shape_group_table + pvars->i[0x38C/4] * 0x30 + 0x40))[k]];
                            f32 d;
                            u8 c;
                            sp90[0] = s->pos;
                            spA0 = pvars->q[0x220/16];
                            d = soldier_bot_point_distance(moby, sp90, &spA0);
                            spB0 = pvars->q[0x350/16];
                            spC0 = *(u128_t *)(pvars->b + 0x220);
                            {
                            s32 r = (soldier_bot_point_distance(moby, &spB0, &spC0) < d) || (spD0 = pvars->q[0x350/16], soldier_bot_distance_to_point(moby, &spD0) < 2.0f);
                            c = r;
                            }
                            if (c) {
                                spE0 = s->pos;
                                if (soldier_bot_distance_to_point(moby, &spE0) > 2.0f) {
                                    pvars->q[0x350/16] = s->pos;
                                }
                            }
                        }
                    }
                }
            }
            if (soldier_bot_l20_in_thruster_anim(moby) != 0) {
                if (fe_func_0038CF00(moby->b + 0x10, pvars->b + 0x350) < 1.0f) {
                    pvars->h[0x3F6/2] = 1;
                    if (soldier_bot_path_clear_high(moby) != 0) {
                        moby_set_state(moby, 0xB, -1);
                    } else {
                        moby_set_state(moby, 0xA, -1);
                    }
                } else {
                    walker_step_facing_point(moby, pvars->b + 0x350);
                }
            } else if (fe_func_0038CF38(moby->b + 0x10, pvars->b + 0x350) < 1.0f) {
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
            }
            break;
        }
        if (pvars->i[0x394/4] != 0) {
            if (pvars->i[0x3FC/4] != 0) {
                sp90[0] = pvars->q[0x220/16];
                soldier_bot_face_point(moby, sp90);
            }
            if (pvars->i[0x394/4] != 0) {
                if ((pvars->mp[0x3EC/4]->b[0x60] & 2) && (pvars->i[0x3E4/4] == 0) && (soldier_bot_l20_target_ahead(moby) != 0)) {
                    if ((((moby->b[0xBC] == 0) && (soldier_bot_l20_no_ally_in_line_of_fire(moby) != 0)) || (pvars->b[0x5F] != 0)) && (soldier_bot_path_clear_high(moby) != 0)) {
                        if ((moby->b[0x21] < moby_group_total) && (moby_groups[moby->b[0x21]] != 0)) {
                            alert_group_e81e0(moby->b[0x21], 1);
                            moby->b[0xBC] = 0;
                        }
                        fe_func_003C3A10(pvars->mp[0x3EC/4], 7, 0, 8);
                        pvars->mp[0x3EC/4]->f[0x48/4] = soldier_bot_l20_moving_fire_anim_speed;
                        pvars->i[0x3E4/4] = 1;
                        pvars->i[0x3DC/4] = 0;
                    }
                } else if ((pvars->i[0x3E4/4] == 1) && (pvars->mp[0x3EC/4]->b[0x60] & 2)) {
                    fe_func_003C3A10(pvars->mp[0x3EC/4], 8, 0, 0);
                    pvars->mp[0x3EC/4]->f[0x48/4] = soldier_bot_l20_moving_fire_anim_speed;
                    pvars->i[0x3E4/4] = 2;
                    soldier_bot_l20_fire(moby);
                } else if ((pvars->i[0x3E4/4] == 2) && (pvars->mp[0x3EC/4]->b[0x60] & 2)) {
                    if (++pvars->i[0x3DC/4] >= 3) {
                        fe_func_003C3A10(pvars->mp[0x3EC/4], 0xA, 0, 0);
                        pvars->mp[0x3EC/4]->f[0x48/4] = soldier_bot_l20_moving_fire_anim_speed;
                        pvars->i[0x3E4/4] = 3;
                    } else {
                        soldier_bot_l20_fire(moby);
                    }
                } else if ((pvars->i[0x3E4/4] == 3) && (pvars->mp[0x3EC/4]->b[0x60] & 2)) {
                    if (soldier_bot_l20_in_thruster_anim(moby) != 0) {
                        fe_func_003C3A10(pvars->mp[0x3EC/4], 2, 0, 0);
                    } else if (pvars->h[0x3F4/2] != 0) {
                        fe_func_003C3A10(pvars->mp[0x3EC/4], 5, 0, 0);
                    } else {
                        fe_func_003C3A10(pvars->mp[0x3EC/4], 6, 0, 0);
                    }
                    pvars->i[0x3E4/4] = 0;
                    pvars->mp[0x3EC/4]->f[0x48/4] = 1.0f;
                    if ((moby->b[0x21] < moby_group_total_d) && (moby_groups[moby->b[0x21]] != 0)) {
                        alert_group_e81e0(moby->b[0x21], 0);
                    }
                }
            }
        }
        if ((soldier_bot_l20_in_thruster_anim(moby) == 0) && (fe_func_0038CF38(moby->b + 0x10, pvars->mp[0x230/4]->b + 0x10) < soldier_bot_l20_melee_start_distance)) {
            moby_set_state(moby, 0x10, -1);
        }
        break;
    case 11:
        if (moby_state_entered(moby) != 0) {
            if (soldier_bot_l20_in_thruster_anim(moby) != 0) {
                fe_func_003C3A10(pvars->mp[0x3EC/4], 7, 0, 8);
                pvars->mp[0x3EC/4]->f[0x48/4] = soldier_bot_l20_ready_anim_speed;
            } else if (((fe_func_0038CF38(moby->b + 0x10, pvars->mp[0x230/4]->b + 0x10) < soldier_bot_l20_low_shot_distance) || (fe_func_00382468(2) != 0)) && (soldier_bot_path_clear_low(moby) != 0)) {
                if (func_L05_00355AE8(moby) == 0) {
                    soldier_bot_anim_blend(moby, 0xB, 0, 8);
                } else {
                    fe_func_003C3A10(pvars->mp[0x3EC/4], 7, 0, 8);
                    fe_func_003C3A10(moby, 0xC, 0, 8);
                    moby->f[0x48/4] = soldier_bot_l20_ready_anim_speed;
                    pvars->mp[0x3EC/4]->f[0x48/4] = soldier_bot_l20_ready_anim_speed;
                }
            } else {
                soldier_bot_anim_blend(moby, 7, 0, 8);
                moby->f[0x48/4] = soldier_bot_l20_ready_anim_speed;
                pvars->mp[0x3EC/4]->f[0x48/4] = soldier_bot_l20_ready_anim_speed;
            }
        }
        {
        f32 lim = 0.0f;
        if (soldier_bot_l20_in_thruster_anim(moby) == 0) {
            lim = soldier_bot_l20_aim_tolerance_degrees * 0.017453292f;
        }
        if (lim < fe_func_0038DBA0(moby->f[0xF8/4], fe_func_0038D160(pvars->f[0x220/4] - moby->f[0x10/4], pvars->f[0x224/4] - moby->f[0x14/4]))) {
            sp90[0] = pvars->q[0x220/16];
            soldier_bot_face_point(moby, sp90);
        } else {
            soldier_bot_l20_walker_move(moby);
        }
        }
        if (pvars->mp[0x3EC/4]->b[0x60] & 2) {
            moby_set_state(moby, 0xC, -1);
            if (soldier_bot_l20_in_thruster_anim(moby) == 0) {
                moby->i[0x48/4] = 0;
            }
            pvars->mp[0x3EC/4]->i[0x48/4] = 0;
        }
        break;
    case 12:
        if (moby_state_entered(moby) != 0) {
            if (soldier_bot_l20_in_thruster_anim(moby) != 0) {
                fe_func_003C3A10(pvars->mp[0x3EC/4], 8, 0, 0);
            } else if (func_L05_00355AE8(moby) != 0) {
                soldier_bot_anim_blend(moby, 0xC, 0, 0);
            } else {
                soldier_bot_anim_blend(moby, 8, 0, 0);
            }
            moby->f[0x48/4] = 1.0f;
            pvars->mp[0x3EC/4]->f[0x48/4] = 1.0f;
        }
        {
        f32 lim = 0.0f;
        if (soldier_bot_l20_in_thruster_anim(moby) == 0) {
            lim = soldier_bot_l20_aim_tolerance_degrees * 0.017453292f;
        }
        if (lim < fe_func_0038DBA0(moby->f[0xF8/4], fe_func_0038D160(pvars->f[0x220/4] - moby->f[0x10/4], pvars->f[0x224/4] - moby->f[0x14/4]))) {
            sp90[0] = pvars->q[0x220/16];
            soldier_bot_face_point(moby, sp90);
        } else {
            soldier_bot_l20_walker_move(moby);
        }
        }
        if (((soldier_bot_l20_fire_delay * 5 + 2) / 6 < moby->uh[0x96/2]) && ((pvars->b[0x5F] != 0) || ((moby->b[0xBC] == 0) && (soldier_bot_l20_no_ally_in_line_of_fire(moby) != 0)))) {
            moby_set_state(moby, 0xE, -1);
            if ((moby->b[0x21] < moby_group_total_d) && (moby_groups[moby->b[0x21]] != 0)) {
                alert_group_e81e0(moby->b[0x21], 1);
                moby->b[0xBC] = 0;
            }
        } else if (((soldier_bot_l20_ready_timeout * 5 + 2) / 6 < moby->uh[0x96/2]) || (soldier_bot_l20_target_ahead(moby) == 0)) {
            moby_set_state(moby, 0xA, 2);
            if (moby->b[0xBC] == 0) {
                if ((moby->b[0x21] < moby_group_total) && (moby_groups[moby->b[0x21]] != 0)) {
                    alert_group_e81e0(moby->b[0x21], 0);
                }
            }
        } else if ((soldier_bot_l20_in_thruster_anim(moby) == 0) && (fe_func_0038CF38(moby->b + 0x10, pvars->mp[0x230/4]->b + 0x10) < soldier_bot_l20_melee_start_distance)) {
            moby_set_state(moby, 0xA, -1);
            moby_set_state(moby, 0x10, -1);
        }
        break;
    case 13:
        if (moby_state_entered(moby) != 0) {
            if (func_L05_00355AE8(moby) == 0) {
                pvars->i[0x3E4/4] = 0;
                fe_func_003C3A10(moby, 0xB, 0, 8);
                fe_func_003C3A10(pvars->mp[0x3EC/4], 2, 0, 8);
            } else {
                pvars->i[0x3E4/4] = 1;
                fe_func_003C3A10(moby, 0xC, 0, 8);
                fe_func_003C3A10(pvars->mp[0x3EC/4], 2, 0, 8);
            }
        }
        if (fe_func_0038DBA0(moby->f[0xF8/4], fe_func_0038D160(pvars->f[0x220/4] - moby->f[0x10/4], pvars->f[0x224/4] - moby->f[0x14/4])) > soldier_bot_l20_aim_tolerance_degrees * 0.017453292f) {
            sp90[0] = pvars->q[0x220/16];
            soldier_bot_face_point(moby, sp90);
        } else {
            soldier_bot_l20_walker_move(moby);
        }
        if ((pvars->i[0x3E4/4] == 0) && (moby->b[0x60] & 2)) {
            pvars->i[0x3E4/4] = 1;
            fe_func_003C3A10(moby, 0xC, 0, 8);
            fe_func_003C3A10(pvars->mp[0x3EC/4], 2, 0, 8);
        } else if ((pvars->i[0x3E4/4] == 1) && (moby->uh[0x96/2] >= 0x65)) {
            if ((pvars->b[0x5F] != 0) || ((moby->b[0xBC] == 0) && (soldier_bot_l20_no_ally_in_line_of_fire(moby) != 0))) {
                if ((moby->b[0x21] < moby_group_total_d) && (moby_groups[moby->b[0x21]] != 0)) {
                    alert_group_e81e0(moby->b[0x21], 1);
                    moby->b[0xBC] = 0;
                }
                if ((soldier_bot_path_clear_low(moby) != 0) && ((fe_func_0038CF38(moby->b + 0x10, pvars->mp[0x230/4]->b + 0x10) < soldier_bot_l20_low_shot_distance) || (fe_func_00382468(3) == 0))) {
                    fe_func_003C3A10(moby, 0xC, 0, 8);
                    fe_func_003C3A10(pvars->mp[0x3EC/4], 7, 0, 8);
                    pvars->i[0x3E4/4] = 3;
                } else {
                    fe_func_003C3A10(moby, 0xE, 0, 8);
                    fe_func_003C3A10(pvars->mp[0x3EC/4], 7, 0, 8);
                    pvars->i[0x3E4/4] = 3;
                }
            }
        } else if ((pvars->i[0x3E4/4] == 2) && (moby->b[0x60] & 2)) {
            soldier_bot_anim_blend(moby, 8, 0, 8);
            pvars->i[0x3E4/4] = 3;
            moby->f[0x48/4] = soldier_bot_l20_ready_anim_speed;
            pvars->mp[0x3EC/4]->f[0x48/4] = soldier_bot_l20_ready_anim_speed;
        } else if ((pvars->i[0x3E4/4] == 3) && ((moby->b[0x60] & 2) || (pvars->mp[0x3EC/4]->b[0x60] & 2))) {
            moby_set_state(moby, 0xC, -1);
            moby->i[0x48/4] = 0;
            pvars->mp[0x3EC/4]->i[0x48/4] = 0;
        }
        break;
    case 14:
        if (moby_state_entered(moby) != 0) {
            pvars->h[0x3D8/2] = 0;
            pvars->i[0x3DC/4]++;
            soldier_bot_l20_fire(moby);
            if (soldier_bot_l20_in_thruster_anim(moby) == 0) {
                fe_func_003C3A10(pvars->mp[0x3EC/4], 0xC, 0, 2);
                if (func_L05_00355AE8(moby) != 0) {
                    if (moby->b[0x43] != 0xD) {
                        fe_func_003C3A10(moby, 0xD, 0, 2);
                    }
                } else if ((moby->b[0x42] == 7) && (moby->b[0x43] != 9)) {
                    fe_func_003C3A10(moby, 9, 0, 2);
                }
            }
            pvars->mp[0x3EC/4]->f[0x48/4] = soldier_bot_l20_repeat_fire_anim_speed;
            moby->f[0x48/4] = soldier_bot_l20_repeat_fire_anim_speed;
        }
        soldier_bot_l20_walker_move(moby);
        if (pvars->mp[0x3EC/4]->b[0x60] & 2) {
            s32 go = 0;
            if ((soldier_bot_l20_no_ally_in_line_of_fire(moby) != 0) && (((func_L05_00355AE8(moby) != 0) && (soldier_bot_path_clear_low(moby) != 0)) || (soldier_bot_path_clear_high(moby) != 0))) {
                go = 1;
            }
            if ((pvars->i[0x3DC/4] < 0xA) && (go != 0)) {
                moby_set_state(moby, 0xE, -1);
            } else {
                pvars->i[0x3DC/4] = 0;
                pvars->h[0x3D8/2] = 0;
                moby_set_state(moby, 0xF, -1);
            }
        }
        break;
    case 15:
        if (moby_state_entered(moby) != 0) {
            if (moby->b[0xBC] == 0) {
                if ((moby->b[0x21] < moby_group_total_d) && (moby_groups[moby->b[0x21]] != 0)) {
                    alert_group_e81e0(moby->b[0x21], 0);
                }
            }
            if ((u32)(pvars->i[0x3E0/4] - 4) < 2) {
                if (soldier_bot_l20_in_thruster_anim(moby) != 0) {
                    moby_set_state(moby, 0xC, -1);
                } else {
                    if (func_L05_00355AE8(moby) != 0) {
                        moby_set_state(moby, 0xC, -1);
                    } else if (soldier_bot_path_clear_low(moby) == 0) {
                        moby_set_state(moby, 0xD, -1);
                    } else {
                        moby_set_state(moby, 0xC, -1);
                    }
                    break;
                }
            } else if (soldier_bot_l20_in_thruster_anim(moby) != 0) {
                fe_func_003C3A10(pvars->mp[0x3EC/4], 0xE, 0, 8);
            } else if (func_L05_00355AE8(moby) != 0) {
                soldier_bot_anim_blend(moby, 0xE, 0, 8);
            } else {
                soldier_bot_anim_blend(moby, 0xA, 0, 8);
            }
        }
        soldier_bot_l20_walker_move(moby);
        if (pvars->mp[0x3EC/4]->b[0x60] & 2) {
            moby_set_state(moby, 0xA, 2);
            moby->i[0x48/4] = 0;
            pvars->mp[0x3EC/4]->i[0x48/4] = 0;
        }
        break;
    case 16:
        if (moby_state_entered(moby) != 0) {
            nav_goal_set_moby(moby, pvars->mp[0x230/4], pvars->b + 0x250);
            if (func_L05_00355AE8(moby) == 0) {
                if (fe_func_0038CF38(moby->b + 0x10, pvars->b + 0x220) <= soldier_bot_l20_melee_reach) {
                    pvars->i[0x3E4/4] = 2;
                    if ((moby->b[0x42] != 0xF) && (moby->b[0x43] != 0xF)) {
                        soldier_bot_anim_blend(moby, 0xF, 0, 8);
                    }
                    moby->f[0x48/4] = soldier_bot_l20_melee_anim_speed;
                    pvars->mp[0x3EC/4]->f[0x48/4] = soldier_bot_l20_melee_anim_speed;
                } else {
                    pvars->i[0x3E4/4] = 1;
                    fe_func_003C3A10(moby, 6, 0, 8);
                }
            } else {
                pvars->i[0x3E4/4] = 0;
                fe_func_003C3A10(moby, 0xE, 0, 8);
            }
        }
        if (pvars->i[0x3E4/4] == 0) {
            u8 c;
            sp90[0] = pvars->q[0x220/16];
            soldier_bot_face_point(moby, sp90);
            if (moby->b[0x60] & 2) {
                sp90[0] = pvars->q[0x220/16];
                c = f_le(soldier_bot_distance_to_point(moby, sp90), soldier_bot_l20_melee_reach);
                if (!c) {
                    pvars->i[0x3E4/4] = 1;
                    fe_func_003C3A10(moby, 6, 0, 0);
                } else {
                    pvars->i[0x3E4/4] = 2;
                    soldier_bot_anim_blend(moby, 0xF, 0, 0);
                    moby->f[0x48/4] = soldier_bot_l20_melee_anim_speed;
                    pvars->mp[0x3EC/4]->f[0x48/4] = soldier_bot_l20_melee_anim_speed;
                }
            }
        } else if (pvars->i[0x3E4/4] == 1) {
            u8 c;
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
            sp90[0] = pvars->q[0x220/16];
            c = f_le(soldier_bot_distance_to_point(moby, sp90), soldier_bot_l20_melee_reach);
            if (c) {
                pvars->i[0x3E4/4] = 2;
                soldier_bot_anim_blend(moby, 0xF, 0, 0);
                moby->f[0x48/4] = soldier_bot_l20_melee_anim_speed;
                pvars->mp[0x3EC/4]->f[0x48/4] = soldier_bot_l20_melee_anim_speed;
            }
        } else if (pvars->i[0x3E4/4] == 2) {
            f32 h = moby_anim_frame_number(moby);
            sp90[0] = pvars->q[0x220/16];
            soldier_bot_face_point(moby, sp90);
            if ((soldier_bot_l20_melee_hit_first_frame < h) && (h < soldier_bot_l20_melee_hit_last_frame)) {
                fe_func_003C2F58(pvars->mp[0x3EC/4], 0, sp90);
                fe_func_003C2F58(pvars->mp[0x3EC/4], 1, &spA0);
                segment_closest_point(&spB0, sp90, &spA0, pvars->b + 0x220);
                ball_damage_pushed(moby, soldier_bot_l20_melee_hit_radius, &spB0, 0x10001, (f32)pvars->b[0x45], soldier_bot_l20_melee_push, 0, 1, 0);
            }
            if (pvars->mp[0x3EC/4]->b[0x60] & 2) {
                moby_set_state(moby, moby->b[0x94], -1);
            }
        }
        break;
    case 17:
        if (moby_state_entered(moby) != 0) {
            fe_func_003C3A10(moby, 0x12, 0, 8);
            fe_func_003C3A10(pvars->mp[0x3EC/4], 2, 0, 8);
            pvars->i[0xA8/4] |= 0x404;
        }
        soldier_bot_l20_walker_move(moby);
        if (moby->b[0x60] & 2) {
            fe_func_003C3A10(moby, 0x13, 0, 8);
            moby_set_state(moby, moby->b[0x94], -1);
        }
        break;
    case 18:
        if (moby_state_entered(moby) != 0) {
            fe_func_003C3A10(pvars->mp[0x3EC/4], 2, 0, 8);
            pvars->i[0xA8/4] &= ~4;
            pvars->i[0xA8/4] &= ~0x400;
        }
        soldier_bot_l20_walker_move(moby);
        if ((moby->b[0x42] != 0x14) && (moby->b[0x43] != 0x14)) {
            if (moby->f[0x18/4] - pvars->f[0x100/4] < soldier_bot_l20_land_anim_height) {
                fe_func_003C3A10(moby, 0x14, 0, 8);
            }
        } else if (moby->b[0x60] & 2) {
            moby_set_state(moby, moby->b[0x94], -1);
            moby->i[0x48/4] = 0;
            pvars->mp[0x3EC/4]->i[0x48/4] = 0;
        }
        break;
    }
    soldier_bot_l20_frame_end(moby);
}
/* localdecomp:end func_L20_003FB6A8 */

/* localdecomp:start func_L20_003FDFE8 */
/* PAL port of the NTSC-U match src/us/levels/func_L20_003FBCF8.c */
extern s32 soldier_bot_l20_init(void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern s32 soldier_bot_l20_in_thruster_anim(void *);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern void get_moby_color(void *, s32 *, s32 *, s32 *);
extern void moby_set_colour(void *, s32, s32, s32);
extern void moby_bangles_break_by_health(void *, void *, void *);
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, f32, s32, s32, s32, s32, s32, s32, f32, f32, s32, s32);

/* Shared per-frame work for the two-moby enemy: first-update setup, keeping the partner on joint
   0, hit reaction, color and damage record sharing, infection, and roster entry and target
   search. Returns 1 when the moby should be removed, else 0. */
s32 soldier_bot_l20_update_common(Mo * moby) {
    u8 * self = moby;

    u8 *pvars = *(u8 **)(self + 0x68);
    u8 previous_state;
    s32 in_alt_anim;
    s32 red;
    s32 green;
    s32 blue;

    if (self[0x20] == 0) {
        if (soldier_bot_l20_init(self) != 0) {
            return 1;
        }
    }
    if (pvars[0x5E] != 0) {
        soldier_bot_l20_remove(self, 0);
        moby_remove(self);
        return 1;
    }
    if (*(u8 **)(pvars + 0x3EC) != 0) {
        moby_point_position(self, 0, *(u8 **)(pvars + 0x3EC) + 0x10);
        if ((*(unsigned long *)(self + 0x30) & 0x104100000000L) != 0x4100000000L || *(s32 *)(self + 0x98) != 0) {
            *(s32 *)(*(u8 **)(pvars + 0x3EC) + 0xF0) = 0;
            *(s32 *)(*(u8 **)(pvars + 0x3EC) + 0xF4) = 0;
            mat3_from_euler_vu0(*(u8 **)(pvars + 0x3EC) + 0xC0, *(u8 **)(pvars + 0x3EC) + 0xF0);
            matrix_multiply(*(u8 **)(pvars + 0x3EC) + 0xC0, self + 0xC0, *(u8 **)(pvars + 0x3EC) + 0xC0);
        }
    }
    if (pvars[0x3E] == 2) {
        soldier_bot_l20_remove(self, 0);
        return 1;
    }
    in_alt_anim = soldier_bot_l20_in_thruster_anim(self);
    previous_state = self[0x94];
    if (func_L01_00452FB0(self, pvars + 0x160, 0, 0, *(s16 *)(pvars + 0x3DA)) != 0) {
        if (self[0x94] == 2 || self[0x94] == 0x10 || self[0x94] == 0x11 || self[0x94] == 0x12) {
            self[0x94] = previous_state;
        }
        moby_anim_blend(self, self[0x43], 0, 2);
        moby_anim_blend(*(u8 **)(pvars + 0x3EC), (*(u8 **)(pvars + 0x3EC))[0x43], 0, 2);
        if (in_alt_anim != 0) {
            moby_anim_blend(self, self[0x43], 0, 0);
        }
        soldier_bot_l20_alert_group(self);
    }
    self[0xA8] = 0xFF;
    if (*(u8 **)(pvars + 0x3EC) != 0) {
        get_moby_color(self, &red, &green, &blue);
        moby_set_colour(*(u8 **)(pvars + 0x3EC), red, green, blue);
        moby_bangles_break_by_health(*(u8 **)(pvars + 0x3EC), *(u8 **)(*(u8 **)(pvars + 0x3EC) + 0x68) + 0x30, pvars + 0x30);
    }
    enemy_infection_update(self, pvars + 0x30, 0);
    if (pvars[0x5F] != 0) {
        *(s16 *)(pvars + 0x3F4) = 0;
        *(s32 *)(pvars + 0x3E0) = 1;
        *(s32 *)(pvars + 0x394) = 1;
        *(s32 *)(pvars + 0x398) = 0;
        if ((*(unsigned long *)(self + 0x30) & 0x104100000000L) != 0x4100000000L || *(s32 *)(self + 0x98) != 0) {
            if (0.0f < *(f32 *)(pvars + 0x30)) {
                enemy_roster_add(self, 5);
            }
        }
        if (self[0x95] == 0) {
            enemy_find_target(self, *(s32 *)(pvars + 0x370), *(f32 *)(pvars + 0x374), 0, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
        } else {
            enemy_find_target(self, *(s32 *)(pvars + 0x378), *(f32 *)(pvars + 0x37C), 0, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
        }
    } else {
        if ((*(unsigned long *)(self + 0x30) & 0x104100000000L) != 0x4100000000L || *(s32 *)(self + 0x98) != 0) {
            if (0.0f < *(f32 *)(pvars + 0x30)) {
                enemy_roster_add(self, 3);
            }
        }
        if (self[0x95] == 0) {
            enemy_find_target(self, *(s32 *)(pvars + 0x370), *(f32 *)(pvars + 0x374), 0, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 1);
        } else {
            enemy_find_target(self, *(s32 *)(pvars + 0x378), *(f32 *)(pvars + 0x37C), 0, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 1);
        }
    }
    return 0;
}
/* localdecomp:end func_L20_003FDFE8 */
