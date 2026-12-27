#include "common.h"
#include "names/levels/data_07.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/vehicles/arena_hover_enemy_update.h"
#include "pvars/annihilation_nation.h"
#include "structs/annihilation_nation_records.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/vehicles_types.h"

/* localdecomp:start func_L07_003ADF68 */
extern u8 zero_vector[8];

extern void arena_hover_enemy_init(struct Moby *);
extern void arena_hover_enemy_common(struct Moby *);
extern s32 timer_tick_short(u8 *);
extern void arena_hover_enemy_set_state(s32, s32);
extern void arena_hover_enemy_move(struct Moby *, void *, void *);
extern void items_refill_ammo_callback();
extern void arena_hover_enemy_charge_step(struct Moby *, void *);
extern void hover_tilt_by_velocity(struct Moby *, void *, f32);
extern void arena_hover_enemy_ball_hit(struct Moby *, s32, f32);
extern s32 arena_hover_enemy_check_token(struct Moby *);
extern void arena_hover_enemy_circle(struct Moby *);
extern s32 enemy_group_token_take(u8 *, struct Moby *);
extern f32 dist2_xy(void *, void *);
extern void vec_offset_by_angle_xy(void *, void *, f32, f32);
extern f32 angle_add(f32, f32);
extern s32 coll_sphere_push(void *, s32, struct Moby *, f32);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void crate_debris_spawn(void *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                              f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                              s32 h, s32 k);
extern void enemy_group_kill(void *);
extern s32 moby_play_sound(s32, s32, void *);

/* Update of the arena's hovering enemy. It runs the state machine: fly into the arena, circle
   the controller until it gets the group's attack token, line up, spin up its animation, charge
   the target, and explode after being knocked away. */
void arena_hover_enemy_update(struct Moby *moby) {
    struct ArenaHoverEnemyL07Vars *pvars;
    vu0_v4 point;
    vu0_v4 *point_ptr;

    if (moby->state == 0) {
        arena_hover_enemy_init(moby);
    }
    arena_hover_enemy_common(moby);
    pvars = moby->pvar;
    switch (moby->state) {
    case 1:
        break;
    case 2:
        if (timer_tick_short(pvars->unk_24E) != 0) {
            arena_hover_enemy_set_state((s32)moby, 3);
        }
        break;
    case 3:
        arena_hover_enemy_set_state((s32)moby, 4);
        /* fall through */
    case 4:
        arena_hover_enemy_move(moby, &pvars->goal, items_refill_ammo_callback);
        if (dist2_xy(&moby->position, (u8 *)pvars->controller + 0x10) < 484.0f) {
            pvars->unk_25E = 1;
            arena_hover_enemy_set_state((s32)moby, 6);
        }
        break;
    case 6:
        arena_hover_enemy_circle(moby);
        if (enemy_group_token_take((u8 *)pvars->controller, moby) != 0) {
            arena_hover_enemy_set_state((s32)moby, 7);
        }
        break;
    case 7:
        if (arena_hover_enemy_check_token(moby) != 0) {
            vec_offset_by_angle_xy(&point, &pvars->target_info.position, pvars->angle, 2.5f);
            arena_hover_enemy_move(moby, &point, arena_hover_enemy_charge_step);
            if (dist2_xy(&moby->position, &pvars->target_info.position) < 9.0f) {
                arena_hover_enemy_set_state((s32)moby, 8);
            }
        }
        break;
    case 8:
        arena_hover_enemy_move(moby, &moby->position, items_refill_ammo_callback);
        if (arena_hover_enemy_check_token(moby) != 0) {
            if (moby->anim_flags & 2) {
                arena_hover_enemy_set_state((s32)moby, 9);
            }
        }
        break;
    case 9:
        arena_hover_enemy_move(moby, &moby->position, items_refill_ammo_callback);
        moby->anim_speed = 1.0f - (f32) pvars->timer / 42.0f;
        if (arena_hover_enemy_check_token(moby) != 0) {
            if (timer_tick_short(&pvars->timer) != 0) {
                arena_hover_enemy_set_state((s32)moby, 10);
            }
        }
        break;
    case 10:
        if (arena_hover_enemy_check_token(moby) != 0) {
            arena_hover_enemy_charge_step(moby, &pvars->target_info.position);
            hover_tilt_by_velocity(moby, zero_vector, 0.0f);
            arena_hover_enemy_ball_hit(moby, 0, 0.0f);
            if (dist2_xy(&moby->position, &pvars->target_info.position) > 225.0f) {
                arena_hover_enemy_set_state((s32)moby, 7);
            }
        }
        break;
    /* Knocked away: it flies along the velocity at pvars +0xD0, spinning, until the timer runs
       out or it hits something. */
    case 14: {
        u8 *position = &moby->position;
        moby->rotation.z = angle_add(moby->rotation.z, 0.50265485f);
        point_ptr = &point;
        vec_add_ba(&moby->position, &moby->position, &pvars->velocity);
        point = moby->position;
        point.z = point.z + 0.8f;
        if (timer_tick_short(&pvars->timer) != 0 || coll_sphere_push(point_ptr, 0, moby, 0.9f) != 0) {
            explosion_spawn(position, 0, 5, 0xA, 0xA, 3, 0x14, 0, 0.3f, 0.0f, (f32)pvars->damage_record.damage2, 1.0f,
                              0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                              0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            crate_debris_spawn(moby, 0x1F, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23,
                              1.0f, 1.0f, 0, 3);
            enemy_group_kill(moby);
            moby_play_sound(2, 0, moby);
        }
        break;
    }
    }
}
/* localdecomp:end func_L07_003ADF68 */

/* localdecomp:start func_L07_003AE410 */

extern s32 arena_get_mode(struct Moby *);
extern f32 annihilation_mode_scale(s32);
extern void moby_class_change(void *, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
void arena_hover_enemy_activate(int *);
void arena_hover_enemy_reset(s32);

/* Initializes the hovering enemy: scales health and damage by the arena mode (changing class in
   modes 1 and 3), sets its movement tuning and its activate and reset callbacks, then resets it. */
void arena_hover_enemy_init(struct Moby *moby) {
    struct ArenaHoverEnemyL07Vars *pvars = moby->pvar;
    s32 kind = arena_get_mode(moby);
    struct ArenaHoverEnemyHealthBlock *health_block = &pvars->damage_record.health;
    f32 scale = annihilation_mode_scale(kind);

    health_block->health_before = pvars->damage_record.max_health * scale;
    pvars->damage_record.health = health_block->health_before;
    health_block->unk_14 = pvars->damage_record.damage * scale;
    health_block->unk_15 = pvars->damage_record.damage2 * scale;
    health_block->unk_16 = pvars->damage_record.damage3 * scale;
    if (kind == 1 || kind == 3) {
        moby_class_change(moby, 0x1D88, 0x19D2);
    }
    health_block->unk_28 = 20;
    health_block->unk_10 = 0.25f;
    health_block->unk_09 = 0;
    health_block->unk_2A = 14;
    pvars->unk_11C = 0;
    pvars->reaction.state = 5;
    pvars->reaction.behavior = 255;
    pvars->reaction.light_hit_sequence = 255;
    pvars->reaction.heavy_hit_sequence = 255;
    pvars->walker_radius = 0.8f;
    pvars->clearance = -0.3f;
    pvars->max_slope = 3.1415927f;
    pvars->turn_limit = 0.7853982f;
    pvars->gravity = 0.00392f;
    walker_set_params(moby, 0.0048f, 0.24000001f, 0.0025132743f, 0.12566371f);
    pvars->unk_244 = arena_hover_enemy_activate;
    pvars->unk_248 = arena_hover_enemy_reset;
    pvars->b25d = 6;
    pvars->h24c = -1;
    pvars->b25f = 7;
    arena_hover_enemy_reset((s32)moby);
}
/* localdecomp:end func_L07_003AE410 */

/* localdecomp:start func_L07_003AE618 */
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern u8 annihilation_camera[];
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern s32 enemy_take_hit(void *, void *, s32, s32, s32);
extern void arena_record_damage(s32, f32, f32);
extern void crate_debris_spawn(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length_xy(void *);
extern f32 fast_atan2(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern void class_sound_play(s32, s32, void *, s32);
extern void arena_enemy_targeting_update(void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);


void arena_hover_enemy_set_state(s32, s32);

/* Per-frame upkeep of the hovering enemy: on losing all health it is either flung along the
   hit's push (state 14) or explodes at once. In states 8 to 10 it sinks towards half a unit
   above the controller. */
void arena_hover_enemy_common(struct Moby *moby) {
    struct ArenaHoverEnemyL07Vars *pvars;
    struct MobyHit *hit;
    f32 health_before;
    f32 pitch;
    f32 yaw;
    f32 max_pitch;

    pvars = moby->pvar;
    if (moby->state == 1 || moby->state == 0xE) {
        return;
    }
    health_before = pvars->damage_record.health;
    hit = damage_queue_get(moby, 0x10000, 0);
    if (enemy_take_hit(moby, &pvars->reaction, 0, 0, 0) != 0) {
        arena_record_damage(pvars->controller, health_before, pvars->damage_record.health);
    }
    if (pvars->ground_material == 1) {
        crate_debris_spawn(moby, 0x1F, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        explosion_spawn(&moby->position, 0, 5, 10, 10, 3, 20, 0, 0.3f, 0.0f, 0.0f, 2.0f, 0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        enemy_group_kill(moby);
    } else {
        if (pvars->damage_record.health <= 0.0f) {
            if (hit != 0 && 0.0f < vec3_dot(&hit->momentum, &hit->momentum)) {
                pitch = -fast_atan2(vec_length_xy(&hit->momentum), hit->momentum.z);
                max_pitch = 0.34906584f;
                if (max_pitch < pitch) {
                    pitch = max_pitch;
                } else if (pitch < 0.0f) {
                    pitch = 0.0f;
                }
                yaw = fast_atan2(hit->momentum.x, hit->momentum.y);
                dir_from_angles(&pvars->velocity, 1.2f, yaw, pitch);
                arena_hover_enemy_set_state((s32)moby, 0xE);
                return;
            }
            explosion_spawn(&moby->position, 0, 5, 10, 10, 3, 20, 0, 0.3f, 0.0f, 0.0f, 2.0f, 0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            class_sound_play(2, 0, moby, 0x19D2);
            enemy_group_kill(moby);
            return;
        }
        if (pvars->damage_record.swallowed != 0 || pvars->damage_record.sucked_in != 0 || pvars->damage_record.life_state == 2) {
            enemy_group_kill(moby);
            return;
        }
    }
    arena_enemy_targeting_update(moby);
    if ((u8)(moby->state - 8) < 3) {
        if (((ArenaHoverEnemyL07VarsController *)pvars->controller)->unk_18 + 0.5f < moby->position.z) {
            pvars->unk_280 = pvars->unk_280 + 0.00392f;
            moby->position.z = moby->position.z - pvars->unk_280;
            if (moby->position.z < ((ArenaHoverEnemyL07VarsController *)pvars->controller)->unk_18 + 0.5f) {
                moby->position.z = ((ArenaHoverEnemyL07VarsController *)pvars->controller)->unk_18 + 0.5f;
            }
        } else {
            *(s32 *)&pvars->unk_280 = 0;
        }
    } else {
        *(s32 *)&pvars->unk_280 = 0;
    }
    if (moby->in_view != 0) {
        if (vec_distance_squared(annihilation_camera, &moby->position) < 576.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 0x16;
        }
    }
}
/* localdecomp:end func_L07_003AE618 */

/* localdecomp:start func_L07_003AEAA0 */
extern void moby_anim_blend(struct Moby *, s32, s32, s32);
extern void arena_hover_enemy_pick_circle_spot(void *);
extern void moby_set_state(struct Moby *, s32, s32);


/* Puts the hovering enemy into a state: sets its flight tuning, animation and timers to match.
   State 4 also aims it at the controller. */
void arena_hover_enemy_set_state(s32 moby_ptr, s32 state) {
    struct Moby *moby = (struct Moby *)moby_ptr;
    struct ArenaHoverEnemy2Vars *pvars = moby->pvar;

    switch (state) {
    case 1:
        break;
    case 2:
        if (moby->cur_seq != 0) {
            moby_anim_blend(moby, 0, 0, 0);
        }
        break;
    case 3:
        break;
    case 4:
        pvars->unk_68 |= 0x404;
        pvars->unk_50 = 0.0048f;
        pvars->unk_54 = 0.0048f;
        pvars->unk_58 = 0.24000001f;
        moby->mode_flags |= 0x5000;
        *(vu0_q *)&pvars->unk_260 = ((ArenaHoverEnemy2VarsUnk240 *)pvars->unk_240)->unk_10;
        pvars->unk_260.z = moby->position.z;
        break;
    case 5:
        break;
    case 6:
        pvars->unk_68 |= 0x414;
        pvars->unk_50 = 0.0048f;
        pvars->unk_54 = 0.0048f;
        pvars->unk_58 = 0.24000001f;
        arena_hover_enemy_pick_circle_spot(moby);
        break;
    case 7:
        pvars->unk_68 = (pvars->unk_68 | 0x404) & ~0x10;
        pvars->unk_50 = 0.024f;
        pvars->unk_58 = 0.6f;
        pvars->unk_54 = 0.024f;
        if (moby->cur_seq != 0) {
            moby_anim_blend(moby, 0, 0, 2);
        }
        break;
    case 8:
        if (moby->cur_seq != 1) {
            moby_anim_blend(moby, 1, 0, 2);
        }
        break;
    case 9:
        if (moby->cur_seq != 3) {
            moby_anim_blend(moby, 3, 0, 2);
        }
        pvars->unk_284 = 42;
        break;
    case 10:
        pvars->unk_50 = 0.0016000001f;
        pvars->unk_58 = 0.060000002f;
        pvars->unk_54 = 0.0016000001f;
        if (moby->cur_seq != 3) {
            moby_anim_blend(moby, 3, 0, 2);
        }
        break;
    case 11:
    case 12:
    case 13:
        break;
    case 14:
        pvars->unk_284 = 25;
        break;
    }
    moby_set_state(moby, state, -1);
}
/* localdecomp:end func_L07_003AEAA0 */
