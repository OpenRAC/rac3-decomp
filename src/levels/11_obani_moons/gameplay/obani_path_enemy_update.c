#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_11.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_11.h"
#include "names/levels/shared.h"
#include "pvars/obani_moons.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/obani_moons_records.h"
#include "structs/sound.h"

/* localdecomp:start func_L11_003A8FE0 */
typedef struct {
    /* 0x000 */ u8 pad[0x464];
    /* 0x464 */ u8 spent[1];
} ObaniMobySpentRecord;
extern ObaniMobySpentRecord obani_moby_spent_record;
__asm__(".extern D_L11_00234CC0, 16");
extern u8 *moby_array;
extern u8 moby_kill_counts[];
extern s32 level_current;
extern u8 sound_slots_base[];
extern void moby_set_state(void *, s32, s32);
extern s32 moby_is_triggered(void *);
extern void moby_play_sound(s32, s32, void *);
extern void moby_gravity_up(void *, void *, s32);
extern void math_lerp_vec4(void *, void *, void *, f32);
extern void matrix_align_to_down(void *, void *, void *);
extern void sound_stop(s32);

/* Update of a moby that tips over once: it starts when its trigger moby fires, or at once if the
   save data says it already happened. It then leans further from upright each frame, stops its
   sound after 100 frames and counts itself in the per-level kill counts. */
void obani_toppling_object_update(struct Moby *moby)
{
    struct ObaniTopplingObjectVars *pvars = moby->pvar;
    vu0_v4 world_up;
    vu0_v4 up;
    vu0_v4 new_up;
    s32 sound_slot;
    struct SoundSlot *e;
    u16 uid;
    u8 *p;
    s32 b;

    if (pvars == 0) {
        return;
    }
    switch (moby->state) {
    case 0:
        moby->mode_flags |= 0x100;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_is_triggered(moby_array + (pvars->moby_index << 8)) == 0) {
            uid = moby->uid;
            if (obani_moby_spent_record.spent[(s16)uid] == 0) {
                b = moby_kill_counts[((s16)uid >> 1) + (level_current << 10)];
                if (uid & 1) {
                    if (((b >> 4) & 7) != 0) {
                        goto spawn;
                    }
                    break;
                }
                if ((b & 7) == 0) {
                    break;
                }
            }
        }
spawn:
        moby_set_state(moby, 2, -1);
        moby_play_sound(0, 0, moby);
        break;
    case 2:
        if (moby->state_time < 200) {
            moby->state_time += 1;
        }
        moby_gravity_up(moby, &world_up, 1);
        up = *(vu0_v4 *)&moby->matrix[2];
        math_lerp_vec4(&new_up, &up, &world_up, -0.02f);
        matrix_align_to_down(moby->matrix, &new_up, 0);
        if (moby->state_time >= 100) {
            sound_slot = pvars->sound_slot;
            if (sound_slot != -1) {
                e = sound_slots_base + (sound_slot << 7);
                if (e->owner == moby && e->state != 0) {
                    sound_stop(sound_slot);
                }
            }
            pvars->sound_slot = -1;
        }
        if (moby->uid & 1) {
            p = &moby_kill_counts[((s16)moby->uid >> 1) + (level_current << 10)];
            if (((*p >> 4) & 7) != 7) {
                *p += 0x10;
            }
        } else {
            p = &moby_kill_counts[((s16)moby->uid >> 1) + (level_current << 10)];
            if ((*p & 7) != 7) {
                *p += 1;
            }
        }
        break;
    }
}
/* localdecomp:end func_L11_003A8FE0 */

/* localdecomp:start func_L11_003A9260 */
extern u8 *map_path_table[];

extern s32 obani_path_enemy_common_update(struct Moby *);
extern void obani_path_enemy_die(struct Moby *);
extern void obani_path_enemy_tick_timers(struct Moby *);
extern void explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                              s32, s32, s32, s32);
extern void moby_remove(struct Moby *);
extern s32 moby_substate_entered(struct Moby *);
extern s32 rand_int(s32, s32);
extern void func_003E8B18(void *, void *, void *, f32);
extern s32 func_003E7938(void *);
extern void moby_anim_blend(struct Moby *, s32, s32, s32);
extern s32 enemy_knockback_update(struct Moby *, u8 *);
extern void death_list_add(struct Moby *, s32, s32);
extern s32 moby_state_entered(struct Moby *);
extern f32 func_003E7E28(void *, void *);
extern void func_003E7F68(void *, void *, f32);

/* Update of an enemy that follows a path. It dies with an explosion at zero health; otherwise it
   runs its alert states, walks towards the nearest path point and advances along the path. */
void obani_path_enemy_update(struct Moby *moby)
{
    struct ObaniPathEnemyVars *pvars = moby->pvar;
    vu0_v4 d;
    u8 *path;
    u8 *current_path;
    f32 best_distance;
    s32 i;
    s32 r;

    if (obani_path_enemy_common_update(moby) != 0) {
        moby_remove(moby);
        return;
    }
    if (pvars->damage.health <= 0.0f) {
        obani_path_enemy_die(moby);
        explosion_spawn(&moby->position, 1, 0x28, 0x28, 0x28, 0x28, 0x41, 0, 3.0f, 0.0f, 0.0f, 2.0f,
                          0, 1, 1, 1, 1, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                          0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        moby_remove(moby);
        return;
    }
    switch (moby->behavior) {
    case 0:
        if (moby_substate_entered(moby) != 0) {
            pvars->react_delay = (rand_int(0, 0x1E) * 5 + 2) / 6;
        }
        func_003E8B18(&moby->matrix[1], &moby->matrix[1], &moby->matrix[2], 0.041887905f);
        func_003E8B18(moby->matrix, moby->matrix, &moby->matrix[2], 0.041887905f);
        if (pvars->target_info.valid == 1) {
            if (func_003E7938(&pvars->react_delay) != 0) {
                break;
            }
        }
        if (pvars->alerted == 0) {
            break;
        }
        if (func_003E7938(&pvars->react_delay) == 0) {
            break;
        }
        pvars->alerted = 0;
        if (pvars->give_up_timer < 250) {
            pvars->give_up_timer = (rand_int(0x1E0, 0x258) * 5 + 2) / 6;
        }
        break;
    case 1:
        if (pvars->target_info.valid == 1) {
            moby_set_state(moby, 3, 2);
        } else if (pvars->give_up_timer == 0) {
            moby_set_state(moby, 1, 0);
        }
        break;
    case 2:
        if (moby->prev_seq == 2) {
            if (moby->state != 4 && moby->cur_seq != 3) {
                moby_anim_blend(moby, 3, 0, 2);
            }
        }
        if (moby->prev_seq == 3 && (moby->anim_flags & 2) != 0 && moby->cur_seq != 0) {
            moby_anim_blend(moby, 0, 0, 2);
        }
        if (pvars->target_info.valid != 1) {
            moby_substate_entered(moby);
        }
        break;
    case 3:
        r = enemy_knockback_update(moby, &pvars->reaction);
        if (r & 1) {
            obani_path_enemy_die(moby);
            death_list_add(moby, 0, 0);
            return;
        }
        if (r & 2) {
            if (pvars->target_info.valid == 1) {
                moby_set_state(moby, 3, 2);
            } else {
                moby_set_state(moby, 2, 1);
                pvars->give_up_timer = (rand_int(0x244, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    }
    switch (moby->state) {
    case 1:
        break;
    case 2:
        break;
    case 3:
        if (moby_state_entered(moby) != 0 && moby->prev_state != 4) {
            path = map_path_table[pvars->map_path_index];
            best_distance = 1.0e9f;
            for (i = 0; i < *(s32 *)path - 1; i++) {
                if (func_003E7E28(&moby->position, path + 0x10 + i * 0x10) < best_distance) {
                    best_distance = func_003E7E28(&moby->position, path + 0x10 + i * 0x10);
                    pvars->counter = i;
                }
            }
        }
        if (pvars->map_path_index != -1) {
            current_path = map_path_table[pvars->map_path_index];
            vec_sub_ba(&d, current_path + 0x10 + pvars->counter * 0x10, &moby->position);
            func_003E7F68(&d, &d, pvars->map_path_index * 0.020000001f);
            if (func_003E7E28(&moby->position, current_path + 0x10 + pvars->counter * 0x10) < 1.0f) {
                pvars->counter += 1;
                if (pvars->counter >= *(s32 *)current_path) {
                    pvars->counter = 0;
                }
            }
        }
        if (moby->state_time >= 0xC9) {
            moby_set_state(moby, 4, -1);
            if (moby->cur_seq != 1) {
                moby_anim_blend(moby, 1, 0, 8);
            }
        }
        break;
    case 4:
        if (moby->prev_seq == 1 && (moby->anim_flags & 2) != 0 && moby->cur_seq != 2) {
            moby_anim_blend(moby, 2, 0, 2);
        }
        func_003E8B18(&moby->matrix[1], &moby->matrix[1], &moby->matrix[2], 0.041887905f);
        func_003E8B18(moby->matrix, moby->matrix, &moby->matrix[2], 0.041887905f);
        if (moby->state_time >= 0x33) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 5:
        break;
    }
    obani_path_enemy_tick_timers(moby);
}
/* localdecomp:end func_L11_003A9260 */

/* localdecomp:start func_L11_003A9860 */
extern vu0_v4 hero_position;
extern s32 obani_path_enemy_init(struct Moby *);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 vec_length(void *);
extern void front_mat3_from_quat(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern s32 enemy_take_hit(void *, void *, s32, s32, s32);
extern void enemy_group_alert_same_class(void *);
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Per-frame housekeeping of the path enemy: setup on the first frame, turns it partly towards
   the hero, takes hits and infection and registers it as an enemy looking for a target. Returns
   1 when it has died and should be removed. */
s32 obani_path_enemy_common_update(struct Moby *moby)
{
    struct ObaniPathEnemyVars *pvars = moby->pvar;
    vu0_v4 d;
    vu0_v4 m[3];
    vu0_v4 q;
    vu0_v4 e;
    f32 t;
    f32 old_health;

    if (moby->state == 0 && obani_path_enemy_init(moby) != 0) {
        return 1;
    }
    moby->mode_flags |= 0x100;
    vec_sub_ba(&d, &hero_position, &moby->position);
    vec_set_length(&d, &d, 1.0f);
    vec_set_length(&e, &d, 1.0f);
    vec3_cross(&q, &e, &moby->matrix[2]);
    vec_scale(&q, &q, 0.5f);
    t = vec_length(&q);
    q.w = -sqrt_asm(1.0f - t * t);
    front_mat3_from_quat(&q, m);
    matrix_multiply(moby->matrix, m, moby->matrix);
    if (pvars->damage.life_state == 2) {
        goto die;
    }
    old_health = pvars->damage.health;
    if (enemy_take_hit(moby, &pvars->reaction, 0, 0, 1) != 0) {
        enemy_group_alert_same_class(moby);
    }
    if (pvars->damage.health < old_health && moby->behavior != 2) {
        moby_set_state(moby, 3, 2);
    }
    enemy_infection_update(moby, &pvars->damage, 0);
    if (pvars->damage.swallowed != 0) {
die:
        obani_path_enemy_die(moby);
        return 1;
    }
    if (pvars->damage.infected != 0) {
        enemy_roster_add(moby, 5);
        if (moby->behavior == 0) {
            enemy_find_target(moby, pvars->zone_2C0, 0, 0, 0, 0, 3, 0, 0, 0, pvars->scale_2C4, 10.0f, 1.0f);
        } else {
            enemy_find_target(moby, pvars->zone_2C8, 0, 0, 0, 0, 3, 0, 0, 0, pvars->scale_2CC, 10.0f, 1.0f);
        }
    } else {
        enemy_roster_add(moby, 3);
        if (moby->behavior == 0) {
            enemy_find_target(moby, pvars->zone_2C0, 0, 0, 0, 0, 1, 0, 0, 0, pvars->scale_2C4, 10.0f, 1.0f);
        } else {
            enemy_find_target(moby, pvars->zone_2C8, 0, 0, 0, 0, 1, 0, 0, 0, pvars->scale_2CC, 10.0f, 1.0f);
        }
    }
    return 0;
}
/* localdecomp:end func_L11_003A9860 */

/* localdecomp:start func_L11_003A9B30 */
extern void walker_set_params(void *, f32, f32, f32, f32);

/* Sets up the path enemy's pvars (walker limits, 100 health) and starts it in state 1. Always
   returns 0. */
s32 obani_path_enemy_init(struct Moby *moby)
{
    struct ObaniPathEnemyVars *pvars = moby->pvar;

    moby->bangles = 0xFF;
    pvars->reaction.probe_range = 0.5f;
    pvars->reaction.probe_offset = 0.5f;
    pvars->reaction.no_flinch = 1;
    pvars->reaction.light_hit_key = 0;
    pvars->reaction.heavy_hit_key = 0;
    pvars->reaction.death_key = 0;
    pvars->reaction.state = 6;
    pvars->reaction.behavior = 3;
    pvars->reaction.repel = 0.150000006f;
    pvars->reaction.finish_frame = 0xFF;
    pvars->walker.radius = 0.699999988f;
    pvars->walker.clearance = 0.5f;
    pvars->walker.step_up = 0.5f;
    pvars->walker.step_down = 1.0f;
    pvars->walker.max_slope = 0.785398185f;
    pvars->walker.turn_limit = 0.34906584f;
    pvars->walker.gravity = 0.00392f;
    walker_set_params(moby, 0.020000001f, 0.40000004f, 0.010053097f, 0.25132743f);
    pvars->damage.look_distance = 0x14;
    pvars->damage.look_height = 0xE;
    if (pvars->damage.max_health == 0) {
        pvars->damage.max_health = 100;
        pvars->damage.health = 100.0f;
    }
    pvars->damage.hit_sound = 1;
    pvars->damage.life_state = 1;
    pvars->damage.aim_height = 2.0f;
    moby_set_state(moby, 1, 0);
    if (moby->cur_seq != 2) {
        moby_anim_blend(moby, 2, 0, 0);
    }
    return 0;
}
/* localdecomp:end func_L11_003A9B30 */

/* localdecomp:start func_L11_003A9CB0 */
__asm__(".extern D_L11_001D66B0, 16");
extern u8 zero_vector;
extern void crate_debris_spawn(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern void moby_killed(void *, s32, s32);

/* Death effects of the path enemy: debris, death sound and kill record. */
void obani_path_enemy_die(struct Moby *moby)
{
    crate_debris_spawn(moby, 0x3FFF, &zero_vector, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
    moby_play_sound(0, 0, moby);
    moby_killed(moby, 0, 3);
}
/* localdecomp:end func_L11_003A9CB0 */

/* localdecomp:start func_L11_003A9D50 */
void timer_tick(s32);
void timer_tick_short(s32);

/* Ticks the path enemy's two timers and counts up its frames-in-state counter, stopping at
   0xFFFF. */
void obani_path_enemy_tick_timers(struct Moby *moby) {
    s32 pvars;
    u16 frames;

    pvars = moby->pvar;
    timer_tick(pvars + 0x2D0);
    timer_tick_short(pvars + 0x2D4);
    frames = moby->state_time;
    if (frames <= 0xFFFEU) {
        moby->state_time = (u16) (frames + 1);
    }
}
/* localdecomp:end func_L11_003A9D50 */
