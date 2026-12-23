#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "names/variants/levels/09_tyhrranosis/enemies/boss_fire_bolts.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L09_003BE330.c, which this file was cut from */
extern s32 timer_tick_short(void *);

/* localdecomp:start func_L09_003BE910 */
extern u8 *moby_array;
__asm__(".extern D_L09_001E009C, 16");
extern s32 timer_tick_short(void *);
extern void moby_point_position(void *, s32, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern void dir_from_angles(void *, f32, f32, f32);
extern s32 moby_play_sound(s32, s32, void *);
extern void bolt_shot_spawn(u8 *, f32 *, f32 *, f32, u8);
typedef struct {
    u8 pad[0xD0];
    f32 v[4];
} HeroAimTarget;
extern HeroAimTarget hero;

/* When the cooldown has expired, fires a bolt from one of the weapon's barrels, or both spread
   25 degrees apart, towards the aim point or along the barrel, pitched towards the hero. */
void boss_fire_bolts(u8 *boss, s32 both_barrels, f32 *aim_point) {
    u8 *pvars = *(u8 **)(boss + 0x68);
    u8 *weapon = moby_array + (*(s32 *)(pvars + 0xCD0) << 8);
    f32 muzzle[4];
    f32 barrel_tip[4];
    f32 direction[4];
    f32 yaw;
    s32 i;
    s32 full_push;
    if (timer_tick_short(pvars + 0xD36) == 0)
        return;
    i = 0;
    full_push = aim_point != 0;
    for (; i < (both_barrels ? 2 : 1); i++) {
        moby_point_position(weapon, i == 0 ? 9 : 0xD, muzzle);
        moby_point_position(weapon, i == 0 ? 0xA : 0xE, barrel_tip);
        if (aim_point == 0) {
            if (both_barrels != 0) {
                yaw = angle_add(fast_atan2(barrel_tip[0] - muzzle[0], barrel_tip[1] - muzzle[1]),
                                    i == 0 ? -0.43633232f : 0.43633232f);
            } else {
                yaw = fast_atan2(barrel_tip[0] - muzzle[0], barrel_tip[1] - muzzle[1]);
            }
        } else {
            yaw = fast_atan2(aim_point[0] - muzzle[0], aim_point[1] - muzzle[1]);
        }
        dir_from_angles(direction, 1.2f, yaw,
                      fast_atan2(vec_distance_xy(barrel_tip, hero.v), hero.v[2] - barrel_tip[2]));
        if (*(s16 *)(pvars + 0xD5A) == -1)
            *(s16 *)(pvars + 0xD5A) = moby_play_sound(0, 4, weapon);
        bolt_shot_spawn(boss, barrel_tip, direction, pvars[0x46], full_push);
    }
    *(s16 *)(pvars + 0xD36) = 2;
}
/* localdecomp:end func_L09_003BE910 */

/* localdecomp:start func_L09_003BEB30 */
extern u8 *moby_array;
__asm__(".extern D_L09_001E009C, 16");
extern u8 camera_transform_tyhrranosis[];
__asm__(".extern D_L09_001E2B80, 16");
extern void boss_plan_route(u8 *, s32, s32, s32, s32);
extern s32 rand_int(s32, s32);

/* Starts a move towards the hero: plans the route, sets random reroute and attack timers and, if
   no moby holds the camera focus, gives it to the boss. Always returns 1. */
s32 boss_start_chase(u8 *boss, s32 path_ids, s32 path_count, s32 links, s32 a4) {
    u8 *pvars = *(u8 **)(boss + 0x68);
    u8 *weapon = moby_array + (*(s32 *)(pvars + 0xCD0) << 8);
    u8 *camera;
    pvars[0xD42] &= ~1;
    boss_plan_route(boss, path_ids, path_count, links, 0);
    *(s16 *)(pvars + 0xD38) = (f32)rand_int(5, 10) * 50.0f;
    *(s16 *)(pvars + 0xD30) = (f32)rand_int(15, 25) * 50.0f;
    *(s16 *)(pvars + 0xD34) = 0;
    pvars[0xD40] = 0;
    camera = camera_transform_tyhrranosis;
    if (*(u8 **)(camera + 0x144) == weapon)
        *(u8 **)(camera + 0x144) = 0;
    if (*(u8 **)(camera + 0x144) == 0) {
        *(u8 **)(camera + 0x144) = boss;
        *(s32 *)(camera + 0x148) = 0;
    }
    return 1;
}
/* localdecomp:end func_L09_003BEB30 */

/* localdecomp:start func_L09_003BEC20 */
extern u8 *moby_array;
__asm__(".extern D_L09_001E009C, 16");
extern u8 camera_transform_tyhrranosis[];
__asm__(".extern D_L09_001E2B80, 16");
extern void boss_plan_route(u8 *, s32, s32, s32, s32);
extern s32 rand_int(s32, s32);

/* Starts a move with the given route mode, marks the boss as retreating, sets random timers and,
   if no moby holds the camera focus, gives it to the weapon. Always returns 1. */
s32 boss_start_retreat(u8 *boss, s32 path_ids, s32 path_count, s32 links, s32 mode) {
    u8 *pvars = *(u8 **)(boss + 0x68);
    u8 *weapon = moby_array + (*(s32 *)(pvars + 0xCD0) << 8);
    u8 *camera;
    pvars[0xD42] &= ~1;
    boss_plan_route(boss, path_ids, path_count, links, mode);
    *(s16 *)(pvars + 0xD38) = (f32)rand_int(5, 10) * 50.0f;
    *(s16 *)(pvars + 0xD30) = (f32)rand_int(15, 25) * 50.0f;
    *(s16 *)(pvars + 0xD34) = 0;
    pvars[0xD40] = 1;
    camera = camera_transform_tyhrranosis;
    if (*(u8 **)(camera + 0x144) == boss)
        *(u8 **)(camera + 0x144) = 0;
    if (*(u8 **)(camera + 0x144) == 0) {
        *(u8 **)(camera + 0x144) = weapon;
        *(s32 *)(camera + 0x148) = 0;
    }
    return 1;
}
/* localdecomp:end func_L09_003BEC20 */

/* localdecomp:start func_L09_003BED10 */
extern u8 *moby_array;
__asm__(".extern D_L09_001E009C, 16");
extern u8 camera_transform_tyhrranosis[];
__asm__(".extern D_L09_001E2B80, 16");
extern void moby_set_state(void *, s32, s32);
extern void moby_set_phase(u8 *, u8);

/* Ends state 11: moves on to the next fight stage (sub-state plus one) with state 1. Returns 1
   if the boss was in state 11, else 0. */
s32 boss_advance_stage(u8 *boss) {
    u8 *pvars;
    u8 *camera;
    u8 *weapon;
    s32 weapon_index;
    if (boss[0x20] != 11)
        return 0;
    pvars = *(u8 **)(boss + 0x68);
    weapon_index = *(s32 *)(pvars + 0xCD0);
    camera = camera_transform_tyhrranosis;
    weapon = moby_array + (weapon_index << 8);
    pvars[0xD40] = 0;
    if (*(u8 **)(camera + 0x144) == weapon)
        *(u8 **)(camera + 0x144) = 0;
    if (*(u8 **)(camera + 0x144) == 0) {
        *(u8 **)(camera + 0x144) = boss;
        *(s32 *)(camera + 0x148) = 0;
    }
    moby_set_state(boss, 1, boss[0x95] + 1);
    moby_set_phase(boss, 0);
    return 1;
}
/* localdecomp:end func_L09_003BED10 */

/* localdecomp:start func_L09_003BEDA8 */
extern void moby_set_state(void *, s32, s32);
extern void moby_set_phase(u8 *, u8);
extern s32 timer_tick_short(void *);
extern void boss_replan_to_hero(u8 *, s32, s32, s32, s32);
extern void boss_follow_route(u8 *, s32, s32, s32, s32);
extern void boss_check_hero_near(u8 *, s32, s32, s32);

/* Runs one frame of a chase: starts an attack when one is requested, replans when the time limit
   (in units of 50 ticks, -1 for none) or reroute timer runs out, follows the next leg on
   arrival, and otherwise watches for the hero nearby. Returns 1. */
s32 boss_chase_update(u8 *boss, s32 path_ids, s32 path_count, s32 links, s32 time_limit) {
    u8 *pvars = *(u8 **)(boss + 0x68);
    if (pvars[0xD42] & 1) {
        pvars[0xD42] &= ~1;
        moby_set_state(boss, 0xC, -1);
        moby_set_phase(boss, 1);
    } else if (time_limit != -1 && (*(s16 *)(pvars + 0xD34))++ >= (s32)((f32)time_limit * 50.0f)) {
        boss_replan_to_hero(boss, path_ids, path_count, links, 0);
        moby_set_state(boss, 0xF, -1);
        moby_set_phase(boss, 1);
    } else if (timer_tick_short(pvars + 0xD38) != 0) {
        boss_replan_to_hero(boss, path_ids, path_count, links, 0);
    } else if (pvars[0xD42] & 2) {
        boss_follow_route(boss, path_ids, path_count, links, 0);
    } else {
        boss_check_hero_near(boss, path_ids, path_count, links);
    }
    return 1;
}
/* localdecomp:end func_L09_003BEDA8 */

/* localdecomp:start func_L09_003BEF00 */
/* PAL port of the NTSC-U match src/us/levels/func_L09_003BD680.c */
extern void moby_set_state(void *, s32, s32);
extern s32 timer_tick_short(void *);
extern f32 vec_distance_xy(void *, void *);

extern u8 hero_position[];

/* Runs one frame of the retreat along the route away from the hero. Returns 1 when the boss is
   ready to attack: the hero is more than 25 units away or 500 ticks have passed. A pending flag
   sends it to state 0xD instead. */
s32 boss_retreat_update(u8 *boss, s32 path_ids, s32 path_count, s32 links) {
    u8 *pvars = *(u8 **)(boss + 0x68);
    s16 *ticks = (s16 *)(pvars + 0xD34);

    if (*(unsigned long *)(pvars + 0xD40) & 0x50000) {
        pvars[0xD42] &= 0xFE;
        moby_set_state(boss, 0xD, -1);
        moby_set_phase(boss, 1);
        return 0;
    }
    if (timer_tick_short(pvars + 0xD38)) {
        boss_replan_to_hero(boss, path_ids, path_count, links, 1);
        return 0;
    }
    if (vec_distance_xy(boss + 0x10, hero_position) > 25.0f) {
        *ticks = 0;
        return 1;
    }
    if ((*ticks)++ >= 500) {
        *ticks = 0;
        return 1;
    }
    if (pvars[0xD42] & 2) {
        boss_follow_route(boss, path_ids, path_count, links, 1);
    }
    return 0;
}
/* localdecomp:end func_L09_003BEF00 */

/* localdecomp:start func_L09_003BF038 */
extern s32 boss_chase_update(u8 *, s32, s32, s32, s32);
extern void boss_replan_to_hero(u8 *, s32, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_set_phase(u8 *, u8);

/* Runs the movement states 0xE, 0xF and 0x15. Returns 1 if the current state was handled. */
s32 boss_movement_states(u8 *boss, s32 path_ids, s32 path_count, s32 links, s32 time_limit) {
    u8 *pvars = *(u8 **)(boss + 0x68);
    if (boss[0x20] == 0xE) {
        boss_chase_update(boss, path_ids, path_count, links, time_limit);
        return 1;
    } else if (boss[0x20] == 0xF) {
        boss_chase_update(boss, path_ids, path_count, links, -1);
        return 1;
    } else if (boss[0x20] == 0x15) {
        if (pvars[0xD42] & 2) {
            boss_replan_to_hero(boss, path_ids, path_count, links, 0);
            *(s16 *)(pvars + 0xD34) = 0;
            moby_set_state(boss, 0xE, -1);
            moby_set_phase(boss, 1);
            return 1;
        }
        return 0;
    }
    return 0;
}
/* localdecomp:end func_L09_003BF038 */

/* localdecomp:start func_L09_003BF0E0 */
extern void moby_set_state(void *, s32, s32);
extern void moby_set_phase(u8 *, u8);
extern s32 boss_retreat_update(u8 *, s32, s32, s32);
extern void boss_follow_route(u8 *, s32, s32, s32, s32);
extern s32 rand_below(s32);
extern void sound_stop(s32);
extern f32 vec_distance_xy(void *, void *);
extern u8 hero_position_short[];

/* Runs the attack cycle: in state 0x10 retreats and then picks one of the attack choices at
   random; in state 10 ends the attack after its repeat count or when a new attack is requested.
   Returns 1 if it handled the frame. */
s32 boss_attack_states(u8 *boss, s32 path_ids, s32 path_count, s32 links, s32 *attack_phases, s32 *attack_repeats, s32 attack_choices) {
    u8 *pvars = *(u8 **)(boss + 0x68);
    s32 repeats;
    if (boss[0x20] == 0x10) {
        if (boss[0xBC] == 1) {
            if (boss_retreat_update(boss, path_ids, path_count, links) != 0) {
                *(s16 *)(pvars + 0xD58) = rand_below(attack_choices);
                moby_set_state(boss, 10, -1);
                ((void (*)(u8 *, s32))moby_set_phase)(boss, attack_phases[*(s16 *)(pvars + 0xD58)]);
            }
            return 1;
        } else if (boss[0xBC] == 2) {
            if (pvars[0xD42] & 2) {
                boss_follow_route(boss, path_ids, path_count, links, 1);
                return 1;
            }
        }
    }
    if (boss[0x20] == 10) {
        if (boss[0xBC] == 1) {
            moby_set_state(boss, 0xD, -1);
            moby_set_phase(boss, 1);
            return 1;
        }
        if (boss[0xBC] == attack_phases[*(s16 *)(pvars + 0xD58)]) {
            repeats = attack_repeats[*(s16 *)(pvars + 0xD58)];
            if (boss[0xBC] != 7 ? pvars[0xD2E] >= repeats : pvars[0xD2D] >= repeats) {
                if (*(s16 *)(pvars + 0xD5A) != -1) {
                    sound_stop(*(s16 *)(pvars + 0xD5A));
                    *(s16 *)(pvars + 0xD5A) = -1;
                }
                if (vec_distance_xy(boss + 0x10, hero_position_short) > 25.0f) {
                    moby_set_state(boss, 10, -1);
                    moby_set_phase(boss, 2);
                } else {
                    moby_set_state(boss, 0x10, -1);
                    moby_set_phase(boss, 2);
                }
            } else if (pvars[0xD42] & 1) {
                if (*(s16 *)(pvars + 0xD5A) != -1) {
                    sound_stop(*(s16 *)(pvars + 0xD5A));
                    *(s16 *)(pvars + 0xD5A) = -1;
                }
                moby_set_state(boss, 0x10, -1);
                moby_set_phase(boss, 2);
            }
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L09_003BF0E0 */
