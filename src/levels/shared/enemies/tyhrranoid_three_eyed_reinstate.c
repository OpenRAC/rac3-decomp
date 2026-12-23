#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l04_001dfd9c.h"
#include "names/variants/levels/shared/enemies/tyhrranoid_three_eyed_reinstate.h"
#include "vu0.h"

/* localdecomp:start func_L04_00362CE0 */
extern u8 *moby_spawn(s32, s32);
extern void moby_follow_parent(u8 *, u8 *);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);

/* Puts the Three-Eyed Tyhrranoid back into play at its home point and facing: restores its
   scale, collision and visibility, spawns its gun if it has none, and switches to state 0xB. */
void tyhrranoid_three_eyed_reinstate(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *moby_class;
    u8 *gun;
    s32 collision;
    pvars[0x5E] = 0;
    pvars[0x60] = 0;
    pvars[0x5F] = 0;
    qzero(moby + 0xF0);
    moby_class = *(u8 **)(moby + 0x24);
    *(f32 *)(moby + 0x2C) = *(f32 *)(moby_class + 0x24);
    *(vu0_q *)(moby + 0x10) = *(vu0_q *)(pvars + 0x320);
    *(f32 *)(moby + 0xF8) = *(f32 *)(pvars + 0x36C);
    *(u16 *)(moby + 0x34) &= ~0x41;
    *(u16 *)(moby + 0x34) |= *(u16 *)(moby_class + 0x44) & 0x1000;
    collision = *(s32 *)(moby_class + 0x10);
    *(u16 *)(moby + 0x34) &= ~2;
    *(s32 *)(moby + 0x98) = collision;
    if (*(u8 **)(pvars + 0x2FC) == 0) {
        gun = moby_spawn(0x194E, 0x80);
        *(u8 **)(pvars + 0x2FC) = gun;
        if (gun != 0) {
            moby_follow_parent(gun, moby);
            *(u16 *)(*(u8 **)(pvars + 0x2FC) + 0x32) = *(u16 *)(moby + 0x32);
            *(u8 **)(pvars + 0x240) = *(u8 **)(pvars + 0x2FC);
        }
    }
    moby_set_state(moby, 0xB, 3);
    if (moby[0x43] != 3) {
        moby_anim_blend(moby, 3, 0, 0);
    }
    if (*(s32 *)(pvars + 0x30C) != -1) {
        moby_set_state(moby, 9, -1);
    }
}
/* localdecomp:end func_L04_00362CE0 */

/* localdecomp:start func_L04_00362DF0 */
extern u8 *moby_damage_record(void *);
extern u8 *moby_reaction_vars(u8 *);
extern s32 enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void moby_sounds_stop(void *, s32);
extern s32 sound_slot_active_for_moby(void *, s32);
extern void sound_stop(s32);
extern void moby_set_state(void *, s32, s32);

/* Puts the Tyhrranoid to sleep: refills its health, clears its damage and target records, hides
   it, turns off its collision and sounds, and switches to state 0x1A, substate 7. */
void tyhrranoid_three_eyed_go_dormant(u8 *moby) {
    s32 i;
    u8 *damage_record;
    u8 *target_info;
    moby[0x7F] = 0;
    damage_record = moby_damage_record(moby);
    *(f32 *)damage_record = *(s16 *)(damage_record + 4);
    target_info = moby_reaction_vars(moby);
    *(s16 *)(target_info + 0x38) = 0;
    target_info[7] = 0;
    target_info[9] = 0;
    target_info[8] = 0;
    enemy_find_target(moby, -1, 0, 0, 0, 0, 3, 0, 0, 0, 0.0f, 0.0f, 1.0f);
    *(s32 *)(moby + 0x98) = 0;
    moby[0xA8] = 0xFF;
    *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x43) & ~0x1000;
    moby_sounds_stop(moby, 1);
    for (i = 0; i < 0x34; i++) {
        if (sound_slot_active_for_moby(moby, i) != 0) {
            sound_stop(i);
        }
    }
    moby_set_state(moby, 0x1A, 7);
}
/* localdecomp:end func_L04_00362DF0 */

/* localdecomp:start func_L04_00362EF0 */
/* Returns 1 when the moby is dormant (substate 7, state 0x1A). */
u8 tyhrranoid_three_eyed_is_dormant(u8 *moby) {
    long dormant = 0;
    if (moby[0x95] == 7) {
        s32 t = moby[0x20] == 0x1A;
        dormant = t;
    }
    return dormant;
}
/* localdecomp:end func_L04_00362EF0 */

/* localdecomp:start func_L04_00362F18 */
extern s32 moby_substate_entered(void *);
extern s32 rand_int(s32, s32);
extern s32 timer_tick_short(void *);
extern f32 vec_distance_xy(void *, void *);
extern s32 tyhrranoid_three_eyed_target_behind_post(u8 *, u8 *);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 moby_is_triggered(void *);
extern void moby_play_sound(s32, s32, void *);
extern u8 *shape_group_table;
extern u8 *moby_array;

/* Checks for reasons to leave the current behavior and returns 1 if it did: with a target
   (+0x234 == 1), its trigger moby (if it has one) set and a short random delay over, it enters
   an attack state; if a group mate raised the alert flag (+0x2F8) it enters state 6. Inside the
   alert area (+0x4D8) it moves to state 10. */
s32 tyhrranoid_three_eyed_check_combat_start(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *area;
    u8 *alert_area;
    s32 released;
    if (moby_substate_entered(moby) != 0 && *(s32 *)(pvars + 0x374) == 0 && *(s16 *)(pvars + 0x2F6) == 0) {
        /* (n * 5 + 2) / 6 turns a count of 60 Hz frames into 50 Hz frames. */
        *(s16 *)(pvars + 0x2F6) = (rand_int(0, 40) * 5 + 2) / 6;
    }
    released = 1;
    if (*(s32 *)(pvars + 0x4F4) != -1 && moby_is_triggered(moby_array + (*(s32 *)(pvars + 0x4F4) << 8)) == 0) {
        released = 0;
    }
    if (*(s16 *)(pvars + 0x234) == 1 && released != 0 && timer_tick_short(pvars + 0x2F6) != 0) {
        if (*(s32 *)(pvars + 0x504) != 0) {
            moby_play_sound(2, 0, moby);
        }
        moby_set_state(moby, 0xB, 3);
        if (*(s32 *)(pvars + 0x30C) != -1) {
            moby_set_state(moby, 9, -1);
        } else if (*(s32 *)(pvars + 0x304) != -1) {
            moby_set_state(moby, 10, -1);
        } else if (*(s32 *)(pvars + 0x38C) != -1 && (area = shape_group_table + *(s32 *)(pvars + 0x38C) * 0x30, *(s16 *)(area + 0x32) != 0)) {
            moby_set_state(moby, 10, -1);
        } else if (*(s32 *)(pvars + 0x308) != 0 && pvars[0x5F] == 0) {
            if (0.5f < vec_distance_xy(moby + 0x10, pvars + 0x320)) {
                moby_set_state(moby, 10, -1);
            } else if (tyhrranoid_three_eyed_target_behind_post(moby, pvars) != 0) {
                moby_set_state(moby, 0x12, -1);
            } else {
                moby_set_state(moby, 0xD, -1);
            }
        }
        if (*(s32 *)(pvars + 0x4E8) != 0) {
            moby_set_state(moby, 0xC, -1);
        }
        return 1;
    }
    if (*(s32 *)(pvars + 0x4D8) != 0) {
        if (*(s32 *)(pvars + 0x4D4) != -1 && (alert_area = shape_group_table + *(s32 *)(pvars + 0x4D4) * 0x30, *(s16 *)(alert_area + 0x32) != 0)) {
            if (moby[0x43] != 3) {
                moby_anim_blend(moby, 3, 0, 8);
            }
            moby_set_state(moby, 10, 4);
        }
        return 0;
    }
    if (*(s32 *)(pvars + 0x2F8) != 0 && timer_tick_short(pvars + 0x2F6) != 0) {
        moby_set_state(moby, 6, 2);
        *(s32 *)(pvars + 0x2F8) = 0;
        if (*(s32 *)(pvars + 0x2F0) < 0xFA) {
            *(s32 *)(pvars + 0x2F0) = (rand_int(0x1E0, 0x258) * 5 + 2) / 6;
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L04_00362F18 */

/* localdecomp:start func_L04_003631D0 */
extern s32 moby_substate_entered(void *);
extern s32 rand_int(s32, s32);
extern s32 timer_tick_short(void *);
extern f32 vec_distance_xy(void *, void *);
extern s32 tyhrranoid_three_eyed_target_behind_post(u8 *, u8 *);
extern void moby_set_state(void *, s32, s32);
extern s32 level_current;
extern u8 *shape_group_table;

/* Like the check above without the alert flag: once it has a target and a short random delay has
   run out, picks an attack state and returns 1. */
s32 tyhrranoid_three_eyed_check_combat_start_no_alert(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *area;
    if (moby_substate_entered(moby) != 0 && *(s32 *)(pvars + 0x374) == 0 && *(s16 *)(pvars + 0x2F6) == 0) {
        if (level_current == 0x1D) {
            *(s32 *)(pvars + 0x30C) = -1;
        }
        *(s16 *)(pvars + 0x2F6) = (rand_int(0, 40) * 5 + 2) / 6;
    }
    if (*(s16 *)(pvars + 0x234) != 1) {
        return 0;
    }
    if (timer_tick_short(pvars + 0x2F6) != 0) {
        if (level_current != 0x1D || *(s32 *)(pvars + 0x4D8) == 0) {
            moby_set_state(moby, 0xB, 3);
            if (*(s32 *)(pvars + 0x30C) != -1) {
                moby_set_state(moby, 9, -1);
            } else if (*(s32 *)(pvars + 0x304) != -1 || (*(s32 *)(pvars + 0x38C) != -1 && (area = shape_group_table + *(s32 *)(pvars + 0x38C) * 0x30, *(s16 *)(area + 0x32) != 0))) {
                moby_set_state(moby, 10, -1);
            } else if (*(s32 *)(pvars + 0x308) != 0 && pvars[0x5F] == 0) {
                if (0.5f < vec_distance_xy(moby + 0x10, pvars + 0x320)) {
                    moby_set_state(moby, 10, -1);
                } else if (tyhrranoid_three_eyed_target_behind_post(moby, pvars) != 0) {
                    moby_set_state(moby, 0x12, -1);
                } else {
                    moby_set_state(moby, 0xD, -1);
                }
            }
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L04_003631D0 */

/* localdecomp:start func_L04_00363388 */
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern f32 vec_distance_xy(void *, void *);
extern s32 tyhrranoid_three_eyed_target_behind_post(u8 *, u8 *);
extern u8 *shape_group_table;

/* With a target (+0x234 == 1), picks an attack state right away and returns 1. Otherwise, inside
   the alert area (+0x4D8), moves to state 10, substate 4, and returns 0. */
s32 tyhrranoid_three_eyed_check_combat_start_now(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *area;
    u8 *alert_area;
    if (*(s16 *)(pvars + 0x234) == 1) {
        moby_set_state(moby, 0xB, 3);
        if (*(s32 *)(pvars + 0x30C) != -1) {
            moby_set_state(moby, 9, -1);
        } else if (*(s32 *)(pvars + 0x304) != -1) {
            moby_set_state(moby, 0xA, -1);
        } else if (*(s32 *)(pvars + 0x38C) != -1
            && (area = shape_group_table + *(s32 *)(pvars + 0x38C) * 0x30, *(s16 *)(area + 0x32) != 0)) {
            moby_set_state(moby, 0xA, -1);
        } else if (*(s32 *)(pvars + 0x308) != 0 && pvars[0x5F] == 0) {
            if (0.5f < vec_distance_xy(moby + 0x10, pvars + 0x320)) {
                moby_set_state(moby, 0xA, -1);
            } else if (tyhrranoid_three_eyed_target_behind_post(moby, pvars) != 0) {
                moby_set_state(moby, 0x12, -1);
            } else {
                moby_set_state(moby, 0xD, -1);
            }
        }
        if (*(s32 *)(pvars + 0x4E4) != 0) {
            moby_set_state(moby, 0xD, -1);
        }
        return 1;
    }
    if (*(s32 *)(pvars + 0x4D8) != 0 && *(s32 *)(pvars + 0x4D4) != -1
        && (alert_area = shape_group_table + *(s32 *)(pvars + 0x4D4) * 0x30, *(s16 *)(alert_area + 0x32) != 0)) {
        if (moby[0x43] != 3) {
            moby_anim_blend(moby, 3, 0, 8);
        }
        moby_set_state(moby, 0xA, 4);
    }
    return 0;
}
/* localdecomp:end func_L04_00363388 */

/* localdecomp:start func_L04_00363520 */
extern s32 moby_substate_entered(void *);
extern void alert_group_e81e0(s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 rand_int(s32, s32);
extern s32 level_current;
extern u8 *shape_group_table;

/* On entering the substate with no target, goes back to non-combat behavior (walking to the
   start point, standing, or state 6) and returns 1. On level 0x1D it can instead head into the
   alert area. */
s32 tyhrranoid_three_eyed_check_lost_target(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *alert_area;
    if (*(s16 *)(pvars + 0x234) != 1 && moby_substate_entered(moby) == 0) {
        if (moby[0x21] != 0xFF) {
            alert_group_e81e0(moby[0x21], 0);
        }
        if (*(s32 *)(pvars + 0x30C) == -1) {
            if (moby[0x43] != 2) {
                moby_anim_blend(moby, 2, 0, 8);
            }
            moby_set_state(moby, 4, 2);
            if (*(s32 *)(pvars + 0x318) != 0) {
                moby_set_state(moby, 7, -1);
            }
            if (*(s32 *)(pvars + 0x4E4) != 0) {
                if (moby[0x43] != 1) {
                    moby_anim_blend(moby, 1, 0, 8);
                }
                moby_set_state(moby, 4, 2);
            }
        } else {
            if (moby[0x43] != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
            moby_set_state(moby, 6, 2);
        }
        *(s32 *)(pvars + 0x2F0) = (rand_int(0x244, 0x258) * 5 + 2) / 6;
        return 1;
    }
    if (level_current == 0x1D && *(s32 *)(pvars + 0x4D8) != 0 && *(s32 *)(pvars + 0x4D4) != -1
        && (alert_area = shape_group_table + *(s32 *)(pvars + 0x4D4) * 0x30, *(s16 *)(alert_area + 0x32) != 0)) {
        if (moby[0x43] != 3) {
            moby_anim_blend(moby, 3, 0, 8);
        }
        moby_set_state(moby, 10, 4);
    }
    return 0;
}
/* localdecomp:end func_L04_00363520 */

/* localdecomp:start func_L04_003636F0 */
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 rand_int(s32, s32);
extern s32 anim_frame_reached(void *, f32);
extern s32 tyhrranoid_three_eyed_target_behind_post(u8 *, u8 *);
extern f32 vec_distance_xy(void *, void *);
extern s32 enemy_knockback_update(void *, void *);
extern void tyhrranoid_three_eyed_die(u8 *);
extern void death_list_add(void *, s32, void *);
extern void tyhrranoid_two_eyed_death_callback(void *);
extern u8 *shape_group_table;

/* Runs the knockback update. Returns 5 and removes the enemy if it died from the knockback or a
   fall; returns 1 after recovering from a hit, having picked the next state; otherwise 0. */
s32 tyhrranoid_three_eyed_check_knockback(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *area;
    s32 knockback;
    if (*(f32 *)(pvars + 0x30) <= 0.0f) {
        *(f32 *)(pvars + 0x194) = *(f32 *)(pvars + 0x190) = 1.25f;
    }
    *(f32 *)(pvars + 0x80) = 0.785398185f;
    knockback = enemy_knockback_update(moby, pvars + 0x160);
    *(f32 *)(pvars + 0x80) = 1.48352981f;
    if ((knockback & 1) || (moby[0x42] == 0x15 && anim_frame_reached(moby, 23.0f) != 0)
        || (*(f32 *)(pvars + 0x30) <= 0.0f && *(u16 *)(moby + 0x96) > 100)) {
        tyhrranoid_three_eyed_die(moby);
        death_list_add(moby, 0, tyhrranoid_two_eyed_death_callback);
        return 5;
    }
    if (knockback & 2) {
        if (*(s16 *)(pvars + 0x234) == 1) {
            if (*(s32 *)(pvars + 0x304) != -1) {
                moby_set_state(moby, 0xA, 3);
            } else if (*(s32 *)(pvars + 0x308) != 0 && pvars[0x5F] == 0) {
                if (0.5f < vec_distance_xy(moby + 0x10, pvars + 0x320)) {
                    moby_set_state(moby, 0xA, 3);
                } else if (tyhrranoid_three_eyed_target_behind_post(moby, pvars) != 0) {
                    moby_set_state(moby, 0x12, 3);
                } else {
                    moby_set_state(moby, 0xD, 3);
                }
            } else if (*(s32 *)(pvars + 0x38C) != -1
                && (area = shape_group_table + *(s32 *)(pvars + 0x38C) * 0x30, *(s16 *)(area + 0x32) != 0)) {
                moby_set_state(moby, 0xA, 3);
            } else {
                moby_set_state(moby, 0xB, 3);
            }
        } else {
            moby_set_state(moby, 6, 2);
            *(s32 *)(pvars + 0x2F0) = (rand_int(0x244, 0x258) * 5 + 2) / 6;
            if (moby[0x43] != 0) {
                moby_anim_blend(moby, 0, 0, 0);
            }
            if (*(long *)(pvars + 0x310) != -1) {
                moby_set_state(moby, 5, 6);
            }
            if (*(s32 *)(pvars + 0x300) != -1) {
                moby_set_state(moby, 2, -1);
            } else if (*(s32 *)(pvars + 0x318) == 0) {
                moby_set_state(moby, 4, -1);
            } else if (*(s32 *)(pvars + 0x4E4) != 0) {
                moby_set_state(moby, 3, -1);
            }
        }
        pvars[0x61] = 0;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L04_003636F0 */

/* localdecomp:start func_L04_003639A0 */
extern u8 *moby_array;
extern u8 *moby_damage_record(void *);
extern s32 moby_group_count(s32, s32, s32);
extern void moby_set_state(void *, s32, s32);

/* Waits for the moby at +0x310 to be destroyed and the moby group at +0x314 to be cleared (or
   for a target to appear), then sets state 1 and returns 2; returns 0 while still waiting. */
s32 tyhrranoid_three_eyed_wait_for_release(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 released = 1;
    s32 blocker_index = *(s32 *)(pvars + 0x310);
    u8 *blocker;
    u8 *damage_record;
    if (blocker_index != -1) {
        blocker = moby_array + (blocker_index << 8);
        if (blocker != 0 && blocker[0x20] != 0xFE && blocker[0x20] != 0xFD) {
            damage_record = moby_damage_record(blocker);
            if (damage_record == 0 || 0.0f < *(f32 *)damage_record) {
                released = 0;
            }
        }
    }
    if (*(s32 *)(pvars + 0x314) != -1 && moby_group_count(*(s32 *)(pvars + 0x314), -1, 1) != 0) {
        released = 0;
    }
    if (released != 0 || *(s16 *)(pvars + 0x234) == 1) {
        *(s32 *)(pvars + 0x310) = -1;
        *(s32 *)(pvars + 0x314) = -1;
        *(s32 *)(pvars + 0x2E0) = *(s32 *)(pvars + 0x2E8);
        moby_set_state(moby, 1, 1);
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L04_003639A0 */

/* localdecomp:start func_L04_00363AA0 */
extern s32 moby_state_entered();
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 walker_follow_path_by_index(void *, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);

/* Walks along the patrol path (+0x300). When the path is done, switches to state 3 and returns
   1. */
s32 tyhrranoid_three_eyed_patrol_walk(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    if (moby_state_entered(moby) != 0) {
        walker_set_params(moby, 0.0024f, 0.040000003f, 0.010053097f, 0.25132743f);
        if (moby[0x43] != 2) {
            moby_anim_blend(moby, 2, 0, 8);
        }
    }
    if (walker_follow_path_by_index(moby, *(s32 *)(pvars + 0x300)) != 0) {
        moby_set_state(moby, 3, -1);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L04_00363AA0 */

/* localdecomp:start func_L04_00363B60 */
extern s32 moby_state_entered();
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 rand_range(f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern s32 map_path_start_by_index(void *, s32, s32, s32);
extern s32 *map_path_table[];

/* Plays an idle animation at a random speed. When it ends, turns back along the patrol path
   (state 2), or without a path goes to state 4; returns 1 then. */
s32 tyhrranoid_three_eyed_patrol_pause(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 *path;
    f32 distance_to_start;
    if (moby_state_entered(moby) != 0) {
        *(f32 *)(moby + 0x48) = rand_range(0.85000002f, 1.15f);
        if (moby[0x43] != 1) {
            moby_anim_blend(moby, 1, 0, (s32)((rand_range(4.0f, 12.0f) * 5.0f + 2.0f) / 6.0f));
        }
    }
    if (moby[0x60] & 2) {
        if (*(s32 *)(pvars + 0x300) != -1) {
            path = map_path_table[*(s32 *)(pvars + 0x300)];
            moby_set_state(moby, 2, -1);
            distance_to_start = vec_distance_xy(moby + 0x10, path + 4);
            if (vec_distance_xy(moby + 0x10, path + path[0] * 4) < distance_to_start) {
                map_path_start_by_index(moby, *(s32 *)(pvars + 0x300), 0, path[0] - 1);
            } else {
                map_path_start_by_index(moby, *(s32 *)(pvars + 0x300), path[0] - 1, 0);
            }
        } else {
            moby_set_state(moby, 4, -1);
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L04_00363B60 */

/* localdecomp:start func_L04_00363D00 */
extern s32 moby_state_entered();
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 rand_int(s32, s32);
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 point_in_shape_group(void *, s32);
extern void walker_step(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern f32 vec_distance_xy(void *, void *);
extern s32 timer_tick(void *);

/* Wanders between random points 2 to 6 units from home, staying inside the wander area (+0x31C)
   if there is one. After a random time switches to state 3 and returns 1. */
s32 tyhrranoid_three_eyed_wander(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 angle;
    f32 radius;
    u8 *goal;
    u8 *goal_again;
    if (moby_state_entered(moby) != 0) {
        if (moby[0x43] != 2) {
            moby_anim_blend(moby, 2, 0, 8);
        }
        goal = pvars + 0x340;
        angle = rand_angle();
        radius = rand_range(2.0f, 6.0f);
        qzero(pvars + 0x340);
        *(f32 *)(pvars + 0x340) = fast_cos(angle) * radius;
        *(f32 *)(pvars + 0x344) = fast_sin(angle) * radius;
        vec_add_ab(pvars + 0x340, pvars + 0x340, pvars + 0x320);
        if (*(s32 *)(pvars + 0x31C) != -1 && point_in_shape_group(goal, *(s32 *)(pvars + 0x31C)) == 0) {
            *(vu0_q *)(pvars + 0x340) = *(vu0_q *)(pvars + 0x320);
        }
        *(s32 *)(pvars + 0x360) = rand_int(0x12C, 0x212);
        walker_set_params(moby, 0.0024f, 0.040000003f, 0.010053097f, 0.25132743f);
    }
    if (*(s32 *)(pvars + 0x4E4) == 0) {
        goal_again = pvars + 0x340;
        walker_step(moby, goal_again, *(f32 *)(moby + 0xF8));
        angle_approach(moby + 0xF8, fast_atan2(*(f32 *)(pvars + 0x340) - *(f32 *)(moby + 0x10), *(f32 *)(pvars + 0x344) - *(f32 *)(moby + 0x14)), pvars + 0x370, 0.0018151426f, 0.0018151426f, 0.034906588f, 0);
        if (vec_distance_xy(moby + 0x10, goal_again) < 0.75f) {
            angle = rand_angle();
            radius = rand_range(2.0f, 6.0f);
            qzero(pvars + 0x340);
            *(f32 *)(pvars + 0x340) = fast_cos(angle) * radius;
            *(f32 *)(pvars + 0x344) = fast_sin(angle) * radius;
            vec_add_ab(pvars + 0x340, pvars + 0x340, pvars + 0x320);
            if (*(s32 *)(pvars + 0x31C) != -1 && point_in_shape_group(goal_again, *(s32 *)(pvars + 0x31C)) == 0) {
                *(vu0_q *)(pvars + 0x340) = *(vu0_q *)(pvars + 0x320);
            }
        }
        if (timer_tick(pvars + 0x360) == 0) {
            return 0;
        }
    }
    moby_set_state(moby, 3, -1);
    return 1;
}
/* localdecomp:end func_L04_00363D00 */

/* localdecomp:start func_L04_00363F80 */
extern s32 moby_state_entered();
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 walker_l04_follow_path(u8 *, s32 *);
extern s32 walker_follow_path_by_index(void *, s32);
extern f32 vec_distance_xy(void *, void *);
extern s32 tyhrranoid_three_eyed_target_behind_post(u8 *, u8 *);
extern void matrix_to_angles(void *, void *);
extern s32 *map_path_table[];
extern u8 *shape_group_table;
extern s32 level_current;

/* Runs along the path at +0x30C. At its end, or within 6 units of the target, drops the path,
   picks the next combat state and returns 1. With +0x4E4 set it follows the path in 3D. */
s32 tyhrranoid_three_eyed_run_path(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *area;
    u8 *patrol_area;
    if (moby_state_entered(moby) != 0) {
        walker_set_params(moby, 0.0064000003f, 0.120000005f, 0.010053097f, 0.25132743f);
        if (moby[0x43] != 3) {
            moby_anim_blend(moby, 3, 0, 8);
        }
    }
    if (*(s32 *)(pvars + 0x4E4) != 0) {
        if (walker_l04_follow_path(moby, map_path_table[*(s32 *)(pvars + 0x30C)]) == 0
            && (!(vec_distance_xy(moby + 0x10, pvars + 0x220) < 6.0f) || *(s32 *)(pvars + 0x4A4) != 0)) {
            return 0;
        }
        if (*(s32 *)(pvars + 0x508) != 0) {
            *(u16 *)(moby + 0x34) &= ~0x100;
            matrix_to_angles(moby + 0xC0, moby + 0xF0);
            *(s32 *)(pvars + 0x4E4) = 0;
        }
        *(s32 *)(pvars + 0x30C) = -1;
        if (*(s32 *)(pvars + 0x304) != -1) {
            moby_set_state(moby, 0xA, -1);
        } else if (*(s32 *)(pvars + 0x38C) != -1 && (area = shape_group_table + *(s32 *)(pvars + 0x38C) * 0x30, *(s16 *)(area + 0x32) != 0)) {
            moby_set_state(moby, 0xA, -1);
        } else if (*(s32 *)(pvars + 0x308) != 0 && pvars[0x5F] == 0) {
            if (0.5f < vec_distance_xy(moby + 0x10, pvars + 0x320)) {
                moby_set_state(moby, 0xA, -1);
            } else if (tyhrranoid_three_eyed_target_behind_post(moby, pvars) != 0) {
                moby_set_state(moby, 0x12, -1);
            } else {
                moby_set_state(moby, 0xD, -1);
            }
        } else {
            moby_set_state(moby, 0xB, -1);
        }
        if (level_current == 0x10 && *(s32 *)(pvars + 0x4E4) != 0) {
            moby_set_state(moby, 0xD, -1);
        }
        return 1;
    }
    if (walker_follow_path_by_index(moby, *(s32 *)(pvars + 0x30C)) == 0
        && (!(vec_distance_xy(moby + 0x10, pvars + 0x220) < 6.0f) || *(s32 *)(pvars + 0x4A4) != 0)) {
        return 0;
    }
    if (*(s32 *)(pvars + 0x508) != 0) {
        *(s32 *)(pvars + 0x4E4) = 0;
    }
    *(s32 *)(pvars + 0x30C) = -1;
    if (*(s32 *)(pvars + 0x304) != -1) {
        moby_set_state(moby, 0xA, -1);
    } else if (*(s32 *)(pvars + 0x38C) != -1 && (patrol_area = shape_group_table + *(s32 *)(pvars + 0x38C) * 0x30, *(s16 *)(patrol_area + 0x32) != 0)) {
        moby_set_state(moby, 0xA, -1);
    } else if (*(s32 *)(pvars + 0x308) != 0 && pvars[0x5F] == 0) {
        if (0.5f < vec_distance_xy(moby + 0x10, pvars + 0x320)) {
            moby_set_state(moby, 0xA, -1);
        } else if (tyhrranoid_three_eyed_target_behind_post(moby, pvars) != 0) {
            moby_set_state(moby, 0x12, -1);
        } else {
            moby_set_state(moby, 0xD, -1);
        }
    } else {
        moby_set_state(moby, 0xB, -1);
    }
    return 1;
}
/* localdecomp:end func_L04_00363F80 */

/* localdecomp:start func_L04_003642B8 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003642B8;
typedef struct {
    V4_003642B8 p;
    V4_003642B8 d;
    V4_003642B8 a;
    V4_003642B8 b;
} TyhrranoidLedgeProbe;

extern s32 level_current_003642B8;
__asm__(".extern D_001D545C_003642B8, 4");
extern f32 tyhrranoid_three_eyed_leap_forward_speed;
extern f32 tyhrranoid_three_eyed_leap_rise_speed;
extern f32 tyhrranoid_three_eyed_leap_takeoff_frame;
extern s32 tyhrranoid_three_eyed_leap_sequence;
__asm__(".extern D_L04_001DD748, 4");
__asm__(".extern D_L04_001DD74C, 4");
__asm__(".extern D_L04_001DD73C, 4");
__asm__(".extern D_L04_001DD738, 4");
extern u8 *shape_group_table;
extern u8 *cuboid_table;
__asm__(".extern D_L04_001DFE80, 16");
__asm__(".extern D_L04_001DFA4C, 16");
extern u8 coll_result_normal[];

extern s32 moby_state_entered();
extern void matrix_to_angles(void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern void nav_goal_set_point(void *, void *, void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 rand_int(s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern f32 vec_length_xy(void *);
extern f32 fast_atan2(f32, f32);
extern void vec_scale(void *, void *, f32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_cut(void *, s32, s32);
extern s32 walker_turn_towards(void *, f32);
extern s32 tyhrranoid_three_eyed_target_behind_post(u8 *, u8 *);
extern void nav_goal_update(void *, void *, s32, s32);
extern void walker_step_facing_point(void *, void *);
extern void walker_frame_move_to(void *, void *);

/* Moves to a goal point, choosing from the area's points ones that lie farther from the target.
   Leaps off a ledge if the ground ahead drops away (state 0x1B); on arrival switches to state
   0x12 or 0xD and returns 1. */
s32 tyhrranoid_three_eyed_move_to_point(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *area;
    u8 *area_now;
    u8 *area_now2;
    u8 *point;
    u8 *point2;
    u8 *goal;
    s32 i1;
    s32 i2;
    s32 area_index;
    s32 leap;
    f32 point_distance;
    f32 normal_elevation;
    f32 ground_z;
    f32 min_ground_z;
    f32 leap_speed;
    f32 leap_rise;
    TyhrranoidLedgeProbe probe;
    V4_003642B8 ground_normal;

    if (moby_state_entered(moby) != 0) {
        if (*(s32 *)(pvars + 0x4E4) != 0) {
            if ((*(u16 *)(moby + 0x34) & 0x100) != 0 && level_current_003642B8 != 0x16) {
                matrix_to_angles(moby + 0xC0, moby + 0xF0);
                *(u16 *)(moby + 0x34) &= 0xFEFF;
            }
        }
        if (moby[0x95] == 4 || (level_current_003642B8 == 0x1D && *(s32 *)(pvars + 0x4D8) != 0)) {
            area_index = *(s32 *)(pvars + 0x4D4);
            if (area_index != -1) {
                area = shape_group_table + area_index * 0x30;
                if (*(s16 *)(area + 0x32) != 0) {
                    *(vu0_q *)(pvars + 0x320) = *(vu0_q *)(cuboid_table + (**(s32 **)(area + 0x40) << 7) + 0x30);
                    {
                        for (i1 = 0; i1 < *(s16 *)((area_now = shape_group_table + *(s32 *)(pvars + 0x4D4) * 0x30) + 0x32); i1++) {
                            point = cuboid_table + (*(s32 *)(*(u8 **)(shape_group_table + *(s32 *)(pvars + 0x4D4) * 0x30 + 0x40) + i1 * 4) << 7);
                            point_distance = vec_distance_xy(point + 0x30, pvars + 0x220);
                            if (vec_distance_xy(pvars + 0x320, pvars + 0x220) < point_distance || vec_distance_xy(moby + 0x10, pvars + 0x320) < 2.0f) {
                                if (2.0f < vec_distance_xy(moby + 0x10, point + 0x30)) {
                                    *(vu0_q *)(pvars + 0x320) = *(vu0_q *)(point + 0x30);
                                }
                            }
                        }
                    }
                }
            }
        } else {
            area_index = *(s32 *)(pvars + 0x38C);
            if (area_index != -1) {
                area = shape_group_table + area_index * 0x30;
                if (*(s16 *)(area + 0x32) != 0) {
                    *(vu0_q *)(pvars + 0x320) = *(vu0_q *)(cuboid_table + (**(s32 **)(area + 0x40) << 7) + 0x30);
                    {
                        for (i2 = 0; i2 < *(s16 *)((area_now2 = shape_group_table + *(s32 *)(pvars + 0x38C) * 0x30) + 0x32); i2++) {
                            point2 = cuboid_table + (*(s32 *)(*(u8 **)(shape_group_table + *(s32 *)(pvars + 0x38C) * 0x30 + 0x40) + i2 * 4) << 7);
                            point_distance = vec_distance_xy(point2 + 0x30, pvars + 0x220);
                            if (vec_distance_xy(pvars + 0x320, pvars + 0x220) < point_distance || vec_distance_xy(moby + 0x10, pvars + 0x320) < 2.0f) {
                                if (2.0f < vec_distance_xy(moby + 0x10, point2 + 0x30)) {
                                    *(vu0_q *)(pvars + 0x320) = *(vu0_q *)(point2 + 0x30);
                                }
                            }
                        }
                    }
                }
            }
        }
        *(vu0_q *)&probe.p = *(vu0_q *)(pvars + 0x320);
        nav_goal_set_point(moby, &probe, pvars + 0x410);
        walker_set_params(moby, 0.0064000003f, 0.120000005f, 0.010053097f, 0.25132743f);
        if (moby[0x43] != 3) {
            moby_anim_blend(moby, 3, 0, (rand_int(4, 6) * 5 + 2) / 6);
        }
    }
    *(vu0_q *)&probe.p = *(vu0_q *)(moby + 0x10);
    probe.d.x = fast_cos(*(f32 *)(moby + 0xF8));
    probe.d.y = fast_sin(*(f32 *)(moby + 0xF8));
    probe.d.z = 0.0f;
    vec_add_ab(&probe.p, &probe.p, &probe.d);
    *(vu0_q *)&probe.a = *(vu0_q *)&probe.p;
    *(vu0_q *)&probe.b = *(vu0_q *)&probe.p;
    probe.a.z = 0.01f;
    probe.b.z += 3.0f;
    ground_z = raycast_down_height_front(&probe, 0x22, 0, 0.5f);
    leap = 0;
    if (ground_z < *(f32 *)(moby + 0x18) && *(f32 *)(pvars + 0x7C) < fabs_asm(ground_z - *(f32 *)(moby + 0x18))) {
        probe.d.x = fast_cos(*(f32 *)(moby + 0xF8)) * 3.0f;
        probe.d.y = fast_sin(*(f32 *)(moby + 0xF8)) * 3.0f;
        probe.d.z = 0.0f;
        vec_add_ab(&probe.p, moby + 0x10, &probe.d);
        ground_z = raycast_down_height_front(&probe, 0x22, 0, 6.0f);
        min_ground_z = *(f32 *)(moby + 0x18) - 14.0f;
        *(vu0_q *)&ground_normal = *(vu0_q *)coll_result_normal;
        normal_elevation = fast_atan2(ground_normal.z, vec_length_xy(&ground_normal));
        leap = 2;
        if (min_ground_z < ground_z && normal_elevation < 1.2217305f) {
            leap = 1;
        }
    }
    if (leap != 0) {
        if (level_current_003642B8 != 0x16 && *(s32 *)(pvars + 0x4E4) == 0) {
            vec_scale(pvars + 0x110, moby + 0xC0, tyhrranoid_three_eyed_leap_forward_speed * 0.020000001f);
            leap_speed = tyhrranoid_three_eyed_leap_forward_speed * 0.020000001f;
            leap_rise = tyhrranoid_three_eyed_leap_rise_speed * 0.020000001f;
            *(s32 *)(pvars + 0x378) = 0;
            *(s32 *)(pvars + 0x100) = 0;
            *(s32 *)(pvars + 0xF8) = 0;
            *(s32 *)(pvars + 0xFC) = 0;
            qzero(pvars + 0xC0);
            *(s32 *)(pvars + 0x148) = -1;
            *(f32 *)(pvars + 0x120) = leap_speed;
            *(f32 *)(pvars + 0x37C) = 1.0f;
            *(f32 *)(pvars + 0x118) = leap_rise;
            moby_set_state(moby, 0x1B, 8);
            moby_anim_cut(moby, tyhrranoid_three_eyed_leap_sequence, (s32)tyhrranoid_three_eyed_leap_takeoff_frame);
            return 1;
        }
    }
    goal = pvars + 0x320;
    if (vec_distance_xy(moby + 0x10, goal) <= 0.5f) {
        if (*(s32 *)(pvars + 0x308) != 0) {
            walker_turn_towards(moby, *(f32 *)(pvars + 0x36C));
        }
        if (tyhrranoid_three_eyed_target_behind_post(moby, pvars) != 0) {
            moby_set_state(moby, 0x12, -1);
        } else {
            moby_set_state(moby, 0xD, -1);
        }
        return 1;
    }
    if (*(s32 *)(pvars + 0x4E4) == 0) {
        goal = pvars + 0x410;
        nav_goal_update(moby, goal, 0, 0);
        walker_step_facing_point(moby, goal);
        if (*(f32 *)(pvars + 0x120) < *(f32 *)(pvars + 0x98) * 0.8f) {
            *(s32 *)(pvars + 0x450) = *(s32 *)(pvars + 0x450) + 1;
        }
    } else {
        walker_frame_move_to(moby, goal);
    }
    return 0;
}
/* localdecomp:end func_L04_003642B8 */

/* localdecomp:start func_L04_003649B8 */
extern s32 moby_state_entered();
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 rand_int(s32, s32);
extern void nav_goal_set_moby(void *, s32, void *);
extern void nav_goal_update(void *, void *, s32, s32);
extern void walker_step_facing_point(void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);

/* Chases the target along the navigation mesh. Once within 15 units and facing it to within 10
   degrees, switches to state 0xD and returns 1. */
s32 tyhrranoid_three_eyed_chase(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    if (moby_state_entered(moby) != 0) {
        walker_set_params(moby, 0.0064000003f, 0.120000005f, 0.010053097f, 0.25132743f);
        if (moby[0x43] != 3) {
            moby_anim_blend(moby, 3, 0, (rand_int(8, 14) * 5 + 2) / 6);
        }
        nav_goal_set_moby(moby, *(s32 *)(pvars + 0x230), pvars + 0x410);
    }
    if (*(s32 *)(pvars + 0x4E4) == 0) {
        *(s32 *)(pvars + 0x460) = *(s32 *)(pvars + 0x230);
        nav_goal_update(moby, pvars + 0x410, 0, 0);
        walker_step_facing_point(moby, pvars + 0x410);
    }
    if (*(f32 *)(pvars + 0x120) < *(f32 *)(pvars + 0x98) * 0.8f) {
        (*(s32 *)(pvars + 0x450))++;
    }
    if (*(s32 *)(pvars + 0x230) != *(s32 *)(pvars + 0x460)) {
        nav_goal_set_moby(moby, *(s32 *)(pvars + 0x230), pvars + 0x410);
    }
    if (vec_distance_xy(moby + 0x10, pvars + 0x220) < 15.0f
        && angle_between(*(f32 *)(moby + 0xF8), fast_atan2(*(f32 *)(pvars + 0x220) - *(f32 *)(moby + 0x10), *(f32 *)(pvars + 0x224) - *(f32 *)(moby + 0x14))) < 0.17453292f) {
        moby_set_state(moby, 0xD, -1);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L04_003649B8 */

/* localdecomp:start func_L04_00364B90 */
extern s32 moby_state_entered();
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 rand_int(s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void walker_frame_move_to(void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern s32 timer_tick(void *);
extern s32 level_current;

/* Runs straight ahead. Switches to state 0xD and returns 1 when the target is near and in front,
   or when the timer at +0x4E8 runs out. */
s32 tyhrranoid_three_eyed_run_forward(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 ahead;
    if (moby_state_entered(moby) != 0) {
        walker_set_params(moby, 0.0064000003f, 0.120000005f, 0.010053097f, 0.25132743f);
        if (moby[0x43] != 3) {
            moby_anim_blend(moby, 3, 0, (rand_int(8, 0xE) * 5 + 2) / 6);
        }
    }
    *(vu0_q *)&ahead = *(vu0_q *)(moby + 0xC0);
    vec_set_length(&ahead, &ahead, 2.0f);
    vec_add_ab(&ahead, &ahead, moby + 0x10);
    walker_frame_move_to(moby, &ahead);
    if (level_current != 0x16 && vec_distance_xy(moby + 0x10, pvars + 0x220) < 15.0f
        && angle_between(*(f32 *)(moby + 0xF8), fast_atan2(*(f32 *)(pvars + 0x220) - *(f32 *)(moby + 0x10), *(f32 *)(pvars + 0x224) - *(f32 *)(moby + 0x14))) < 0.17453292f) {
        moby_set_state(moby, 0xD, -1);
        return 1;
    }
    if (timer_tick(pvars + 0x4E8) != 0) {
        *(s32 *)(pvars + 0x4E8) = 1;
        moby_set_state(moby, 0xD, -1);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L04_00364B90 */

/* localdecomp:start func_L04_00364D38 */
extern s32 moby_state_entered();
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void matrix_to_angles(void *, void *);
extern f32 fast_atan2(f32, f32);
extern s32 walker_turn_towards(void *, f32);
extern void matrix_invert_rotation(void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_asin(f32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern void mat3_from_euler_vu0(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern s32 level_current;

/* Turns to face the target while playing the aiming animation; in the free-orientation mode
   (+0x4E4) on level 0x10 it also pitches toward it. Returns 2 when the animation ends and it
   switches to state 0xE. */
s32 tyhrranoid_three_eyed_take_aim(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 frame[3];
    vu0_v4 to_target;
    vu0_v4 turn_matrix[3];
    vu0_v4 angles;
    vu0_v4 current;
    f32 pitch;
    if (moby_state_entered(moby) != 0) {
        *(s32 *)(pvars + 0x124) = 0;
        if (moby[0x43] != 4) {
            moby_anim_blend(moby, 4, 0, 8);
        }
        if (*(s32 *)(pvars + 0x4E4) != 0) {
            matrix_to_angles(moby + 0xC0, moby + 0xF0);
        }
    }
    walker_turn_towards(moby, fast_atan2(*(f32 *)(pvars + 0x220) - *(f32 *)(moby + 0x10), *(f32 *)(pvars + 0x224) - *(f32 *)(moby + 0x14)));
    if (*(s32 *)(pvars + 0x4E4) != 0 && level_current == 0x10) {
        matrix_invert_rotation(frame, moby + 0xC0);
        vec_sub_ab(&to_target, pvars + 0x220, moby + 0x10);
        vec_rotate_by_matrix(&to_target, &to_target, frame);
        to_target.z = 0.0f;
        vec_set_length(&to_target, &to_target, 1.0f);
        pitch = fast_asin(to_target.y);
        {
            f32 y = *(f32 *)(pvars + 0x88);
            f32 z = *(f32 *)(pvars + 0x8C);
            f32 x = *(f32 *)(pvars + 0x84);
            current.x = 0.0f;
            angle_approach(&current, pitch, pvars + 0x124, x, y, z, 0);
        }
        qzero(&angles);
        angles.z = *(f32 *)(pvars + 0x124);
        mat3_from_euler_vu0(turn_matrix, &angles);
        matrix_multiply(moby + 0xC0, moby + 0xC0, turn_matrix);
    }
    if (moby[0x60] & 2) {
        moby_set_state(moby, 0xE, -1);
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L04_00364D38 */

/* localdecomp:start func_L04_00364EC0 */
extern s32 moby_state_entered();
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 fast_atan2(f32, f32);
extern s32 walker_turn_towards(void *, f32);
extern void matrix_invert_rotation(void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_asin(f32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern void mat3_from_euler_vu0(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern s32 timer_tick(void *);
extern s32 anim_frame_reached(void *, f32);
extern void alert_group_e81e0(s32, s32);
extern f32 vec_distance_xy(void *, void *);
extern void moby_joint_matrix(void *, s32, void *);
extern void moby_play_sound(s32, s32, void *);
extern void muzzle_flash_spawn(void *, void *, void *, f32);
extern void bolt_projectile_spawn(void *, void *, void *, s32, f32);
extern s32 level_current;
__asm__(".extern D_L04_001DD6E4, 4");
extern f32 tyhrranoid_three_eyed_shot_speed;

/* Attack state: tracks the target and fires a shot on animation frames 3, 7, 11 and 15, each
   angled lower by a different amount. Switches to the volley (0xF) or the melee attack (0x10)
   when that applies, returning 2. */
s32 tyhrranoid_three_eyed_burst_fire(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 ready;
    if (moby_state_entered(moby) != 0) {
        *(s32 *)(pvars + 0x124) = 0;
        *(s32 *)(pvars + 0x4AC) = 0x32;
        if (moby[0x43] != 5) {
            moby_anim_blend(moby, 5, 0, 8);
        }
    }
    walker_turn_towards(moby, fast_atan2(*(f32 *)(pvars + 0x220) - *(f32 *)(moby + 0x10), *(f32 *)(pvars + 0x224) - *(f32 *)(moby + 0x14)));
    if (*(s32 *)(pvars + 0x4E4) != 0) {
        {
            vu0_v4 m0[3];
            vu0_v4 d;
            vu0_v4 m1[3];
            vu0_v4 v;
            vu0_v4 w;
            f32 f;
            matrix_invert_rotation(m0, moby + 0xC0);
            vec_sub_ab(&d, pvars + 0x220, moby + 0x10);
            vec_rotate_by_matrix(&d, &d, m0);
            d.z = 0.0f;
            vec_set_length(&d, &d, 1.0f);
            f = fast_asin(d.y);
            {
                f32 y = *(f32 *)(pvars + 0x88);
                f32 z = *(f32 *)(pvars + 0x8C);
                f32 x = *(f32 *)(pvars + 0x84);
                w.x = 0.0f;
                angle_approach(&w, f, pvars + 0x124, x, y, z, 0);
            }
            qzero(&v);
            v.z = *(f32 *)(pvars + 0x124);
            mat3_from_euler_vu0(m1, &v);
            matrix_multiply(moby + 0xC0, moby + 0xC0, m1);
        }
    }
    if (moby[0x21] == 0xFF) {
        ready = 1;
    } else {
        ready = moby[0xBC] == 0;
        if (timer_tick(pvars + 0x4AC) == 0) {
            ready = 0;
        }
    }
    if (anim_frame_reached(moby, 16.0f) != 0 && moby[0x42] == 5 && moby_state_entered(moby) == 0 && ready != 0) {
        if (moby[0x21] != 0xFF) {
            alert_group_e81e0(moby[0x21], 1);
        }
        moby_set_state(moby, 0xF, -1);
        return 2;
    }
    if (level_current != 0x10 && level_current != 0xD && ready != 0
        && (anim_frame_reached(moby, 3.0f) != 0 || anim_frame_reached(moby, 7.0f) != 0
            || anim_frame_reached(moby, 11.0f) != 0 || anim_frame_reached(moby, 15.0f) != 0)
        && moby[0x42] == 5) {
        vu0_v4 v;
        vu0_v4 m[4];
        vu0_v4 a;
        vu0_v4 b;
        moby_joint_matrix(*(void **)(pvars + 0x2FC), 0, m);
        moby_play_sound(0, 0, moby);
        a = m[3];
        b = m[0];
        muzzle_flash_spawn(moby, &a, &b, 0.649999976f);
        vec_set_length(&v, &m[0], tyhrranoid_three_eyed_shot_speed * 0.0200000014f);
        if (anim_frame_reached(moby, 3.0f) != 0) {
            v.z -= 0.200000003f;
        }
        if (anim_frame_reached(moby, 7.0f) != 0) {
            v.z -= 0.150000006f;
        }
        if (anim_frame_reached(moby, 11.0f) != 0) {
            v.z -= 0.100000001f;
        }
        if (anim_frame_reached(moby, 15.0f) != 0) {
            v.z -= 0.0500000007f;
        }
        bolt_projectile_spawn(moby, &v, &m[3], 1, 1.0f);
    }
    if (vec_distance_xy(moby + 0x10, pvars + 0x220) < 2.5f && ready == 0 && *(s32 *)(pvars + 0x4E4) == 0) {
        moby_set_state(moby, 0x10, -1);
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L04_00364EC0 */

/* localdecomp:start func_L04_003652B8 */
extern s32 moby_state_entered();
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 moby_anim_frame_number(void *);
extern void moby_point_position(void *, s32, void *);
extern s32 ball_damage_pushed(void *, f32, void *, s32, f32, f32, s32, s32, s32);

/* Melee attack: between animation frames 14 and 19 damages along two points, one on the gun and
   one on the body. Returns 2 when the animation ends and it switches to state 0xD. */
s32 tyhrranoid_three_eyed_melee(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 body_point;
    vu0_v4 gun_point;
    f32 frame;
    if (moby_state_entered(moby) != 0 && moby[0x43] != 0x16) {
        moby_anim_blend(moby, 0x16, 0, 5);
    }
    frame = moby_anim_frame_number(moby);
    if (14.0f <= frame && frame < 19.0f && moby[0x42] == 0x16) {
        moby_point_position(*(void **)(pvars + 0x2FC), 0, &gun_point);
        moby_point_position(moby, 0, &body_point);
        ball_damage_pushed(moby, 0.5f, &gun_point, 1, pvars[0x45], 1.0f, 0, 1, 0);
        ball_damage_pushed(moby, 0.5f, &body_point, 1, pvars[0x45], 1.0f, 0, 1, 0);
    }
    if (moby[0x60] & 2) {
        moby_set_state(moby, 0xD, -1);
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L04_003652B8 */

/* localdecomp:start func_L04_00365438 */
extern s32 moby_state_entered();
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 rand_int(s32, s32);
extern s32 anim_frame_reached(void *, f32);
extern void tyhrranoid_three_eyed_volley_fire(u8 *, u8 *, s32, s32);
extern void alert_group_e81e0(s32, s32);
extern s32 rand_below(s32);
__asm__(".extern D_L04_001DD6E8, 4");
extern f32 tyhrranoid_three_eyed_volley_shot_frames[] __attribute__((section(".sdata")));
extern u8 *shape_group_table;

/* Fires a volley of up to four shots, one as each animation frame in a table is reached. When
   the animation ends, picks the next state and returns 2. */
s32 tyhrranoid_three_eyed_volley(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 shot;
    u8 *area;
    if (moby_state_entered(moby) != 0) {
        if (moby[0x43] != 6) {
            moby_anim_blend(moby, 6, 0, (rand_int(4, 10) * 5 + 2) / 6);
        }
        *(s32 *)(pvars + 0x368) = -1;
        do { } while (0); /* an empty (compiled-out) macro */
    }
    for (shot = *(s32 *)(pvars + 0x368); shot < 4; shot++) {
        if (anim_frame_reached(moby, tyhrranoid_three_eyed_volley_shot_frames[shot]) != 0 && moby[0x42] == 6) {
            *(s32 *)(pvars + 0x368) = shot;
            tyhrranoid_three_eyed_volley_fire(moby, pvars, shot, 4);
        }
    }
    if (moby[0x60] & 2) {
        if (moby[0x21] != 0xFF) {
            alert_group_e81e0(moby[0x21], 0);
        }
        if (*(s32 *)(pvars + 0x38C) != -1 && (area = shape_group_table + *(s32 *)(pvars + 0x38C) * 0x30, *(s16 *)(area + 0x32) != 0)) {
            moby_set_state(moby, 10, -1);
        }
        if (moby[0x95] == 4) {
            moby_set_state(moby, 10, -1);
        }
        if (rand_below(3) != 0 || *(s32 *)(pvars + 0x38C) == -1) {
            moby_set_state(moby, 0x11, -1);
        }
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L04_00365438 */

/* localdecomp:start func_L04_003655E8 */
extern s32 moby_state_entered();
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern s32 anim_frame_reached(void *, f32);
extern s32 tyhrranoid_three_eyed_target_behind_post(u8 *, u8 *);
extern f32 vec_distance_xy(void *, void *);
extern u8 *shape_group_table;
extern s32 level_current;

/* Plays a pause animation; after frame 50 moves on to repositioning, chasing or aiming, and
   returns 2. */
s32 tyhrranoid_three_eyed_recover(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *area;
    if (moby_state_entered(moby) != 0) {
        if (moby[0x43] != 0x13) {
            moby_anim_blend(moby, 0x13, 0, (rand_int(6, 10) * 5 + 2) / 6);
        }
        *(f32 *)(moby + 0x48) = rand_range(0.899999976f, 1.5f);
    }
    if (anim_frame_reached(moby, 50.0f) != 0) {
        if (*(s32 *)(pvars + 0x304) != -1 || tyhrranoid_three_eyed_target_behind_post(moby, pvars) != 0) {
            moby_set_state(moby, 0xA, -1);
            if (vec_distance_xy(moby + 0x10, pvars + 0x320) != 0.0f) {
                if (moby[0x43] != 4) {
                    moby_anim_blend(moby, 4, 0, 0xC);
                }
                moby_set_state(moby, 0xD, -1);
            }
        } else if (*(s32 *)(pvars + 0x38C) != -1
            && (area = shape_group_table + *(s32 *)(pvars + 0x38C) * 0x30, *(s16 *)(area + 0x32) != 0)) {
            moby_set_state(moby, 0xA, -1);
        } else {
            moby_set_state(moby, 0xB, -1);
            if (vec_distance_xy(moby + 0x10, pvars + 0x220) < 17.0f) {
                if (moby[0x43] != 4) {
                    moby_anim_blend(moby, 4, 0, 8);
                }
                moby_set_state(moby, 0xD, -1);
            }
        }
        if (moby[0x95] == 4) {
            moby_set_state(moby, 0xA, -1);
        }
        if (*(s32 *)(pvars + 0x4E8) != 0 || (level_current == 0x10 && *(s32 *)(pvars + 0x4E4) != 0)) {
            moby_set_state(moby, 0xD, -1);
        }
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L04_003655E8 */

/* localdecomp:start func_L04_00365818 */
extern s32 moby_state_entered();
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 walker_turn_towards(void *, f32);
extern f32 vec3_dot(void *, void *);

/* Turns to the firing post's facing. Once aligned, starts stepping out to one side (state 0x13
   or 0x16; in mode 2 the side nearer the target) and returns 2. */
s32 tyhrranoid_three_eyed_face_post(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 to_target;
    s32 side;
    if (moby_state_entered(moby) != 0 && moby[0x43] != 3) {
        moby_anim_blend(moby, 3, 0, 5);
    }
    walker_turn_towards(moby, *(f32 *)(pvars + 0x36C));
    if (*(f32 *)(moby + 0xF8) == *(f32 *)(pvars + 0x36C)) {
        side = *(s32 *)(pvars + 0x308);
        if (side == 2) {
            vec_sub_ab(&to_target, pvars + 0x220, pvars + 0x320);
            side = 0.0f < vec3_dot(&to_target, pvars + 0x330) ? -1 : 1;
        }
        if (side == 1) {
            moby_set_state(moby, 0x13, -1);
        } else {
            moby_set_state(moby, 0x16, -1);
        }
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L04_00365818 */

/* localdecomp:start func_L04_00365910 */
extern s32 moby_state_entered();
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 rand_int(s32, s32);
extern f32 moby_anim_frame_number(void *);
extern void tyhrranoid_three_eyed_guard_move(u8 *, u8 *, f32);
__asm__(".extern D_L04_001DD6D0, 4");
__asm__(".extern D_L04_001DD6D4, 4");
extern f32 tyhrranoid_three_eyed_lean_out_speed;
extern f32 tyhrranoid_three_eyed_lean_out_accel;

/* Steps out from the firing post to the negative side while facing the target. Returns 2 when
   the animation ends and it switches to state 0x14. Probably leaning out from cover. */
s32 tyhrranoid_three_eyed_step_out_negative(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 frame;
    if (moby_state_entered(moby) != 0) {
        walker_set_params(moby, tyhrranoid_three_eyed_lean_out_accel * 0.00040000002f, tyhrranoid_three_eyed_lean_out_speed * 0.020000001f, 0.010053097f, 0.25132743f);
        if (moby[0x43] != 0xB) {
            moby_anim_blend(moby, 0xB, 0, (rand_int(6, 0xC) * 5 + 2) / 6);
        }
        if ((*(u16 *)(moby + 0x34) & 0x8000) && moby[0x43] != 7) {
            moby_anim_blend(moby, 7, 0, (rand_int(6, 0xC) * 5 + 2) / 6);
        }
    }
    frame = moby_anim_frame_number(moby);
    if (3.0f < frame && frame < 12.0f) {
        tyhrranoid_three_eyed_guard_move(moby, pvars, -1.0f);
    }
    if (moby[0x60] & 2) {
        moby_set_state(moby, 0x14, -1);
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L04_00365910 */

/* localdecomp:start func_L04_00365A98 */
extern s32 moby_state_entered();
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_joint_matrix(void *, s32, void *);
extern s32 anim_frame_reached(void *, f32);
extern void tyhrranoid_three_eyed_volley_fire(u8 *, u8 *, s32, s32);
__asm__(".extern D_L04_001DD708, 4");
extern f32 tyhrranoid_three_eyed_negative_lean_shot_frames[] __attribute__((section(".sdata")));

/* Fires up to six shots on table-driven animation frames after stepping to the negative side,
   then switches to state 0x15 and returns 2. */
s32 tyhrranoid_three_eyed_fire_negative_side(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 gun_matrix[16];
    s32 shot;
    if (moby_state_entered(moby) != 0) {
        moby_joint_matrix(*(void **)(pvars + 0x2FC), 0, gun_matrix);
        if (moby[0x43] != 0xD) {
            moby_anim_blend(moby, 0xD, 0, 0);
        }
        if ((*(u16 *)(moby + 0x34) & 0x8000) && moby[0x43] != 9) {
            moby_anim_blend(moby, 9, 0, 0);
        }
        *(s32 *)(pvars + 0x368) = -1;
    }
    for (shot = *(s32 *)(pvars + 0x368); shot < 6; shot++) {
        if (anim_frame_reached(moby, tyhrranoid_three_eyed_negative_lean_shot_frames[shot]) != 0) {
            *(s32 *)(pvars + 0x368) = shot;
            tyhrranoid_three_eyed_volley_fire(moby, pvars, shot, 6);
        }
    }
    if (moby[0x60] & 2) {
        moby_set_state(moby, 0x15, -1);
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L04_00365A98 */

/* localdecomp:start func_L04_00365BC0 */
extern s32 moby_state_entered();
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 moby_anim_frame_number(void *);
extern f32 fast_atan2(f32, f32);
extern s32 walker_step_with_params(void *, void *, s32, f32, f32, f32, f32);
extern s32 tyhrranoid_three_eyed_target_behind_post(u8 *, u8 *);
__asm__(".extern D_L04_001DD6D8, 4");
__asm__(".extern D_L04_001DD6DC, 4");
extern f32 tyhrranoid_three_eyed_lean_back_speed;
extern f32 tyhrranoid_three_eyed_lean_back_accel;

/* Steps back to the firing post from the negative side. When the animation ends, switches to
   state 0xD or 0x12 and returns 2. */
s32 tyhrranoid_three_eyed_step_back_negative(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 frame;
    if (moby_state_entered(moby) != 0) {
        walker_set_params(moby, tyhrranoid_three_eyed_lean_back_accel * 0.00040000002f, tyhrranoid_three_eyed_lean_back_speed * 0.020000001f, 0.010053097f, 0.25132743f);
        *(f32 *)(pvars + 0xA4) = 0.0f;
        if (moby[0x43] != 0xE) {
            moby_anim_blend(moby, 0xE, 0, 4);
        }
        if ((*(u16 *)(moby + 0x34) & 0x8000) && moby[0x43] != 0xA) {
            moby_anim_blend(moby, 0xA, 0, 4);
        }
    }
    frame = moby_anim_frame_number(moby);
    if (12.0f < frame && frame < 19.0f) {
        walker_step_with_params(moby, pvars + 0x320, 0x10, fast_atan2(*(f32 *)(pvars + 0x320) - *(f32 *)(moby + 0x10), *(f32 *)(pvars + 0x324) - *(f32 *)(moby + 0x14)), -1.0f, -1.0f, -1.0f);
    }
    if (moby[0x60] & 2) {
        *(f32 *)(pvars + 0xA4) = 0.5f;
        if (0.5f < *(f32 *)(pvars + 0x13C) || tyhrranoid_three_eyed_target_behind_post(moby, pvars) == 0) {
            moby_set_state(moby, 0xD, -1);
        } else {
            moby_set_state(moby, 0x12, -1);
        }
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L04_00365BC0 */

/* localdecomp:start func_L04_00365D80 */
extern s32 moby_state_entered();
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 rand_int(s32, s32);
extern f32 moby_anim_frame_number(void *);
extern void tyhrranoid_three_eyed_guard_move(u8 *, u8 *, f32);
__asm__(".extern D_L04_001DD6D0, 4");
__asm__(".extern D_L04_001DD6D4, 4");
extern f32 tyhrranoid_three_eyed_lean_out_speed;
extern f32 tyhrranoid_three_eyed_lean_out_accel;

/* Steps out from the firing post to the positive side while facing the target. Returns 2 when
   the animation ends and it switches to state 0x17. */
s32 tyhrranoid_three_eyed_step_out_positive(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 frame;
    if (moby_state_entered(moby) != 0) {
        walker_set_params(moby, tyhrranoid_three_eyed_lean_out_accel * 0.00040000002f, tyhrranoid_three_eyed_lean_out_speed * 0.020000001f, 0.010053097f, 0.25132743f);
        if (moby[0x43] != 7) {
            moby_anim_blend(moby, 7, 0, (rand_int(6, 0xC) * 5 + 2) / 6);
        }
        if ((*(u16 *)(moby + 0x34) & 0x8000) && moby[0x43] != 0xB) {
            moby_anim_blend(moby, 0xB, 0, (rand_int(6, 0xC) * 5 + 2) / 6);
        }
    }
    frame = moby_anim_frame_number(moby);
    if (3.0f < frame && frame < 12.0f) {
        tyhrranoid_three_eyed_guard_move(moby, pvars, 1.0f);
    }
    if (moby[0x60] & 2) {
        moby_set_state(moby, 0x17, -1);
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L04_00365D80 */

/* localdecomp:start func_L04_00365F08 */
extern s32 moby_state_entered();
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_joint_matrix(void *, s32, void *);
extern s32 anim_frame_reached(void *, f32);
extern void tyhrranoid_three_eyed_volley_fire(u8 *, u8 *, s32, s32);
__asm__(".extern D_L04_001DD720, 4");
extern f32 tyhrranoid_three_eyed_positive_lean_shot_frames[] __attribute__((section(".sdata")));

/* Fires up to six shots on table-driven animation frames after stepping to the positive side,
   then switches to state 0x18 and returns 2. */
s32 tyhrranoid_three_eyed_fire_positive_side(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 gun_matrix[16];
    s32 shot;
    if (moby_state_entered(moby) != 0) {
        moby_joint_matrix(*(void **)(pvars + 0x2FC), 0, gun_matrix);
        if (moby[0x43] != 9) {
            moby_anim_blend(moby, 9, 0, 0);
        }
        if ((*(u16 *)(moby + 0x34) & 0x8000) && moby[0x43] != 0xD) {
            moby_anim_blend(moby, 0xD, 0, 0);
        }
        *(s32 *)(pvars + 0x368) = -1;
    }
    for (shot = *(s32 *)(pvars + 0x368); shot < 6; shot++) {
        if (anim_frame_reached(moby, tyhrranoid_three_eyed_positive_lean_shot_frames[shot]) != 0) {
            *(s32 *)(pvars + 0x368) = shot;
            tyhrranoid_three_eyed_volley_fire(moby, pvars, shot, 6);
        }
    }
    if (moby[0x60] & 2) {
        moby_set_state(moby, 0x18, -1);
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L04_00365F08 */

/* localdecomp:start func_L04_00366030 */
extern s32 moby_state_entered();
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 moby_anim_frame_number(void *);
extern f32 fast_atan2(f32, f32);
extern s32 walker_step_with_params(void *, void *, s32, f32, f32, f32, f32);
extern s32 tyhrranoid_three_eyed_target_behind_post(u8 *, u8 *);
extern s32 walker_turn_towards(void *, f32);
__asm__(".extern D_L04_001DD6D8, 4");
__asm__(".extern D_L04_001DD6DC, 4");
extern f32 tyhrranoid_three_eyed_lean_back_speed;
extern f32 tyhrranoid_three_eyed_lean_back_accel;

/* Steps back to the firing post from the positive side, turning to the post's facing. When the
   animation ends, switches to state 0xD or 0x12 and returns 2. */
s32 tyhrranoid_three_eyed_step_back_positive(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 frame;
    if (moby_state_entered(moby) != 0) {
        walker_set_params(moby, tyhrranoid_three_eyed_lean_back_accel * 0.00040000002f, tyhrranoid_three_eyed_lean_back_speed * 0.020000001f, 0.010053097f, 0.25132743f);
        *(f32 *)(pvars + 0xA4) = 0.0f;
        if (moby[0x43] != 0xA) {
            moby_anim_blend(moby, 0xA, 0, 4);
        }
        if ((*(u16 *)(moby + 0x34) & 0x8000) && moby[0x43] != 0xE) {
            moby_anim_blend(moby, 0xE, 0, 4);
        }
    }
    frame = moby_anim_frame_number(moby);
    if (12.0f < frame && frame < 19.0f) {
        walker_step_with_params(moby, pvars + 0x320, 0x10, fast_atan2(*(f32 *)(pvars + 0x320) - *(f32 *)(moby + 0x10), *(f32 *)(pvars + 0x324) - *(f32 *)(moby + 0x14)), -1.0f, -1.0f, -1.0f);
        walker_turn_towards(moby, *(f32 *)(pvars + 0x36C));
    }
    if (moby[0x60] & 2) {
        *(f32 *)(pvars + 0xA4) = 0.5f;
        if (0.5f < *(f32 *)(pvars + 0x13C) || tyhrranoid_three_eyed_target_behind_post(moby, pvars) == 0) {
            moby_set_state(moby, 0xD, -1);
        } else {
            moby_set_state(moby, 0x12, -1);
        }
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L04_00366030 */

/* localdecomp:start func_L04_00366200 */
extern s32 moby_state_entered();
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern s32 walker_jump_step(void *, f32, f32, f32);
extern void walker_step_in_place(void *);
extern f32 moby_anim_frame_number(void *);
extern s32 anim_frame_reached(void *, f32);
__asm__(".extern D_L04_001DD738, 4");
__asm__(".extern D_L04_001DD73C, 4");
__asm__(".extern D_L04_001DD740, 4");
__asm__(".extern D_L04_001DD744, 4");
__asm__(".extern D_L04_001DD754, 4");
__asm__(".extern D_L04_001DD758, 4");
__asm__(".extern D_L04_001DD75C, 4");
__asm__(".extern D_L04_001DD760, 4");
extern s32 tyhrranoid_three_eyed_leap_sequence;
extern f32 tyhrranoid_three_eyed_leap_takeoff_frame;
extern f32 tyhrranoid_three_eyed_leap_apex_frame;
extern f32 tyhrranoid_three_eyed_leap_land_frame;
extern f32 tyhrranoid_three_eyed_air_grow_rate;
extern f32 tyhrranoid_three_eyed_air_drag;
extern f32 tyhrranoid_three_eyed_air_gravity_switch_speed;
extern f32 tyhrranoid_three_eyed_air_fade_in_rate;

/* Flying leap or launch: the enemy and its gun grow to full size and fade in while falling. On
   landing it resumes normal behavior and returns 1; otherwise 0. */
s32 tyhrranoid_three_eyed_airborne(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *launcher;
    u8 *gun;
    u8 *gun_fade;
    u8 alpha;
    f32 rise_limit;
    s32 new_alpha;
    f32 rise_speed;
    f32 drag;
    if (moby_state_entered(moby) != 0) {
        *(f32 *)(pvars + 0x1BC) = *(f32 *)(pvars + 0x1B8) = 2.0f;
    }
    if (*(f32 *)(pvars + 0x37C) < 1.0f) {
        *(f32 *)(pvars + 0x37C) += tyhrranoid_three_eyed_air_grow_rate * 0.0200000014f;
        if (1.0f < *(f32 *)(pvars + 0x37C)) {
            *(f32 *)(pvars + 0x37C) = 1.0f;
        }
        *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * *(f32 *)(pvars + 0x37C);
        gun = *(u8 **)(pvars + 0x2FC);
        if (gun != 0) {
            *(f32 *)(gun + 0x2C) = *(f32 *)(*(u8 **)(gun + 0x24) + 0x24) * *(f32 *)(pvars + 0x37C);
        }
    }
    alpha = moby[0x23];
    if (alpha < 0x7F) {
        new_alpha = alpha + (s32)(tyhrranoid_three_eyed_air_fade_in_rate * 0.0200000014f * 127.0f);
        *(s8 *)(moby + 0x23) = new_alpha;
        if (*(s8 *)(moby + 0x23) < 0) {
            moby[0x23] = 0x7F;
        }
        if (moby[0x23] == 0x7F) {
            *(u16 *)(moby + 0x34) &= 0xD7FF;
        }
        gun_fade = *(u8 **)(pvars + 0x2FC);
        if (gun_fade != 0) {
            gun_fade[0x23] = moby[0x23];
            gun_fade = *(u8 **)(pvars + 0x2FC);
            if (gun_fade[0x23] == 0x7F) {
                *(u16 *)(gun_fade + 0x34) &= 0xD7FF;
            }
        }
    }
    drag = (tyhrranoid_three_eyed_air_drag - 1.0f) * 1.20000005f + 1.0f;
    rise_speed = *(f32 *)(pvars + 0x118);
    *(f32 *)(pvars + 0x118) = 0.0f;
    *(f32 *)(pvars + 0x120) *= drag;
    vec_set_length(pvars + 0x110, pvars + 0x110, *(f32 *)(pvars + 0x120));
    rise_limit = tyhrranoid_three_eyed_air_gravity_switch_speed * 0.0200000014f;
    *(f32 *)(pvars + 0x118) = rise_speed;
    *(f32 *)(pvars + 0x9C) = 0.0160000008f;
    if (rise_limit < rise_speed) {
        *(f32 *)(pvars + 0x9C) = 0.00400000019f;
    }
    if (*(u8 **)(pvars + 0x378) != 0) {
        *(s32 *)(*(u8 **)(pvars + 0x378) + 0x98) = 0;
    }
    if (walker_jump_step(moby, tyhrranoid_three_eyed_leap_takeoff_frame, tyhrranoid_three_eyed_leap_apex_frame, tyhrranoid_three_eyed_leap_land_frame) != 0) {
        *(f32 *)(moby + 0x48) = 1.0f;
        walker_step_in_place(moby);
        *(f32 *)(pvars + 0x1BC) = 0.75f;
        *(f32 *)(pvars + 0x1B8) = 0.200000003f;
        *(f32 *)(pvars + 0x9C) = 0.00800000038f;
        if (*(s32 *)(pvars + 0x380) != 0) {
            moby_set_state(moby, 0xA, -1);
        } else {
            moby_set_state(moby, 1, 1);
            if (moby[0x43] != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
            if (*(s32 *)(pvars + 0x310) != -1) {
                moby_set_state(moby, 5, 6);
            } else if (*(s32 *)(pvars + 0x300) != -1) {
                moby_set_state(moby, 2, -1);
            } else if (*(s32 *)(pvars + 0x318) == 0) {
                moby_set_state(moby, 4, -1);
            }
        }
        if (*(s32 *)(pvars + 0x30C) != -1) {
            moby_set_state(moby, 9, -1);
        }
        launcher = *(u8 **)(pvars + 0x378);
        if (launcher != 0) {
            *(s32 *)(launcher + 0x98) = *(s32 *)(*(u8 **)(launcher + 0x24) + 0x10);
        }
        return 1;
    }
    if (tyhrranoid_three_eyed_leap_land_frame < moby_anim_frame_number(moby)) {
        *(f32 *)(pvars + 0x1BC) = 0.75f;
        *(f32 *)(pvars + 0x1B8) = 0.200000003f;
    }
    launcher = *(u8 **)(pvars + 0x378);
    if (launcher != 0) {
        *(s32 *)(launcher + 0x98) = *(s32 *)(*(u8 **)(launcher + 0x24) + 0x10);
    }
    if (anim_frame_reached(moby, 18.0f) != 0 && moby[0x42] == tyhrranoid_three_eyed_leap_sequence) {
        *(f32 *)(moby + 0x18) = *(f32 *)(pvars + 0x100);
        qzero(pvars + 0x110);
    }
    return 0;
}
/* localdecomp:end func_L04_00366200 */

/* localdecomp:start func_L04_003665C0 */
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);

/* When the current animation ends, goes back to idle or patrol behavior and returns 1. */
s32 tyhrranoid_three_eyed_finish_reaction(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    if (moby[0x60] & 2) {
        moby_set_state(moby, 1, 1);
        if (moby[0x43] != 0) {
            moby_anim_blend(moby, 0, 0, 0);
        }
        if (*(long *)(pvars + 0x310) != -1) {
            moby_set_state(moby, 5, 6);
        } else if (*(s32 *)(pvars + 0x300) != -1) {
            moby_set_state(moby, 2, -1);
        } else if (*(s32 *)(pvars + 0x318) == 0) {
            moby_set_state(moby, 4, -1);
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L04_003665C0 */

/* localdecomp:start func_L04_00366690 */
extern s32 moby_state_entered();
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void nav_goal_set_point(void *, void *, void *);
extern void nav_goal_update(void *, void *, s32, s32);
extern void walker_step_facing_point(void *, void *);
extern f32 vec_distance_xy(void *, void *);

/* Walks back to the start point (+0x490). Within half a unit switches to state 8 and returns 1. */
s32 tyhrranoid_three_eyed_return_to_start(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 start;
    if (moby_state_entered(moby) != 0) {
        if (moby[0x43] != 2) {
            moby_anim_blend(moby, 2, 0, 8);
        }
        walker_set_params(moby, 0.0024f, 0.040000003f, 0.010053097f, 0.25132743f);
        *(vu0_q *)&start = *(vu0_q *)(pvars + 0x490);
        nav_goal_set_point(moby, &start, pvars + 0x410);
    }
    if (*(s32 *)(pvars + 0x4E4) == 0) {
        nav_goal_update(moby, pvars + 0x410, 0, 0);
        walker_step_facing_point(moby, pvars + 0x410);
    }
    if (vec_distance_xy(moby + 0x10, pvars + 0x490) < 0.5f) {
        moby_set_state(moby, 8, -1);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L04_00366690 */

/* localdecomp:start func_L04_003667B0 */
void moby_anim_blend(void *, s32, s32, s32);
s32 moby_state_entered();

/* Stands in the idle animation; always returns 0. */
s32 tyhrranoid_three_eyed_stand_idle(void *moby) {
    if ((moby_state_entered() != 0) && ((*(u8 *)((u8 *)moby + 0x43)) != 0)) {
        moby_anim_blend(moby, 0, 0, 8);
    }
    return 0;
}
/* localdecomp:end func_L04_003667B0 */
