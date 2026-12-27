#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_14.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l14_001df71c.h"
#include "names/levels/single/d_l14_001df758.h"
#include "names/levels/single/d_l14_0021cce0.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/enemy.h"

typedef struct {
    /* 0x000 */ u8  unk_00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ struct WalkerRecord walker;
    /* 0x160 */ struct HitReaction reaction;
    /* 0x220 */ f32  target_pos[4];
    /* 0x230 */ u8  unk_230[4];
    /* 0x234 */ s16  target_valid;
    /* 0x236 */ u8  unk_236[0x9A];
    /* 0x2D0 */ s32  unk_2D0;
    /* 0x2D4 */ s32  give_up_timer;
    /* 0x2D8 */ u8  unk_2D8[4];
    /* 0x2DC */ s32  timer;
    /* 0x2E0 */ s32  unk_2E0;
    /* 0x2E4 */ s32  unk_2E4;
    /* 0x2E8 */ s32  approach_path;
    /* 0x2EC */ s32  patrol_path;
    /* 0x2F0 */ s32  unk_2F0;
    /* 0x2F4 */ s32  unk_2F4;
    /* 0x2F8 */ u8  unk_2F8[4];
    /* 0x2FC */ s32  shot_timer;
    /* 0x300 */ f32  wander_goal[4];
    /* 0x310 */ f32  wander_center[4];
    /* 0x320 */ s32  watched_moby_index;
    /* 0x324 */ u8  unk_324[4];
    /* 0x328 */ s32  in_reserve;
    /* 0x32C */ s32  released_by;
} BattleDroneVars;

/* localdecomp:start func_L14_0035E0E8 */
extern u16 *moby_groups[];
extern u8 *moby_array;
__asm__(".extern D_L14_001DF71C, 16");
extern s32 moby_group_total;

/* Wakes one reserve member of the dying moby's group: the first of the same class that is
   waiting is told who died, stops waiting and is made visible. */
void battledrone_release_reserve(struct Moby *moby) {
    u16 *member;
    struct Moby *other;
    if (moby->group == 0xFF) return;
    member = moby_groups[moby->group];
    while (moby->group != 0xFF && moby->group <= moby_group_total && member != 0 &&
           ((s16)member[-1] >= 0 || member == moby_groups[moby->group])) {
        other = moby_array + ((*member & 0x7FFF) << 8);
        if (other == 0) break;
        member++;
        if (other->oclass == moby->oclass) {
            struct BattledroneReleaseReserveVars *other_pvars = other->pvar;
            if (other_pvars->unk_328 != 0) {
                other_pvars->moby = moby;
                other_pvars->unk_328 = 0;
                other->mode_flags &= 0xFFFD;
                return;
            }
        }
    }
}
/* localdecomp:end func_L14_0035E0E8 */

/* localdecomp:start func_L14_0035E1C0 */
#include "structs/shared_gameplay_records.h"
#include "vu0.h"


__asm__(".extern D_L14_001DF71C, 16");
extern s32 frame_counter;
extern u8 *path_table[];
extern u8 zero_vector;

extern s32 battledrone_perceive(u8*a0);
extern void battledrone_release_reserve(struct Moby *);
extern s32 battledrone_has_clear_shot(struct Moby *);
extern void battledrone_tick(struct Moby *);
extern s32 timer_tick(void *);
extern void moby_remove(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 enemy_knockback_update(void *, void *);
extern void moby_killed_default(void *);
extern s32 crate_debris_spawn(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern void moby_sounds_stop(void *, s32);
extern void teleport_fade_start(void *, void *, void *, s32, s32, s32, s32, s32, s32, s32);
extern f32 raycast_down_height_front(void *, s32, void *, f32);
extern struct DamageRecord *moby_damage_record(void *);
extern void walker_step_facing_point(void *, void *);
extern f32 fast_atan2(f32, f32);
extern s32 walker_turn_towards(void *, f32);
extern f32 vec_distance_xy(void *, void *);
extern s32 walker_follow_path_by_index(void *, s32);
extern s32 anim_frame_reached(void *, f32);
extern void moby_point_position(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 enemy_streak_shot_spawn(void *, f32, void *, void *, s32);
extern s32 moby_state_entered(void *);
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_offset_along_gravity(void *, void *, void *, f32);
extern void walker_set_path(void *, void *, s32, s32);

/* Per-frame update of the battle drone. The mode reacts to seeing or losing a target, hits and
   release from reserve; the state then runs the behavior: idling, walking to a point or along a
   path, wandering around its spot and shooting at the target when it has a clear line. */
void battledrone_update(struct Moby *moby) {
    BattleDroneVars *pvars = moby->pvar;
    vu0_v4 muzzle_pos;
    vu0_v4 shot_velocity;

    if (battledrone_perceive(moby)) {
        moby_remove(moby);
        return;
    }
    switch (moby->behavior) {
    case 0:
        if (pvars->target_valid == 1 && timer_tick(&pvars->timer)) {
            moby_set_state(moby, 3, 2);
            if (pvars->approach_path != -1) {
                moby_set_state(moby, 6, -1);
                if (pvars->unk_2F0 != 0 && moby->cur_seq != 5) {
                    moby_anim_blend(moby, 5, 0, 6);
                }
            } else {
                if (moby->cur_seq != 5) {
                    moby_anim_blend(moby, 5, 0, 6);
                }
                moby_set_state(moby, 4, -1);
            }
            break;
        }
        if (pvars->unk_2E0 != 0 && timer_tick(&pvars->timer)) {
            pvars->unk_2E0 = 0;
            if (pvars->give_up_timer < 250) {
                pvars->give_up_timer = (rand_int(0x1E0, 600) * 5 + 2) / 6;
            }
        }
        break;
    case 1:
        if (pvars->target_valid == 1) {
            moby_set_state(moby, 3, 2);
            if (pvars->approach_path != -1) {
                moby_set_state(moby, 6, -1);
                if (pvars->unk_2F0 != 0 && moby->cur_seq != 5) {
                    moby_anim_blend(moby, 5, 0, 6);
                }
            } else {
                if (moby->cur_seq != 5) {
                    moby_anim_blend(moby, 5, 0, 6);
                }
                moby_set_state(moby, 4, -1);
            }
        }
        break;
    case 2:
        if (pvars->target_valid != 1) {
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
            moby_set_state(moby, 2, 1);
            pvars->give_up_timer = (rand_int(0x244, 600) * 5 + 2) / 6;
        }
        break;
    case 3: {
        s32 knockback_flags = enemy_knockback_update(moby, &pvars->reaction.pulse.timer);
        s32 path_index;
        if ((knockback_flags & 1) || pvars->damage.health <= 0.0f) {
            moby_killed_default(moby);
            battledrone_release_reserve(moby);
            crate_debris_spawn(moby, 0x7FFF, &zero_vector, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
            moby_play_sound(0xE, 0, moby);
            explosion_spawn(&moby->position.x, 0, 3, 3, 3, 5, 3, 0, 0.85f, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby_remove(moby);
            return;
        }
        if (knockback_flags & 2) {
            if (pvars->target_valid == 1) {
                if (moby->cur_seq != 0) {
                    moby_anim_blend(moby, 0, 0, 8);
                }
                path_index = pvars->approach_path;
                if (path_index != -1) {
                    moby_set_state(moby, 6, 2);
                    if (pvars->unk_2F0 != 0 && moby->cur_seq != 5) {
                        moby_anim_blend(moby, 5, 0, 6);
                    }
                } else {
                    moby_set_state(moby, 4, 2);
                    if (moby->cur_seq != 5) {
                        moby_anim_blend(moby, 5, 0, 8);
                    }
                    if (pvars->patrol_path != path_index) {
                        if (moby->cur_seq != 5) {
                            moby_anim_blend(moby, 5, 0, 8);
                        }
                        moby_set_state(moby, 7, 2);
                    }
                }
            } else {
                if (moby->cur_seq != 0) {
                    moby_anim_blend(moby, 0, 0, 8);
                }
                moby_set_state(moby, 2, 1);
                pvars->give_up_timer = (rand_int(0x244, 600) * 5 + 2) / 6;
            }
        }
        break;
    }
    case 7:
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
        if (pvars->released_by != 0) {
            pvars->in_reserve = 0;
            moby_set_state(moby, 3, 2);
            if (pvars->approach_path != -1) {
                moby_set_state(moby, 6, -1);
                if (pvars->unk_2F0 != 0 && moby->cur_seq != 5) {
                    moby_anim_blend(moby, 5, 0, 6);
                }
            } else {
                if (moby->cur_seq != 5) {
                    moby_anim_blend(moby, 5, 0, 6);
                }
                moby_set_state(moby, 4, -1);
            }
            teleport_fade_start(moby, &moby->position.x, &moby->rotation, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
        }
        break;
    case 5:
        if (pvars->unk_2D0 == 2) {
            moby_set_state(moby, 1, 0);
        } else {
            f32 h = raycast_down_height_front(&moby->position.x, 0, moby, 1.0f);
            if (h > 0.0f) {
                moby->position.z = h;
            }
        }
        break;
    }

    switch (moby->state) {
    case 1:
    case 5:
    case 9:
        break;
    case 2:
        if (moby->prev_seq == 0 && rand_below(100) == 0) {
            if (moby->cur_seq != 1) {
                moby_anim_blend(moby, 1, 0, 8);
            }
        }
        if (moby->prev_seq == 1 && (moby->anim_flags & 2) && moby->cur_seq != 0) {
            moby_anim_blend(moby, 0, 0, 8);
        }
        break;
    case 10:
        if (frame_counter >= 3) {
            struct Moby *watched_moby = moby_array + (pvars->watched_moby_index << 8);
            struct DamageRecord *health_ptr = moby_damage_record(watched_moby);
            if (watched_moby == 0 || watched_moby->state == 0xFE || watched_moby->state == 0xFD || health_ptr->health <= 0.0f) {
                moby_set_state(moby, 1, 0);
                teleport_fade_start(moby, &moby->position.x, &moby->rotation, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
            }
        }
        break;
    case 3:
        if (pvars->unk_2E4 == 2) {
            walker_step_facing_point(moby, pvars->target_pos);
        } else {
            walker_turn_towards(moby, fast_atan2(pvars->target_pos[0] - moby->position.x, pvars->target_pos[1] - moby->position.y));
        }
        if (vec_distance_xy(&moby->position.x, pvars->target_pos) < 10.0f) {
            if (moby->cur_seq != 5) {
                moby_anim_blend(moby, 5, 0, 8);
            }
            moby_set_state(moby, 4, -1);
        }
        break;
    case 6: {
        u8 *path = path_table[pvars->approach_path];
        walker_follow_path_by_index(moby, pvars->approach_path);
        if (vec_distance_xy(&moby->position.x, path + (*(s32 *)path << 4)) < (f32)pvars->unk_2E4 * 0.5f) {
            s32 five = 5;
            moby_set_state(moby, 4, -1);
            if (moby->cur_seq != five) {
                moby_anim_blend(moby, 5, 0, 8);
            }
            if (pvars->patrol_path != -1) {
                if (moby->cur_seq != five) {
                    moby_anim_blend(moby, 5, 0, 8);
                }
                moby_set_state(moby, 7, -1);
            }
        }
        if (moby->prev_seq == 5) {
            pvars->walker.flags |= 0x10;
            walker_turn_towards(moby, fast_atan2(pvars->target_pos[0] - moby->position.x, pvars->target_pos[1] - moby->position.y));
            if (battledrone_has_clear_shot(moby) && moby->cur_seq != 6) {
                moby_anim_blend(moby, 6, 0, 2);
            }
        }
        if (moby->prev_seq == 6) {
            pvars->walker.flags |= 0x10;
            walker_turn_towards(moby, fast_atan2(pvars->target_pos[0] - moby->position.x, pvars->target_pos[1] - moby->position.y));
            if (anim_frame_reached(moby, 1.0f)) {
                moby_point_position(moby, 0, &muzzle_pos);
                vec_sub_ab(&shot_velocity, pvars->target_pos, &muzzle_pos);
                vec_set_length(&shot_velocity, &shot_velocity, 0.3f);
                enemy_streak_shot_spawn(moby, (f32)pvars->damage.damage, &shot_velocity, &muzzle_pos, 0);
            }
            if ((moby->anim_flags & 2) && moby->cur_seq != 5) {
                moby_anim_blend(moby, 5, 0, 2);
            }
        }
        break;
    }
    case 4:
        if (moby_state_entered(moby)) {
            f32 h, k;
            *(vu0_q *)pvars->wander_center = *(vu0_q *)&moby->position;
            h = rand_angle();
            k = rand_range(2.0f, 2.5f);
            qzero(pvars->wander_goal);
            pvars->wander_goal[0] = fast_cos(h) * k;
            pvars->wander_goal[1] = fast_sin(h) * k;
            vec_add_ab(pvars->wander_goal, pvars->wander_center, pvars->wander_goal);
            walker_set_params(moby, 0.002f, 0.030000001f, 0.010053097f, 0.25132743f);
        }
        {
            f32 h;
            walker_turn_towards(moby, fast_atan2(pvars->target_pos[0] - moby->position.x, pvars->target_pos[1] - moby->position.y));
            h = raycast_down_height_front(&moby->position.x, 0, 0, 0.5f);
            if (h < moby->position.z) {
                moby_offset_along_gravity(moby, &pvars->walker.velocity.x, &pvars->walker.velocity.x, pvars->walker.gravity);
                if (moby->position.z < h) {
                    moby->position.z = h;
                }
            }
        }
        pvars->walker.flags |= 0x10;
        walker_step_facing_point(moby, pvars->wander_goal);
        if (vec_distance_xy(&moby->position.x, pvars->wander_goal) < 0.5f || pvars->walker.blocked_frames >= 20) {
            f32 h, k;
            h = rand_angle();
            k = rand_range(2.0f, 2.5f);
            qzero(pvars->wander_goal);
            pvars->wander_goal[0] = fast_cos(h) * k;
            pvars->wander_goal[1] = fast_sin(h) * k;
            vec_add_ab(pvars->wander_goal, pvars->wander_center, pvars->wander_goal);
        }
        if (battledrone_has_clear_shot(moby) && timer_tick(&pvars->shot_timer) && moby->prev_seq == 5) {
            if (moby->cur_seq != 6) {
                moby_anim_blend(moby, 6, 0, 2);
            }
        } else if (moby->prev_seq != 6 && moby->cur_seq != 6 && moby->cur_seq != 5) {
            moby_anim_blend(moby, 5, 0, 2);
        }
        if (anim_frame_reached(moby, 1.0f) && moby->prev_seq == 6) {
            moby_point_position(moby, 0, &muzzle_pos);
            vec_sub_ba(&shot_velocity, pvars->target_pos, &muzzle_pos);
            vec_set_length(&shot_velocity, &shot_velocity, 0.3f);
            enemy_streak_shot_spawn(moby, (f32)pvars->damage.damage, &shot_velocity, &muzzle_pos, 0);
            pvars->shot_timer = 100;
        }
        if (anim_frame_reached(moby, 25.0f) && moby->prev_seq == 6) {
            if (moby->cur_seq != 0xB) {
                moby_anim_blend(moby, 0xB, 0, 4);
            }
            moby_set_state(moby, 0xB, -1);
        }
        break;
    case 11:
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 4, -1);
            if (moby->cur_seq != 5) {
                moby_anim_blend(moby, 5, 0, 5);
            }
            pvars->shot_timer = 100;
        }
        break;
    case 7: {
        f32 h;
        walker_turn_towards(moby, fast_atan2(pvars->target_pos[0] - moby->position.x, pvars->target_pos[1] - moby->position.y));
        h = raycast_down_height_front(&moby->position.x, 0, 0, 0.5f);
        moby_offset_along_gravity(moby, &pvars->walker.velocity.x, &pvars->walker.velocity.x, pvars->walker.gravity);
        if (moby->position.z < h) {
            moby->position.z = h;
        }
        if (battledrone_has_clear_shot(moby) && timer_tick(&pvars->shot_timer)) {
            if (moby->cur_seq != 6) {
                moby_anim_blend(moby, 6, 0, 2);
            }
        } else if (moby->cur_seq != 5) {
            moby_anim_blend(moby, 5, 0, 2);
        }
        if (anim_frame_reached(moby, 3.5f) && moby->prev_seq == 6) {
            moby_point_position(moby, 0, &muzzle_pos);
            vec_sub_ab(&shot_velocity, pvars->target_pos, &muzzle_pos);
            vec_set_length(&shot_velocity, &shot_velocity, 0.3f);
            enemy_streak_shot_spawn(moby, (f32)pvars->damage.damage, &shot_velocity, &muzzle_pos, 0);
        }
        if ((moby->anim_flags & 2) && moby->prev_seq == 6) {
            u8 *p;
            f32 d1, d2;
            pvars->shot_timer = 50;
            moby_set_state(moby, 8, -1);
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
            p = path_table[pvars->patrol_path];
            d1 = vec_distance_xy(&moby->position.x, p + 0x10);
            d2 = vec_distance_xy(&moby->position.x, p + (*(s32 *)p << 4));
            if (d2 < d1) {
                walker_set_path(moby, path_table[pvars->patrol_path], 0, *(s32 *)p - 1);
            } else {
                walker_set_path(moby, path_table[pvars->patrol_path], *(s32 *)p - 1, 0);
            }
            if (pvars->unk_2F4 != 0) {
                moby_set_state(moby, 8, -1);
                if (moby->cur_seq != 5) {
                    moby_anim_blend(moby, 5, 0, 6);
                }
            }
        }
        break;
    }
    case 8:
        if (walker_follow_path_by_index(moby, pvars->patrol_path)) {
            moby_set_state(moby, 7, -1);
            if (moby->cur_seq != 5) {
                moby_anim_blend(moby, 5, 0, 8);
            }
        }
        if (moby->prev_seq == 5) {
            pvars->walker.flags |= 0x10;
            walker_turn_towards(moby, fast_atan2(pvars->target_pos[0] - moby->position.x, pvars->target_pos[1] - moby->position.y));
            if ((anim_frame_reached(moby, 1.0f) || anim_frame_reached(moby, 10.0f) || anim_frame_reached(moby, 20.0f)) && battledrone_has_clear_shot(moby)) {
                moby_point_position(moby, 0, &muzzle_pos);
                vec_sub_ab(&shot_velocity, pvars->target_pos, &muzzle_pos);
                vec_set_length(&shot_velocity, &shot_velocity, 0.3f);
                enemy_streak_shot_spawn(moby, (f32)pvars->damage.damage, &shot_velocity, &muzzle_pos, 0);
            }
        }
        break;
    }
    battledrone_tick(moby);
}
/* localdecomp:end func_L14_0035E1C0 */

/* localdecomp:start func_L14_0035F2F8 */
extern s32 battledrone_init(struct Moby *);
extern s32 enemy_take_hit(void *, void *, s32, s32, s32);
extern void tyhrranoid_saucer_alert_group(void *);
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void skill_point_award(s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern s32 level_current;
extern s32 battledrone_kill_count;

/* The battle drone's senses and damage handling. Sets the drone up on its first frame, processes
   hits and infection and looks for a target. Returns 1 when the drone is dead and should be
   removed, otherwise 0. */
s32 battledrone_perceive(u8 *moby)
{
    struct BattledronePerceiveVars *pvars = ((struct Moby *)moby)->pvar;

    if (((struct Moby *)moby)->state == 0 && battledrone_init(moby) != 0) {
        return 1;
    }
    if (pvars->damage.life_state == 2) {
        goto die;
    }
    if (enemy_take_hit(moby, &pvars->reaction, 0, 0, 0) != 0) {
        tyhrranoid_saucer_alert_group(moby);
    }
    if (pvars->damage.swallowed != 0) {
die:
        moby_killed_default(moby);
        return 1;
    }
    enemy_infection_update(moby, &pvars->damage, 0);
    if (pvars->damage.infected != 0) {
        if (level_current == 0x16 && pvars->unk_330 == 0) {
            s32 kill_count = battledrone_kill_count;
            pvars->unk_330 = 1;
            kill_count++;
            battledrone_kill_count = kill_count;
            if (kill_count >= 15) {
                skill_point_award(0x17);
            }
        }
        enemy_roster_add(moby, 5);
        if (((struct Moby *)moby)->behavior == 0) {
            enemy_find_target(moby, pvars->zone_2C0, 0, 0, 0, 0, 3, 0, 0, 0, pvars->scale_2C4, 10.0f, 1.0f);
        } else {
            enemy_find_target(moby, pvars->zone_2C8, 0, 0, 0, 0, 3, 0, 0, 0, pvars->scale_2CC, 10.0f, 1.0f);
        }
    } else {
        enemy_roster_add(moby, 3);
        if (((struct Moby *)moby)->behavior == 0) {
            enemy_find_target(moby, pvars->zone_2C0, 0, 0, 0, 0, 1, 0, 0, 0, pvars->scale_2C4, 10.0f, 1.0f);
        } else if (pvars->unk_324 != 0) {
            enemy_find_target(moby, pvars->zone_2C8, 0, 0, 0, 0, 1, 0, 0, 0, pvars->scale_2CC, 10.0f, 1.0f);
        } else {
            enemy_find_target(moby, pvars->zone_2C8, 0, 0, 0, 0, 4, 0, 0, 0, pvars->scale_2CC, 10.0f, 1.0f);
        }
    }
    return 0;
}
/* localdecomp:end func_L14_0035F2F8 */

/* localdecomp:start func_L14_0035F538 */

/* Initializes the battle drone: walking, damage and joint settings, health, and the starting
   state (normal, waiting on another moby, or held in reserve and hidden). Returns 0. */
s32 battledrone_init(struct Moby *moby_bytes)
{
    struct Moby *moby = moby_bytes;
    struct BattledroneVars *pvars = moby->pvar;
    s32 n;

    pvars->unk_2FC = 0x32;
    n = rand_below(2);
    pvars->reaction.no_flinch = 1;
    pvars->walker.step_up = 1.0f;
    pvars->walker.step_down = 1.0f;
    pvars->unk_324 = n;
    pvars->reaction.state = 0xD;
    pvars->reaction.behavior = 3;
    pvars->reaction.probe_range = 0.5f;
    pvars->reaction.probe_offset = 0.5f;
    pvars->reaction.repel = 0.15f;
    pvars->walker.flags = 0x101;
    pvars->walker.radius = 0.9f;
    pvars->walker.clearance = 0.1f;
    pvars->walker.max_slope = 1.48352981f;
    pvars->walker.turn_limit = 0.34906584f;
    pvars->walker.gravity = 0.00352000026f;
    walker_set_params(moby, 0.00720000034f, 0.120000005f, 0.010053097f, 0.25132743f);
    pvars->damage.look_distance = 0x14;
    pvars->damage.look_height = 0xE;
    if (pvars->damage.max_health == 0) {
        pvars->damage.health = 1.0f;
        pvars->damage.max_health = 1;
    }
    pvars->damage.aim_height = 1.0f;
    pvars->damage.life_state = 1;
    pvars->damage.hit_sound = 0;
    n = pvars->unk_2E4;
    if (n >= 2) {
        pvars->unk_2E4 = n * 2;
    }
    if (moby->cur_seq != 0) {
        moby_anim_blend(moby, 0, 0, 0);
    }
    if (pvars->unk_2D0 != 0) {
        n = pvars->unk_2D0;
        if (n >= 2) {
            pvars->unk_2D0 = 1;
        } else if (n < 0) {
            pvars->unk_2D0 = 0;
        }
        moby_set_state(moby, 1, 4);
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
    } else if (pvars->unk_320 != -1) {
        moby_set_state(moby, 0xA, 6);
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
    } else {
        moby_set_state(moby, 1, 0);
    }
    if (pvars->unk_328 != 0) {
        moby_set_state(moby, 0xC, 7);
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
        moby->mode_flags |= 2;
    }
    pvars->unk_330 = 0;
    return 0;
}
/* localdecomp:end func_L14_0035F538 */
