#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_24.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l24_001df51c.h"
#include "vu0.h"

/* localdecomp:start func_L24_00359528 */
typedef struct {
    s32 anim_index;
    f32 activate_range;
} MuseumExhibitPvars;
extern u8 hero_position[];
extern u8 *hero_pad;
extern f32 vec_distance_xy(void *, void *);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);

/* Update of a display exhibit: while the hero is within range it shows a prompt, and each press
   of triangle moves it to the next of its class's animations, wrapping at the end. */
void museum_exhibit_update(u8 *moby) {
    MuseumExhibitPvars *pvars = *(MuseumExhibitPvars **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        pvars->anim_index = 0;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (vec_distance_xy(hero_position, moby + 0x10) <= pvars->activate_range) {
            message_slot_show(0, 1, 0x16BE, 1, 0, 0, 0);
            if (*(u32 *)(hero_pad + 0x1A4) & 0x10) {
                pvars->anim_index++;
                if (pvars->anim_index >= *(u8 *)(*(u8 **)(moby + 0x24) + 0xC)) {
                    pvars->anim_index = 0;
                }
                moby_set_state(moby, 2, -1);
            }
        }
        break;
    case 2:
        if (moby[0x43] != pvars->anim_index) {
            moby_anim_blend(moby, pvars->anim_index, 0, 10);
        }
        moby_set_state(moby, 1, -1);
        break;
    }
}
/* localdecomp:end func_L24_00359528 */

/* localdecomp:start func_L24_00359650 */
typedef int Q_00359650 __attribute__((mode(TI)));
typedef struct { u8 pad0[0x160]; f32 x160; f32 x164; } S_00359650;
extern f32 hover_enemy_state3_jitter;
extern f32 hover_enemy_state3_arrive_distance;
extern f32 hover_enemy_state4_jitter;
extern f32 hover_enemy_state4_arrive_distance;
extern f32 hover_enemy_lunge_range;
extern f32 hover_enemy_lunge_distance;
extern f32 hover_enemy_tilt_limit_inverse;
extern s32 hover_enemy_recover_delay_max;
extern s32 hover_enemy_mode_delay_max;
extern s32 hover_enemy_calm_delay_min;
extern s32 hover_enemy_attack_delay_min;
extern s32 hover_enemy_charge_time;
__asm__(".extern D_L24_001DD5F0, 4");
__asm__(".extern D_L24_001DD5EC, 4");
__asm__(".extern D_L24_001DD60C, 4");
__asm__(".extern D_L24_001DD608, 4");
__asm__(".extern D_L24_001DD5BC, 4");
__asm__(".extern D_L24_001DD5D4, 4");
__asm__(".extern D_L24_001DD638, 4");
__asm__(".extern D_L24_001DD63C, 4");
__asm__(".extern D_L24_001DD640, 4");
__asm__(".extern D_L24_001DD644, 4");
__asm__(".extern D_L24_001DD648, 4");
__asm__(".extern D_L24_001DD64C, 4");
extern u8 D_L24_001D9A20[] __attribute__((section(".sdata")));
extern void hover_enemy_end_charge(void *, s32);
extern void hover_enemy_try_change_mode(void *);
extern void hover_enemy_common_update(u8 *);
extern s32 hover_enemy_can_see_target(u8 *);
extern s32 timer_tick_short(void *);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
extern s32 moby_substate_entered(void *);
extern s32 enemy_knockback_update(void *, void *);
extern void flying_enemy_report_killed(s32);
extern void death_list_add(void *, s32, s32);
extern s32 anim_frame_reached(void *, f32);
extern f32 moby_anim_frame_number(void *);
extern s32 mover_step(void *, void *, void *, f32);
extern void mover_stop_and_fall(void *, void *);
extern void hover_enemy_enter_mode(void *, s32);
extern s32 pick_random_reachable_point(void *);
extern s32 museum_enemy_set_state(void *, s32, s32);
extern void hover_enemy_steer_by_anim_frame(void *, s32);
extern s32 hover_enemy_charge_step(void *);
extern f32 vec3_dot(void *, void *);
extern f32 fast_asin(f32);
extern void start_four_frame_turn(void *, f32);
extern void vec_set_length(void *, void *, f32);

/* Per-frame behavior update of a hovering enemy: picks a new behavior as its timers and target
   sighting change, then runs the current state, covering wandering, aiming, a flying charge at
   the hero and recovery. */
void hover_enemy_update(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    S_00359650 *sv = (S_00359650 *)pvars;
    s32 mode;
    s32 r;
    f32 lunge[4] __attribute__((aligned(16)));
    f32 *lunge_dir;

    hover_enemy_common_update(moby);
    /* +0x95 is the current behavior, pvars +0x198 the one wanted next, and +0x20 the state
       within it. */
    mode = moby[0x95];
    switch (mode) {
    case 1:
        if (pvars[0x199] != 0 && pvars[0x198] != 2) {
            pvars[0x198] = 2;
            r = rand_int(0, hover_enemy_mode_delay_max);
            pvars[0x199] = 0;
            *(s16 *)(pvars + 0x194) = (r * 5 + 2) / 6;
        }
        if (hover_enemy_can_see_target(moby) != 0 && timer_tick_short(pvars + 0x222) != 0 && pvars[0x198] != 2) {
            pvars[0x198] = 2;
            r = rand_int(0, hover_enemy_mode_delay_max);
            *(s16 *)(pvars + 0x194) = (r * 5 + 2) / 6;
        }
        break;
    case 2:
        if (moby_substate_entered(moby) != 0) {
            pvars[0x198] = 1;
            r = rand_int(0, hover_enemy_mode_delay_max);
            *(s16 *)(pvars + 0x194) = ((hover_enemy_calm_delay_min + r) * 5 + 2) / 6;
        }
        if (hover_enemy_can_see_target(moby) != 0 && timer_tick_short(pvars + 0x226) != 0 && pvars[0x198] != 3) {
            pvars[0x198] = 3;
            r = rand_int(0, hover_enemy_mode_delay_max);
            *(s16 *)(pvars + 0x194) = (r * 5 + 2) / 6;
        }
        break;
    case 3:
        if (hover_enemy_can_see_target(moby) == 0 && pvars[0x198] != 2) {
            hover_enemy_end_charge(moby, 0);
            pvars[0x198] = 2;
            r = rand_int(0, hover_enemy_mode_delay_max);
            *(s16 *)(pvars + 0x194) = (r * 5 + 2) / 6;
        }
        break;
    case 4:
        if (moby_substate_entered(moby) != 0) {
            pvars[0x198] = mode;
        }
        r = enemy_knockback_update(moby, pvars + 0x70);
        if (r & 1) {
            flying_enemy_report_killed((s32)moby);
            death_list_add(moby, 0, 0);
            return;
        }
        if (r & 2) {
            if (*(s16 *)(pvars + 0x144) == 1 && hover_enemy_can_see_target(moby) != 0) {
                pvars[0x198] = 3;
            } else {
                pvars[0x198] = 2;
            }
            r = rand_int(0, hover_enemy_recover_delay_max);
            *(s16 *)(pvars + 0x194) = (r * 5 + 2) / 6;
        }
        break;
    }
    hover_enemy_try_change_mode(moby);
    switch (moby[0x20]) {
    case 1:
        if (anim_frame_reached(moby, 29.0f) != 0) {
            hover_enemy_enter_mode(moby, 1);
            return;
        }
        break;
    case 2:
        if (anim_frame_reached(moby, 89.0f) != 0) {
            hover_enemy_enter_mode(moby, 1);
            return;
        }
        break;
    case 3:
        if ((mover_step(pvars + 0x1C0, moby, pvars + 0x160, -9999999827968.0f) & 0xA) != 0) {
            *(Q_00359650 *)(pvars + 0x160) = *(Q_00359650 *)(pvars + 0x150);
            sv->x160 += rand_range(-hover_enemy_state3_jitter, hover_enemy_state3_jitter);
            sv->x164 += rand_range(-hover_enemy_state3_jitter, hover_enemy_state3_jitter);
        }
        if (vec_distance_xy(moby + 0x10, pvars + 0x160) < hover_enemy_state3_arrive_distance) {
            hover_enemy_enter_mode(moby, 1);
            return;
        }
        break;
    case 4:
        if ((mover_step(pvars + 0x1C0, moby, pvars + 0x160, -9999999827968.0f) & 0xA) != 0) {
            *(Q_00359650 *)(pvars + 0x160) = *(Q_00359650 *)(pvars + 0x150);
            sv->x160 += rand_range(-hover_enemy_state4_jitter, hover_enemy_state4_jitter);
            sv->x164 += rand_range(-hover_enemy_state4_jitter, hover_enemy_state4_jitter);
        }
        if (vec_distance_xy(moby + 0x10, pvars + 0x160) < hover_enemy_state4_arrive_distance) {
            hover_enemy_enter_mode(moby, 1);
            return;
        }
        break;
    case 5:
        if (anim_frame_reached(moby, 89.0f) != 0) {
            hover_enemy_enter_mode(moby, 2);
            return;
        }
        break;
    case 6:
        if (anim_frame_reached(moby, 23.0f) != 0) {
            mover_stop_and_fall(pvars + 0x1C0, moby);
            if (timer_tick_short(pvars + 0x196) == 0) {
                return;
            }
            if (rand_below(2) != 0) {
                if (pick_random_reachable_point(moby) == 0) {
                    museum_enemy_set_state(moby, 4, 2);
                    return;
                }
                r = rand_int(0, hover_enemy_mode_delay_max);
                *(s16 *)(pvars + 0x196) = ((hover_enemy_attack_delay_min + r) * 5 + 2) / 6;
                break;
            }
            hover_enemy_enter_mode(moby, 2);
            return;
        }
        hover_enemy_steer_by_anim_frame(moby, (s32)(pvars + 0x160));
        return;
    case 7:
        if (moby_anim_frame_number(moby) < 8.0f || 23.0f <= moby_anim_frame_number(moby)) {
            *(Q_00359650 *)(pvars + 0x160) = *(Q_00359650 *)(pvars + 0x130);
            if (vec_distance_xy(hero_position, moby + 0x10) < hover_enemy_lunge_range) {
                museum_enemy_set_state(moby, 8, 3);
            }
        }
        hover_enemy_steer_by_anim_frame(moby, (s32)(pvars + 0x160));
        return;
    case 8:
        if (anim_frame_reached(moby, 25.0f) != 0) {
            vec_sub_ba(lunge, hero_position, moby + 0x10);
            lunge[2] = 0.0f;
            vec_set_length(lunge, lunge, hover_enemy_lunge_distance);
            lunge_dir = (f32 *)(pvars + 0x1B0);
            lunge_dir[0] = lunge[0];
            lunge_dir[1] = lunge[1];
            lunge_dir[2] = lunge[2];
            vec_add_ab(pvars + 0x160, moby + 0x10, lunge);
            *(s16 *)(pvars + 0x196) = (hover_enemy_charge_time * 5 + 2) / 6;
            museum_enemy_set_state(moby, 9, 3);
        }
        mover_step(pvars + 0x1C0, moby, pvars + 0x130, -9999999827968.0f);
        return;
    case 9:
        if (timer_tick_short(pvars + 0x196) == 0) {
            f32 up_angle;
            f32 max_tilt;
            if (hover_enemy_charge_step(moby) != 0) {
                return;
            }
            up_angle = fast_asin(vec3_dot(moby + 0xE0, D_L24_001D9A20));
            max_tilt = 1.0f / hover_enemy_tilt_limit_inverse;
            if (1.5707964f - up_angle < max_tilt) {
                start_four_frame_turn(moby, 1.5707964f - up_angle);
                museum_enemy_set_state(moby, 0xB, 3);
                return;
            }
            start_four_frame_turn(moby, 1.5707964f - up_angle);
            museum_enemy_set_state(moby, 0xB, 3);
            qzero(pvars + 0x1C0);
            return;
        }
        start_four_frame_turn(moby, 1.5707964f - fast_asin(vec3_dot(moby + 0xE0, D_L24_001D9A20)));
        museum_enemy_set_state(moby, 0xB, 3);
        mover_stop_and_fall(pvars + 0x1C0, moby);
        return;
    case 10:
    case 11: {
        s32 winding_down = 0;
        if (*(s16 *)(pvars + 0x196) != 0) {
            winding_down = 1;
            if (moby[0x42] == moby[0x43]) {
                if (6.5f < moby_anim_frame_number(moby)) {
                    hover_enemy_charge_step(moby);
                    if (timer_tick_short(pvars + 0x196) != 0) {
                        *(u16 *)(moby + 0x34) = *(u16 *)(moby + 0x34) & 0xFEFF;
                    }
                }
            }
        }
        if (anim_frame_reached(moby, 29.0f) != 0) {
            museum_enemy_set_state(moby, 7, 3);
        }
        if (winding_down != 0) {
            return;
        }
        mover_step(pvars + 0x1C0, moby, pvars + 0x130, -9999999827968.0f);
        return;
    }
    case 12:
        if (moby[0x60] & 2) {
            *(f32 *)(moby + 0x48) = 1.0f;
            if (moby[0x43] != 5) {
                moby_anim_blend(moby, 5, 0, 2);
            }
            moby_set_state(moby, 0xD, -1);
        }
        break;
    case 13:
    case 14:
        break;
    }
}
/* localdecomp:end func_L24_00359650 */

/* localdecomp:start func_L24_00359E30 */
typedef int u128_00359E30 __attribute__((mode(TI)));
__asm__(".extern D_L24_001DD630, 4");
__asm__(".extern D_L24_001DD634, 4");
extern f32 D_L24_001DD630;
extern f32 D_L24_001DD634;
typedef struct {
    u8 pad0[0x30];
    f32 x30;
    s16 x34;
    s16 x36;
    u8 pad38[0x1];
    u8 x39;
    u8 pad3A[0x6];
    f32 x40;
    u8 x44;
    u8 pad45[0x13];
    u8 x58;
    u8 pad59[0x1];
    u8 x5A;
    u8 pad5B[0x25];
    u8 x80;
    u8 pad81[0x5];
    u8 x86;
    u8 pad87[0x5];
    f32 x8C;
    f32 x90;
    f32 x94;
    f32 x98;
    f32 x9C;
    f32 xA0;
    f32 xA4;
    u8 padA8[0x4];
    f32 xAC;
    u8 padB0[0x8];
    u8 xB8;
    u8 padB9[0x29];
    u8 xE2;
    u8 xE3;
    u8 padE4[0x3];
    u8 xE7;
    u8 padE8[0x2];
    u8 xEA;
    u8 padEB[0x2D];
    f32 x118;
    u8 pad11C[0x34];
    u128_00359E30 x150;
    u8 pad160[0x34];
    s16 x194;
    u8 pad196[0x2];
    u8 x198;
    u8 pad199[0xF];
    f32 x1A8;
    u8 pad1AC[0x10];
    s32 x1BC;
    u8 pad1C0[0x1C];
    f32 x1DC;
    u8 pad1E0[0x10];
    f32 x1F0;
    f32 x1F4;
    f32 x1F8;
    f32 x1FC;
    f32 x200;
    f32 x204;
    u8 pad208[0xC];
    f32 x214;
} HoverEnemyPvars;
extern void hover_enemy_try_change_mode(void *);
extern void hover_enemy_stagger_group(u8 *);

/* Sets up the hovering enemy's pvars on its first frame (damage reaction, hover and movement
   settings, health), records its spawn point and staggers the attack timers of its group. */
void hover_enemy_init(void *moby_arg) {
    u8 *moby = moby_arg;
    HoverEnemyPvars *pvars = *(HoverEnemyPvars **)(moby + 0x68);
    f32 f6;
    pvars->xB8 = 4;
    pvars->x86 = 7;
    pvars->x80 = 0xE;
    pvars->xE3 = 0xF;
    pvars->xE2 = 8;
    pvars->xA0 = 0.5f;
    pvars->xA4 = 0.5f;
    pvars->xAC = 0.15f;
    pvars->xE7 = 1;
    pvars->x8C = 0.3f;
    pvars->x90 = 0.0200000014f;
    pvars->x94 = 0.0100000007f;
    pvars->x98 = 0.0140000004f;
    pvars->x9C = 0.000800000038f;
    pvars->xEA = 3;
    pvars->x118 = 0.25f;
    pvars->x58 = 0x14;
    pvars->x5A = 0xE;
    if (pvars->x34 == 0) {
        pvars->x34 = 1;
        pvars->x30 = 1.1f;
    }
    pvars->x39 = 1;
    pvars->x44 = 1;
    f6 = pvars->x1A8;
    pvars->x40 = 0.5f;
    pvars->x36 = 0x19;
    pvars->x1DC = 0.00392000005f;
    pvars->x1F0 = D_L24_001DD630;
    pvars->x1F4 = D_L24_001DD634;
    pvars->x1FC = -(f6 + 0.15f);
    pvars->x204 = 0.2f;
    pvars->x200 = 0.2f;
    pvars->x214 = 0.00100000005f;
    pvars->x1F8 = f6;
    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 0.75f;
    pvars->x150 = *(u128_00359E30 *)(moby + 0x10);
    pvars->x198 = 1;
    pvars->x1BC = 0;
    pvars->x194 = 0;
    hover_enemy_try_change_mode(moby);
    hover_enemy_stagger_group(moby);
}
/* localdecomp:end func_L24_00359E30 */

/* localdecomp:start func_L24_00359FE0 */
extern u8 camera_transform_museum[];
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void hover_enemy_init(void *);
extern void damage_queue_add_unpushed(void *, void *, s32, void *, f32);
extern void hover_enemy_end_charge(void *, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_killed(void *, s32, s32);
extern void moby_remove(void *);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern void hover_enemy_alert_group(u8 *);
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern f32 hover_enemy_search_radius(void *);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Common part of the hovering enemy's frame: ground probe, first-frame setup, falling out of the
   world, a scripted stun, death, incoming hits and target search. */
void hover_enemy_common_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    if (moby[0x31] != 0) {
        if (vec_distance_squared(camera_transform_museum, moby + 0x10) < 576.0f) {
            moby_ground_probe(moby);
            moby[0x6F] = 0x16;
        }
    }
    if (moby[0x95] == 0 && moby[0x20] == 0) {
        hover_enemy_init(moby);
    }
    if (*(f32 *)(moby + 0x18) <= *(f32 *)(pvars + 0xB0)) {
        damage_queue_add_unpushed(moby, moby, 0x10000, moby + 0x10, (f32)*(s16 *)(pvars + 0x34));
    }
    if (moby[0xBC] != 0 && moby[0x95] != 5 && 0.0f < *(f32 *)(pvars + 0x30)) {
        hover_enemy_end_charge(moby, 0);
        moby_set_state(moby, 0xC, 5);
        if (moby[0x43] != 4) {
            moby_anim_blend(moby, 4, 0, 0xC);
        }
        *(f32 *)(moby + 0x48) = 0.75f;
    }
    if (pvars[0x5E] != 0) {
        moby_killed(moby, 0, 3);
        moby_remove(moby);
        return;
    }
    if (func_L01_00452FB0(moby, pvars + 0x70, 0, 0, 0) != 0) {
        hover_enemy_alert_group(moby);
        hover_enemy_end_charge(moby, 1);
    }
    enemy_infection_update(moby, pvars + 0x30, 0);
    if (pvars[0x5F] != 0) {
        enemy_roster_add(moby, 5);
        enemy_find_target(moby, *(s32 *)(pvars + 0x180), 0, 0, 0, 0, 3, 0, 0, 0, hover_enemy_search_radius(moby), 10.0f, 1.0f);
    } else {
        enemy_roster_add(moby, 3);
        enemy_find_target(moby, *(s32 *)(pvars + 0x180), 0, 0, 0, 0, 1, 0, 0, 0, hover_enemy_search_radius(moby), 10.0f, 1.0f);
    }
}
/* localdecomp:end func_L24_00359FE0 */

/* localdecomp:start func_L24_0035A248 */
__asm__(".extern D_L24_001DF558, 4");
extern u16 *moby_group_table[];
extern u8 *moby_array;
extern s32 moby_group_last_index;

/* Sets the alert flag (pvars +0x199) on every moby of the same class in this moby's group. */
void hover_enemy_alert_group(u8 *moby)
{
    u16 *member;

    if (moby[0x21] == 0xFF)
        return;
    member = moby_group_table[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= moby_group_last_index && member != 0 &&
           ((member != 0 && (s16)member[-1] >= 0) || member == moby_group_table[moby[0x21]])) {
        u8 *other = moby_array + ((*member & 0x7FFF) << 8);
        if (other == 0)
            break;
        if (*(s16 *)(other + 0xAA) == *(s16 *)(moby + 0xAA)) {
            *(u8 *)(*(u8 **)(other + 0x68) + 0x199) = 1;
        }
        member++;
    }
}
/* localdecomp:end func_L24_0035A248 */

/* localdecomp:start func_L24_0035A300 */
__asm__(".extern D_L24_001DF558, 4");
extern u16 *moby_group_table[];
extern u8 *moby_array;
extern s32 moby_group_last_index;
s32 rand_int(s32, s32);
/* Gives the living members of the moby's group of the same class staggered attack timers, each a
   random 2 to 4 ticks (at 60 Hz) after the previous one. Stops if a member already has its timer
   set. */
void hover_enemy_stagger_group(u8 *moby)
{
    u16 *member;
    s32 delay;

    if (moby[0x21] == 0xFF)
        return;
    delay = 0;
    member = moby_group_table[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= moby_group_last_index && member != 0 &&
           ((member != 0 && (s16)member[-1] >= 0) || member == moby_group_table[moby[0x21]])) {
        u8 *other = moby_array + ((*member & 0x7FFF) << 8);
        if (other == 0)
            break;
        if (*(s16 *)(other + 0xAA) == *(s16 *)(moby + 0xAA)) {
            u8 state = other[0x20];
            if (state == 0xFE) {
            } else if (state == 0xFD) {
            } else {
                u8 *other_pvars = *(u8 **)(other + 0x68);
                s32 ticks;
                if (*(s16 *)(other_pvars + 0x222) != 0)
                    return;
                ticks = (delay * 5 + 2) / 6;
                *(s16 *)(other_pvars + 0x220) = ticks;
                *(s16 *)(other_pvars + 0x222) = ticks;
                *(s16 *)(other_pvars + 0x224) = ticks;
                delay += rand_int(2, 4);
            }
        }
        member++;
    }
}
/* localdecomp:end func_L24_0035A300 */

/* localdecomp:start func_L24_0035A438 */
/* Reloads the moby's two attack countdowns (pvars +0x222 and +0x224) from its stagger delay at
   +0x220. */
void hover_enemy_reset_attack_timers(int *moby) {
    short *pvars = (short *)moby[0x68/4];
    pvars[0x222/2] = pvars[0x220/2];
    pvars[0x224/2] = pvars[0x220/2];
}
/* localdecomp:end func_L24_0035A438 */
