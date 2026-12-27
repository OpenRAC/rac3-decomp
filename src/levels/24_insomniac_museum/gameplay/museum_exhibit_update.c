#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_24.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l24_001df51c.h"
#include "pvars/insomniac_museum.h"
#include "structs/insomniac_museum_records.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/pad.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L24_00359528 */
extern u8 hero_position[];
extern struct Pad *hero_pad;
extern f32 vec_distance_xy(void *, void *);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);

/* Update of a display exhibit: while the hero is within range it shows a prompt, and each press
   of triangle moves it to the next of its class's animations, wrapping at the end. */
void museum_exhibit_update(struct Moby *moby) {
    struct MuseumExhibitVars *pvars = moby->pvar;
    switch (moby->state) {
    case 0:
        pvars->anim_index = 0;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (vec_distance_xy(hero_position, &moby->position) <= pvars->activate_range) {
            message_slot_show(0, 1, 0x16BE, 1, 0, 0, 0);
            if (hero_pad->pressed & 0x10) {
                pvars->anim_index++;
                if (pvars->anim_index >= moby->pclass->seq_count) {
                    pvars->anim_index = 0;
                }
                moby_set_state(moby, 2, -1);
            }
        }
        break;
    case 2:
        if (moby->cur_seq != pvars->anim_index) {
            moby_anim_blend(moby, pvars->anim_index, 0, 10);
        }
        moby_set_state(moby, 1, -1);
        break;
    }
}
/* localdecomp:end func_L24_00359528 */

/* localdecomp:start func_L24_00359650 */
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
extern void hover_enemy_common_update(struct Moby *);
extern s32 hover_enemy_can_see_target(struct Moby *);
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
void hover_enemy_update(struct Moby *moby)
{
    struct HoverEnemyVars *pvars = moby->pvar;
    HoverEnemyTargetPvarsUs *sv = (HoverEnemyTargetPvarsUs *)pvars;
    s32 mode;
    s32 r;
    f32 lunge[4] __attribute__((aligned(16)));
    f32 *lunge_dir;

    hover_enemy_common_update(moby);
    /* +0x95 is the current behavior, pvars +0x198 the one wanted next, and +0x20 the state
       within it. */
    mode = moby->behavior;
    switch (mode) {
    case 1:
        if (pvars->unk_199 != 0 && pvars->unk_198 != 2) {
            pvars->unk_198 = 2;
            r = rand_int(0, hover_enemy_mode_delay_max);
            pvars->unk_199 = 0;
            pvars->unk_194 = (r * 5 + 2) / 6;
        }
        if (hover_enemy_can_see_target(moby) != 0 && timer_tick_short(pvars->unk_222) != 0 && pvars->unk_198 != 2) {
            pvars->unk_198 = 2;
            r = rand_int(0, hover_enemy_mode_delay_max);
            pvars->unk_194 = (r * 5 + 2) / 6;
        }
        break;
    case 2:
        if (moby_substate_entered(moby) != 0) {
            pvars->unk_198 = 1;
            r = rand_int(0, hover_enemy_mode_delay_max);
            pvars->unk_194 = ((hover_enemy_calm_delay_min + r) * 5 + 2) / 6;
        }
        if (hover_enemy_can_see_target(moby) != 0 && timer_tick_short(pvars->unk_226) != 0 && pvars->unk_198 != 3) {
            pvars->unk_198 = 3;
            r = rand_int(0, hover_enemy_mode_delay_max);
            pvars->unk_194 = (r * 5 + 2) / 6;
        }
        break;
    case 3:
        if (hover_enemy_can_see_target(moby) == 0 && pvars->unk_198 != 2) {
            hover_enemy_end_charge(moby, 0);
            pvars->unk_198 = 2;
            r = rand_int(0, hover_enemy_mode_delay_max);
            pvars->unk_194 = (r * 5 + 2) / 6;
        }
        break;
    case 4:
        if (moby_substate_entered(moby) != 0) {
            pvars->unk_198 = mode;
        }
        r = enemy_knockback_update(moby, &pvars->reaction.pulse.timer);
        if (r & 1) {
            flying_enemy_report_killed((s32)moby);
            death_list_add(moby, 0, 0);
            return;
        }
        if (r & 2) {
            if (pvars->target_info.valid == 1 && hover_enemy_can_see_target(moby) != 0) {
                pvars->unk_198 = 3;
            } else {
                pvars->unk_198 = 2;
            }
            r = rand_int(0, hover_enemy_recover_delay_max);
            pvars->unk_194 = (r * 5 + 2) / 6;
        }
        break;
    }
    hover_enemy_try_change_mode(moby);
    switch (moby->state) {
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
        if ((mover_step(&pvars->mover, moby, &pvars->target_160, -9999999827968.0f) & 0xA) != 0) {
            *(vu0_q *)&pvars->target_160 = *(vu0_q *)&pvars->position;
            sv->unk_160 += rand_range(-hover_enemy_state3_jitter, hover_enemy_state3_jitter);
            sv->unk_164 += rand_range(-hover_enemy_state3_jitter, hover_enemy_state3_jitter);
        }
        if (vec_distance_xy(&moby->position, &pvars->target_160) < hover_enemy_state3_arrive_distance) {
            hover_enemy_enter_mode(moby, 1);
            return;
        }
        break;
    case 4:
        if ((mover_step(&pvars->mover, moby, &pvars->target_160, -9999999827968.0f) & 0xA) != 0) {
            *(vu0_q *)&pvars->target_160 = *(vu0_q *)&pvars->position;
            sv->unk_160 += rand_range(-hover_enemy_state4_jitter, hover_enemy_state4_jitter);
            sv->unk_164 += rand_range(-hover_enemy_state4_jitter, hover_enemy_state4_jitter);
        }
        if (vec_distance_xy(&moby->position, &pvars->target_160) < hover_enemy_state4_arrive_distance) {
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
            mover_stop_and_fall(&pvars->mover, moby);
            if (timer_tick_short(&pvars->timer) == 0) {
                return;
            }
            if (rand_below(2) != 0) {
                if (pick_random_reachable_point(moby) == 0) {
                    museum_enemy_set_state(moby, 4, 2);
                    return;
                }
                r = rand_int(0, hover_enemy_mode_delay_max);
                pvars->timer = ((hover_enemy_attack_delay_min + r) * 5 + 2) / 6;
                break;
            }
            hover_enemy_enter_mode(moby, 2);
            return;
        }
        hover_enemy_steer_by_anim_frame(moby, (s32)(&pvars->target_160));
        return;
    case 7:
        if (moby_anim_frame_number(moby) < 8.0f || 23.0f <= moby_anim_frame_number(moby)) {
            pvars->target_160 = pvars->target_info.position;
            if (vec_distance_xy(hero_position, &moby->position) < hover_enemy_lunge_range) {
                museum_enemy_set_state(moby, 8, 3);
            }
        }
        hover_enemy_steer_by_anim_frame(moby, (s32)(&pvars->target_160));
        return;
    case 8:
        if (anim_frame_reached(moby, 25.0f) != 0) {
            vec_sub_ba(lunge, hero_position, &moby->position);
            lunge[2] = 0.0f;
            vec_set_length(lunge, lunge, hover_enemy_lunge_distance);
            lunge_dir = (f32 *)pvars->unk_1B0;
            lunge_dir[0] = lunge[0];
            lunge_dir[1] = lunge[1];
            lunge_dir[2] = lunge[2];
            vec_add_ab(&pvars->target_160, &moby->position, lunge);
            pvars->timer = (hover_enemy_charge_time * 5 + 2) / 6;
            museum_enemy_set_state(moby, 9, 3);
        }
        mover_step(&pvars->mover, moby, &pvars->target_info.position, -9999999827968.0f);
        return;
    case 9:
        if (timer_tick_short(&pvars->timer) == 0) {
            f32 up_angle;
            f32 max_tilt;
            if (hover_enemy_charge_step(moby) != 0) {
                return;
            }
            up_angle = fast_asin(vec3_dot(&moby->matrix[2], D_L24_001D9A20));
            max_tilt = 1.0f / hover_enemy_tilt_limit_inverse;
            if (1.5707964f - up_angle < max_tilt) {
                start_four_frame_turn(moby, 1.5707964f - up_angle);
                museum_enemy_set_state(moby, 0xB, 3);
                return;
            }
            start_four_frame_turn(moby, 1.5707964f - up_angle);
            museum_enemy_set_state(moby, 0xB, 3);
            qzero(&pvars->mover);
            return;
        }
        start_four_frame_turn(moby, 1.5707964f - fast_asin(vec3_dot(&moby->matrix[2], D_L24_001D9A20)));
        museum_enemy_set_state(moby, 0xB, 3);
        mover_stop_and_fall(&pvars->mover, moby);
        return;
    case 10:
    case 11: {
        s32 winding_down = 0;
        if (pvars->timer != 0) {
            winding_down = 1;
            if (moby->prev_seq == moby->cur_seq) {
                if (6.5f < moby_anim_frame_number(moby)) {
                    hover_enemy_charge_step(moby);
                    if (timer_tick_short(&pvars->timer) != 0) {
                        moby->mode_flags = moby->mode_flags & 0xFEFF;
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
        mover_step(&pvars->mover, moby, &pvars->target_info.position, -9999999827968.0f);
        return;
    }
    case 12:
        if (moby->anim_flags & 2) {
            moby->anim_speed = 1.0f;
            if (moby->cur_seq != 5) {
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
__asm__(".extern D_L24_001DD630, 4");
__asm__(".extern D_L24_001DD634, 4");
extern f32 D_L24_001DD630;
extern f32 D_L24_001DD634;
extern void hover_enemy_stagger_group(struct Moby *);

/* Sets up the hovering enemy's pvars on its first frame (damage reaction, hover and movement
   settings, health), records its spawn point and staggers the attack timers of its group. */
void hover_enemy_init(void *moby_arg) {
    struct Moby *moby = moby_arg;
    struct HoverEnemyVars *pvars = moby->pvar;
    f32 f6;
    pvars->reaction.behavior = 4;
    pvars->reaction.death_sequence = 7;
    pvars->reaction.state = 0xE;
    pvars->reaction.death_end_frame = 0xF;
    pvars->reaction.death_stop_frame = 8;
    pvars->reaction.probe_range = 0.5f;
    pvars->reaction.probe_offset = 0.5f;
    pvars->reaction.repel = 0.15f;
    pvars->reaction.no_flinch = 1;
    pvars->reaction.hit_speed = 0.3f;
    pvars->reaction.hit_up_speed = 0.0200000014f;
    pvars->reaction.hit_acceleration = 0.0100000007f;
    pvars->reaction.hit_fall_acceleration = 0.0140000004f;
    pvars->reaction.damping = 0.000800000038f;
    pvars->reaction.death_key = 3;
    pvars->reaction.same_class_scale = 0.25f;
    pvars->damage.look_distance = 0x14;
    pvars->damage.look_height = 0xE;
    if (pvars->damage.max_health == 0) {
        pvars->damage.max_health = 1;
        pvars->damage.health = 1.1f;
    }
    pvars->damage.hit_sound = 1;
    pvars->damage.damage = 1;
    f6 = pvars->unk_1A8;
    pvars->damage.aim_height = 0.5f;
    pvars->damage.hit_delay = 0x19;
    pvars->unk_1DC = 0.00392000005f;
    pvars->unk_1F0 = D_L24_001DD630;
    pvars->unk_1F4 = D_L24_001DD634;
    pvars->unk_1FC = -(f6 + 0.15f);
    pvars->unk_204 = 0.2f;
    pvars->unk_200 = 0.2f;
    pvars->unk_214 = 0.00100000005f;
    pvars->unk_1F8 = f6;
    moby->scale = moby->pclass->scale * 0.75f;
    pvars->position = moby->position;
    pvars->unk_198 = 1;
    pvars->unk_1BC = 0;
    pvars->unk_194 = 0;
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
extern void moby_killed(void *, s32, s32);
extern void moby_remove(void *);
extern s32 enemy_take_hit(void *, void *, s32, s32, s32);
extern void hover_enemy_alert_group(struct Moby *);
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern f32 hover_enemy_search_radius(void *);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Common part of the hovering enemy's frame: ground probe, first-frame setup, falling out of the
   world, a scripted stun, death, incoming hits and target search. */
void hover_enemy_common_update(struct Moby *moby) {
    struct HoverEnemyVars *pvars = moby->pvar;
    if (moby->in_view != 0) {
        if (vec_distance_squared(camera_transform_museum, &moby->position) < 576.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 0x16;
        }
    }
    if (moby->behavior == 0 && moby->state == 0) {
        hover_enemy_init(moby);
    }
    if (moby->position.z <= pvars->reaction.minimum_height) {
        damage_queue_add_unpushed(moby, moby, 0x10000, &moby->position, (f32)pvars->damage.max_health);
    }
    if (moby->class_byte != 0 && moby->behavior != 5 && 0.0f < pvars->damage.health) {
        hover_enemy_end_charge(moby, 0);
        moby_set_state(moby, 0xC, 5);
        if (moby->cur_seq != 4) {
            moby_anim_blend(moby, 4, 0, 0xC);
        }
        moby->anim_speed = 0.75f;
    }
    if (pvars->damage.swallowed != 0) {
        moby_killed(moby, 0, 3);
        moby_remove(moby);
        return;
    }
    if (enemy_take_hit(moby, &pvars->reaction.pulse.timer, 0, 0, 0) != 0) {
        hover_enemy_alert_group(moby);
        hover_enemy_end_charge(moby, 1);
    }
    enemy_infection_update(moby, &pvars->damage, 0);
    if (pvars->damage.infected != 0) {
        enemy_roster_add(moby, 5);
        enemy_find_target(moby, pvars->zone, 0, 0, 0, 0, 3, 0, 0, 0, hover_enemy_search_radius(moby), 10.0f, 1.0f);
    } else {
        enemy_roster_add(moby, 3);
        enemy_find_target(moby, pvars->zone, 0, 0, 0, 0, 1, 0, 0, 0, hover_enemy_search_radius(moby), 10.0f, 1.0f);
    }
}
/* localdecomp:end func_L24_00359FE0 */

/* localdecomp:start func_L24_0035A248 */
__asm__(".extern D_L24_001DF558, 4");
extern u16 *moby_group_table[];
extern u8 *moby_array;
extern s32 moby_group_last_index;

typedef struct {
    /* 0x000 */ u8 pad_00[0x199];
    /* 0x199 */ u8 unk_199;
} HoverEnemyAlertGroupVars;


/* Sets the alert flag (pvars +0x199) on every moby of the same class in this moby's group. */
void hover_enemy_alert_group(struct Moby *moby)
{
    u16 *member;

    if (moby->group == 0xFF)
        return;
    member = moby_group_table[moby->group];
    while (moby->group != 0xFF && moby->group <= moby_group_last_index && member != 0 &&
           ((member != 0 && (s16)member[-1] >= 0) || member == moby_group_table[moby->group])) {
        struct Moby *other = moby_array + ((*member & 0x7FFF) << 8);
        if (other == 0)
            break;
        if (other->oclass == moby->oclass) {
            ((HoverEnemyAlertGroupVars *)other->pvar)->unk_199 = 1;
        }
        member++;
    }
}
/* localdecomp:end func_L24_0035A248 */

/* localdecomp:start func_L24_0035A300 */
__asm__(".extern D_L24_001DF558, 4");
s32 rand_int(s32, s32);
/* Gives the living members of the moby's group of the same class staggered attack timers, each a
   random 2 to 4 ticks (at 60 Hz) after the previous one. Stops if a member already has its timer
   set. */
void hover_enemy_stagger_group(struct Moby *moby)
{
    u16 *member;
    s32 delay;

    if (moby->group == 0xFF)
        return;
    delay = 0;
    member = moby_group_table[moby->group];
    while (moby->group != 0xFF && moby->group <= moby_group_last_index && member != 0 &&
           ((member != 0 && (s16)member[-1] >= 0) || member == moby_group_table[moby->group])) {
        struct Moby *other = moby_array + ((*member & 0x7FFF) << 8);
        if (other == 0)
            break;
        if (other->oclass == moby->oclass) {
            u8 state = other->state;
            if (state == 0xFE) {
            } else if (state == 0xFD) {
            } else {
                struct HoverEnemyStaggerGroupVars *other_pvars = other->pvar;
                s32 ticks;
                if (other_pvars->ticks_222 != 0)
                    return;
                ticks = (delay * 5 + 2) / 6;
                other_pvars->ticks_220 = ticks;
                other_pvars->ticks_222 = ticks;
                other_pvars->ticks_224 = ticks;
                delay += rand_int(2, 4);
            }
        }
        member++;
    }
}
/* localdecomp:end func_L24_0035A300 */

/* localdecomp:start func_L24_0035A438 */
/* Reloads the moby's two attack countdowns (pvars +0x222 and +0x224) from its stagger delay. */
void hover_enemy_reset_attack_timers(struct Moby *moby) {
    struct HoverEnemyResetVars *pvars = moby->pvar;
    pvars->unk_222 = pvars->unk_220;
    pvars->unk_224 = pvars->unk_220;
}
/* localdecomp:end func_L24_0035A438 */
