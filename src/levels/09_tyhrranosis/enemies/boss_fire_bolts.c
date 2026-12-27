#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "names/variants/levels/09_tyhrranosis/enemies/boss_fire_bolts.h"
#include "pvars/tyhrranosis.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/tyhrranosis_records.h"
#include "vu0.h"


/* declared by functions of L09_003BE330.c, which this file was cut from */
extern s32 timer_tick_short(void *);

/* localdecomp:start func_L09_003BE910 */
extern u8 *moby_array;
__asm__(".extern D_L09_001E009C, 16");
extern void moby_point_position(void *, s32, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern void dir_from_angles(void *, f32, f32, f32);
extern s32 moby_play_sound(s32, s32, void *);
extern void bolt_shot_spawn(u8 *, f32 *, f32 *, f32, u8);
extern struct Hero hero;

/* When the cooldown has expired, fires a bolt from one of the weapon's barrels, or both spread
   25 degrees apart, towards the aim point or along the barrel, pitched towards the hero. */
void boss_fire_bolts(struct Moby *boss, s32 both_barrels, f32 *aim_point) {
    struct BossFireBoltsVars *pvars = boss->pvar;
    u8 *weapon = moby_array + (pvars->moby_index << 8);
    f32 muzzle[4];
    f32 barrel_tip[4];
    f32 direction[4];
    f32 yaw;
    s32 i;
    s32 full_push;
    if (timer_tick_short(&pvars->timer) == 0)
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
                      fast_atan2(vec_distance_xy(barrel_tip, &hero.body_center.x), hero.body_center.z - barrel_tip[2]));
        if (pvars->unk_D5A == -1)
            pvars->unk_D5A = moby_play_sound(0, 4, weapon);
        bolt_shot_spawn(boss, barrel_tip, direction, pvars->damage_record.damage3, full_push);
    }
    pvars->timer = 2;
}
/* localdecomp:end func_L09_003BE910 */

/* localdecomp:start func_L09_003BEB30 */
__asm__(".extern D_L09_001E009C, 16");
extern u8 camera_transform_tyhrranosis[];
__asm__(".extern D_L09_001E2B80, 16");
extern void boss_plan_route(u8 *, s32, s32, s32, s32);
extern s32 rand_int(s32, s32);

/* Starts a move towards the hero: plans the route, sets random reroute and attack timers and, if
   no moby holds the camera focus, gives it to the boss. Always returns 1. */
s32 boss_start_chase(struct Moby *boss, s32 path_ids, s32 path_count, s32 links, s32 a4) {
    struct BossStartChaseVars *pvars = boss->pvar;
    u8 *weapon = moby_array + (pvars->moby_index << 8);
    struct CameraTransformTyhrranosi *camera;
    pvars->unk_D42 &= ~1;
    boss_plan_route(boss, path_ids, path_count, links, 0);
    pvars->unk_D38 = (f32)rand_int(5, 10) * 50.0f;
    pvars->unk_D30 = (f32)rand_int(15, 25) * 50.0f;
    pvars->unk_D34 = 0;
    pvars->unk_D40 = 0;
    camera = camera_transform_tyhrranosis;
    if (camera->boss == weapon)
        camera->boss = 0;
    if (camera->boss == 0) {
        camera->boss = boss;
        camera->unk_148 = 0;
    }
    return 1;
}
/* localdecomp:end func_L09_003BEB30 */

/* localdecomp:start func_L09_003BEC20 */
__asm__(".extern D_L09_001E009C, 16");
__asm__(".extern D_L09_001E2B80, 16");

/* Starts a move with the given route mode, marks the boss as retreating, sets random timers and,
   if no moby holds the camera focus, gives it to the weapon. Always returns 1. */
s32 boss_start_retreat(struct Moby *boss, s32 path_ids, s32 path_count, s32 links, s32 mode) {
    struct BossStartRetreatVars *pvars = boss->pvar;
    u8 *weapon = moby_array + (pvars->moby_index << 8);
    struct CameraTransformTyhrranosi *camera;
    pvars->unk_D42 &= ~1;
    boss_plan_route(boss, path_ids, path_count, links, mode);
    pvars->unk_D38 = (f32)rand_int(5, 10) * 50.0f;
    pvars->unk_D30 = (f32)rand_int(15, 25) * 50.0f;
    pvars->unk_D34 = 0;
    pvars->unk_D40 = 1;
    camera = camera_transform_tyhrranosis;
    if (camera->boss == boss)
        camera->boss = 0;
    if (camera->boss == 0) {
        camera->boss = weapon;
        camera->unk_148 = 0;
    }
    return 1;
}
/* localdecomp:end func_L09_003BEC20 */

/* localdecomp:start func_L09_003BED10 */
__asm__(".extern D_L09_001E009C, 16");
__asm__(".extern D_L09_001E2B80, 16");
extern void moby_set_state(void *, s32, s32);
extern void moby_set_phase(struct Moby *, u8);

/* Ends state 11: moves on to the next fight stage (sub-state plus one) with state 1. Returns 1
   if the boss was in state 11, else 0. */
s32 boss_advance_stage(struct Moby *boss) {
    struct BossAdvanceStageVars *pvars;
    struct CameraTransformTyhrranosi *camera;
    u8 *weapon;
    s32 weapon_index;
    if (boss->state != 11)
        return 0;
    pvars = boss->pvar;
    weapon_index = pvars->weapon_index;
    camera = camera_transform_tyhrranosis;
    weapon = moby_array + (weapon_index << 8);
    pvars->unk_D40 = 0;
    if (camera->boss == weapon)
        camera->boss = 0;
    if (camera->boss == 0) {
        camera->boss = boss;
        camera->unk_148 = 0;
    }
    moby_set_state(boss, 1, boss->behavior + 1);
    moby_set_phase(boss, 0);
    return 1;
}
/* localdecomp:end func_L09_003BED10 */

/* localdecomp:start func_L09_003BEDA8 */
extern void boss_replan_to_hero(struct Moby *, s32, s32, s32, s32);
extern void boss_follow_route(struct Moby *, s32, s32, s32, s32);
extern void boss_check_hero_near(struct Moby *, s32, s32, s32);

/* Runs one frame of a chase: starts an attack when one is requested, replans when the time limit
   (in units of 50 ticks, -1 for none) or reroute timer runs out, follows the next leg on
   arrival, and otherwise watches for the hero nearby. Returns 1. */
s32 boss_chase_update(struct Moby *boss, s32 path_ids, s32 path_count, s32 links, s32 time_limit) {
    struct BossL09Vars *pvars = boss->pvar;
    if (pvars->unk_D42 & 1) {
        pvars->unk_D42 &= ~1;
        moby_set_state(boss, 0xC, -1);
        moby_set_phase(boss, 1);
    } else if (time_limit != -1 && (pvars->unk_D34)++ >= (s32)((f32)time_limit * 50.0f)) {
        boss_replan_to_hero(boss, path_ids, path_count, links, 0);
        moby_set_state(boss, 0xF, -1);
        moby_set_phase(boss, 1);
    } else if (timer_tick_short(pvars->unk_D38) != 0) {
        boss_replan_to_hero(boss, path_ids, path_count, links, 0);
    } else if (pvars->unk_D42 & 2) {
        boss_follow_route(boss, path_ids, path_count, links, 0);
    } else {
        boss_check_hero_near(boss, path_ids, path_count, links);
    }
    return 1;
}
/* localdecomp:end func_L09_003BEDA8 */

/* localdecomp:start func_L09_003BEF00 */

extern u8 hero_position[];

/* Runs one frame of the retreat along the route away from the hero. Returns 1 when the boss is
   ready to attack: the hero is more than 25 units away or 500 ticks have passed. A pending flag
   sends it to state 0xD instead. */
s32 boss_retreat_update(struct Moby *boss, s32 path_ids, s32 path_count, s32 links) {
    struct BossL09Vars *pvars = boss->pvar;
    s16 *ticks = &pvars->unk_D34;

    if (*(unsigned long *)&pvars->unk_D38[8] & 0x50000) {
        pvars->unk_D42 &= 0xFE;
        moby_set_state(boss, 0xD, -1);
        moby_set_phase(boss, 1);
        return 0;
    }
    if (timer_tick_short(pvars->unk_D38)) {
        boss_replan_to_hero(boss, path_ids, path_count, links, 1);
        return 0;
    }
    if (vec_distance_xy(&boss->position, hero_position) > 25.0f) {
        *ticks = 0;
        return 1;
    }
    if ((*ticks)++ >= 500) {
        *ticks = 0;
        return 1;
    }
    if (pvars->unk_D42 & 2) {
        boss_follow_route(boss, path_ids, path_count, links, 1);
    }
    return 0;
}
/* localdecomp:end func_L09_003BEF00 */

/* localdecomp:start func_L09_003BF038 */
extern s32 boss_chase_update(struct Moby *, s32, s32, s32, s32);

/* Runs the movement states 0xE, 0xF and 0x15. Returns 1 if the current state was handled. */
s32 boss_movement_states(struct Moby *boss, s32 path_ids, s32 path_count, s32 links, s32 time_limit) {
    struct BossL09Vars *pvars = boss->pvar;
    if (boss->state == 0xE) {
        boss_chase_update(boss, path_ids, path_count, links, time_limit);
        return 1;
    } else if (boss->state == 0xF) {
        boss_chase_update(boss, path_ids, path_count, links, -1);
        return 1;
    } else if (boss->state == 0x15) {
        if (pvars->unk_D42 & 2) {
            boss_replan_to_hero(boss, path_ids, path_count, links, 0);
            pvars->unk_D34 = 0;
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
extern s32 boss_retreat_update(struct Moby *, s32, s32, s32);
extern s32 rand_below(s32);
extern void sound_stop(s32);
extern u8 hero_position_short[];

/* Runs the attack cycle: in state 0x10 retreats and then picks one of the attack choices at
   random; in state 10 ends the attack after its repeat count or when a new attack is requested.
   Returns 1 if it handled the frame. */
s32 boss_attack_states(struct Moby *boss, s32 path_ids, s32 path_count, s32 links, s32 *attack_phases, s32 *attack_repeats, s32 attack_choices) {
    struct BossL09Vars *pvars = boss->pvar;
    s32 repeats;
    if (boss->state == 0x10) {
        if (boss->class_byte == 1) {
            if (boss_retreat_update(boss, path_ids, path_count, links) != 0) {
                pvars->unk_D58 = rand_below(attack_choices);
                moby_set_state(boss, 10, -1);
                ((void (*)(u8 *, s32))moby_set_phase)(boss, attack_phases[pvars->unk_D58]);
            }
            return 1;
        } else if (boss->class_byte == 2) {
            if (pvars->unk_D42 & 2) {
                boss_follow_route(boss, path_ids, path_count, links, 1);
                return 1;
            }
        }
    }
    if (boss->state == 10) {
        if (boss->class_byte == 1) {
            moby_set_state(boss, 0xD, -1);
            moby_set_phase(boss, 1);
            return 1;
        }
        if (boss->class_byte == attack_phases[pvars->unk_D58]) {
            repeats = attack_repeats[pvars->unk_D58];
            if (boss->class_byte != 7 ? pvars->unk_D2E >= repeats : pvars->unk_D2D >= repeats) {
                if (pvars->unk_D5A != -1) {
                    sound_stop(pvars->unk_D5A);
                    pvars->unk_D5A = -1;
                }
                if (vec_distance_xy(&boss->position, hero_position_short) > 25.0f) {
                    moby_set_state(boss, 10, -1);
                    moby_set_phase(boss, 2);
                } else {
                    moby_set_state(boss, 0x10, -1);
                    moby_set_phase(boss, 2);
                }
            } else if (pvars->unk_D42 & 1) {
                if (pvars->unk_D5A != -1) {
                    sound_stop(pvars->unk_D5A);
                    pvars->unk_D5A = -1;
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
