#include "common.h"
#include "names/levels/data_07.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L07_003ADF68 */
extern u8 zero_vector[8];

extern void arena_hover_enemy_init(u8 *);
extern void arena_hover_enemy_common(u8 *);
extern s32 timer_tick_short(u8 *);
extern void arena_hover_enemy_set_state(s32, s32);
extern void arena_hover_enemy_move(u8 *, void *, void *);
extern void func_L07_003AEF58();
extern void arena_hover_enemy_charge_step(u8 *, void *);
extern void hover_tilt_by_velocity(u8 *, void *, f32);
extern void arena_hover_enemy_ball_hit(u8 *, s32, f32);
extern s32 arena_hover_enemy_check_token(u8 *);
extern void arena_hover_enemy_circle(u8 *);
extern s32 enemy_group_token_take(u8 *, u8 *);
extern f32 dist2_xy(void *, void *);
extern void vec_offset_by_angle_xy(void *, void *, f32, f32);
extern f32 angle_add(f32, f32);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00451FE0(void *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                              f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                              s32 h, s32 k);
extern void enemy_group_kill(void *);
extern s32 moby_play_sound(s32, s32, void *);

/* Update of the arena's hovering enemy. It runs the state machine: fly into the arena, circle
   the controller until it gets the group's attack token, line up, spin up its animation, charge
   the target, and explode after being knocked away. */
void arena_hover_enemy_update(u8 *moby) {
    u8 *pvars;
    vu0_v4 point;
    vu0_v4 *point_ptr;

    if (moby[0x20] == 0) {
        arena_hover_enemy_init(moby);
    }
    arena_hover_enemy_common(moby);
    pvars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 1:
        break;
    case 2:
        if (timer_tick_short(pvars + 0x24E) != 0) {
            arena_hover_enemy_set_state((s32)moby, 3);
        }
        break;
    case 3:
        arena_hover_enemy_set_state((s32)moby, 4);
        /* fall through */
    case 4:
        arena_hover_enemy_move(moby, pvars + 0x260, func_L07_003AEF58);
        if (dist2_xy(moby + 0x10, *(u8 **)(pvars + 0x240) + 0x10) < 484.0f) {
            pvars[0x25E] = 1;
            arena_hover_enemy_set_state((s32)moby, 6);
        }
        break;
    case 6:
        arena_hover_enemy_circle(moby);
        if (enemy_group_token_take(*(u8 **)(pvars + 0x240), moby) != 0) {
            arena_hover_enemy_set_state((s32)moby, 7);
        }
        break;
    case 7:
        if (arena_hover_enemy_check_token(moby) != 0) {
            vec_offset_by_angle_xy(&point, pvars + 0x220, *(f32 *)(pvars + 0x254), 2.5f);
            arena_hover_enemy_move(moby, &point, arena_hover_enemy_charge_step);
            if (dist2_xy(moby + 0x10, pvars + 0x220) < 9.0f) {
                arena_hover_enemy_set_state((s32)moby, 8);
            }
        }
        break;
    case 8:
        arena_hover_enemy_move(moby, moby + 0x10, func_L07_003AEF58);
        if (arena_hover_enemy_check_token(moby) != 0) {
            if (moby[0x60] & 2) {
                arena_hover_enemy_set_state((s32)moby, 9);
            }
        }
        break;
    case 9:
        arena_hover_enemy_move(moby, moby + 0x10, func_L07_003AEF58);
        *(f32 *)(moby + 0x48) = 1.0f - (f32) * (s16 *)(pvars + 0x284) / 42.0f;
        if (arena_hover_enemy_check_token(moby) != 0) {
            if (timer_tick_short(pvars + 0x284) != 0) {
                arena_hover_enemy_set_state((s32)moby, 10);
            }
        }
        break;
    case 10:
        if (arena_hover_enemy_check_token(moby) != 0) {
            arena_hover_enemy_charge_step(moby, pvars + 0x220);
            hover_tilt_by_velocity(moby, zero_vector, 0.0f);
            arena_hover_enemy_ball_hit(moby, 0, 0.0f);
            if (dist2_xy(moby + 0x10, pvars + 0x220) > 225.0f) {
                arena_hover_enemy_set_state((s32)moby, 7);
            }
        }
        break;
    /* Knocked away: it flies along the velocity at pvars +0xD0, spinning, until the timer runs
       out or it hits something. */
    case 14: {
        u8 *position = moby + 0x10;
        *(f32 *)(moby + 0xF8) = angle_add(*(f32 *)(moby + 0xF8), 0.50265485f);
        point_ptr = &point;
        vec_add_ba(moby + 0x10, moby + 0x10, pvars + 0xD0);
        point = *(vu0_v4 *)(moby + 0x10);
        point.z = point.z + 0.8f;
        if (timer_tick_short(pvars + 0x284) != 0 || coll_sphere_push(point_ptr, 0, moby, 0.9f) != 0) {
            explosion_spawn(position, 0, 5, 0xA, 0xA, 3, 0x14, 0, 0.3f, 0.0f, (f32)pvars[0x135], 1.0f,
                              0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                              0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            func_L01_00451FE0(moby, 0x1F, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23,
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
typedef struct {
    u8 pad0[0x30];
    f32 f30;
    f32 f34;
    u8 pad38[8];
    f32 f40;
    u8 pad44[0x18];
    f32 f5c;
    f32 f60;
    u8 pad64[0xB8];
    s32 f11c;
    f32 hp;
    s16 life;
    u8 pad126[14];
    u8 d0;
    u8 d1;
    u8 d2;
    u8 pad137[0x39];
    u8 b170;
    u8 b171;
    u8 b172;
    u8 pad173[0x35];
    u8 b1a8;
    u8 pad1a9[0x9B];
    void (*cb244)(int *);
    void (*cb248)(s32);
    s16 h24c;
    u8 pad24e[15];
    u8 b25d;
    u8 pad25e[1];
    u8 b25f;
} ArenaHoverEnemyVars;

extern s32 arena_get_mode(u8 *);
extern f32 annihilation_mode_scale(s32);
extern void moby_class_change(void *, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
void arena_hover_enemy_activate(int *);
void arena_hover_enemy_reset(s32);

/* Initializes the hovering enemy: scales health and damage by the arena mode (changing class in
   modes 1 and 3), sets its movement tuning and its activate and reset callbacks, then resets it. */
void arena_hover_enemy_init(u8 *moby) {
    ArenaHoverEnemyVars *pvars = *(ArenaHoverEnemyVars **)(moby + 0x68);
    s32 kind = arena_get_mode(moby);
    u8 *health_block = (u8 *)pvars + 0x120;
    f32 scale = annihilation_mode_scale(kind);

    *(s16 *)(health_block + 4) = pvars->life * scale;
    pvars->hp = *(s16 *)(health_block + 4);
    health_block[0x14] = pvars->d0 * scale;
    health_block[0x15] = pvars->d1 * scale;
    health_block[0x16] = pvars->d2 * scale;
    if (kind == 1 || kind == 3) {
        moby_class_change(moby, 0x1D88, 0x19D2);
    }
    health_block[0x28] = 20;
    *(f32 *)(health_block + 0x10) = 0.25f;
    health_block[9] = 0;
    health_block[0x2A] = 14;
    pvars->f11c = 0;
    pvars->b170 = 5;
    pvars->b1a8 = 255;
    pvars->b171 = 255;
    pvars->b172 = 255;
    pvars->f30 = 0.8f;
    pvars->f34 = -0.3f;
    pvars->f40 = 3.1415927f;
    pvars->f60 = 0.7853982f;
    pvars->f5c = 0.00392f;
    walker_set_params(moby, 0.0048f, 0.24000001f, 0.0025132743f, 0.12566371f);
    pvars->cb244 = arena_hover_enemy_activate;
    pvars->cb248 = arena_hover_enemy_reset;
    pvars->b25d = 6;
    pvars->h24c = -1;
    pvars->b25f = 7;
    arena_hover_enemy_reset((s32)moby);
}
/* localdecomp:end func_L07_003AE410 */

/* localdecomp:start func_L07_003AE618 */
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern u8 annihilation_camera[];
extern s32 damage_queue_get(void *, s32, s32);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern void arena_record_damage(s32, f32, f32);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void enemy_group_kill(void *);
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
void arena_hover_enemy_common(u8 *moby) {
    u8 *pvars;
    u8 *hit;
    f32 health_before;
    f32 pitch;
    f32 yaw;
    f32 max_pitch;

    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 1 || moby[0x20] == 0xE) {
        return;
    }
    health_before = *(f32 *)(pvars + 0x120);
    hit = (u8 *)damage_queue_get(moby, 0x10000, 0);
    if (func_L01_00452FB0(moby, pvars + 0x160, 0, 0, 0) != 0) {
        arena_record_damage(*(s32 *)(pvars + 0x240), health_before, *(f32 *)(pvars + 0x120));
    }
    if (*(s32 *)(pvars + 0x108) == 1) {
        func_L01_00451FE0(moby, 0x1F, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        explosion_spawn(moby + 0x10, 0, 5, 10, 10, 3, 20, 0, 0.3f, 0.0f, 0.0f, 2.0f, 0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        enemy_group_kill(moby);
    } else {
        if (*(f32 *)(pvars + 0x120) <= 0.0f) {
            if (hit != 0 && 0.0f < vec3_dot(hit + 0x10, hit + 0x10)) {
                pitch = -fast_atan2(vec_length_xy(hit + 0x10), *(f32 *)(hit + 0x18));
                max_pitch = 0.34906584f;
                if (max_pitch < pitch) {
                    pitch = max_pitch;
                } else if (pitch < 0.0f) {
                    pitch = 0.0f;
                }
                yaw = fast_atan2(*(f32 *)(hit + 0x10), *(f32 *)(hit + 0x14));
                dir_from_angles(pvars + 0xD0, 1.2f, yaw, pitch);
                arena_hover_enemy_set_state((s32)moby, 0xE);
                return;
            }
            explosion_spawn(moby + 0x10, 0, 5, 10, 10, 3, 20, 0, 0.3f, 0.0f, 0.0f, 2.0f, 0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            class_sound_play(2, 0, moby, 0x19D2);
            enemy_group_kill(moby);
            return;
        }
        if (pvars[0x14E] != 0 || pvars[0x150] != 0 || pvars[0x12E] == 2) {
            enemy_group_kill(moby);
            return;
        }
    }
    arena_enemy_targeting_update(moby);
    if ((u8)(moby[0x20] - 8) < 3) {
        if (*(f32 *)(*(u8 **)(pvars + 0x240) + 0x18) + 0.5f < *(f32 *)(moby + 0x18)) {
            *(f32 *)(pvars + 0x280) = *(f32 *)(pvars + 0x280) + 0.00392f;
            *(f32 *)(moby + 0x18) = *(f32 *)(moby + 0x18) - *(f32 *)(pvars + 0x280);
            if (*(f32 *)(moby + 0x18) < *(f32 *)(*(u8 **)(pvars + 0x240) + 0x18) + 0.5f) {
                *(f32 *)(moby + 0x18) = *(f32 *)(*(u8 **)(pvars + 0x240) + 0x18) + 0.5f;
            }
        } else {
            *(s32 *)(pvars + 0x280) = 0;
        }
    } else {
        *(s32 *)(pvars + 0x280) = 0;
    }
    if (moby[0x31] != 0) {
        if (vec_distance_squared(annihilation_camera, moby + 0x10) < 576.0f) {
            moby_ground_probe(moby);
            moby[0x6F] = 0x16;
        }
    }
}
/* localdecomp:end func_L07_003AE618 */

/* localdecomp:start func_L07_003AEAA0 */
typedef int Quad_003AEAA0 __attribute__((mode(TI)));
extern void moby_anim_blend(u8 *, s32, s32, s32);
extern void arena_hover_enemy_pick_circle_spot(void *);
extern void moby_set_state(u8 *, s32, s32);

/* Puts the hovering enemy into a state: sets its flight tuning, animation and timers to match.
   State 4 also aims it at the controller. */
void arena_hover_enemy_set_state(s32 moby_ptr, s32 state) {
    u8 *moby = (u8 *)moby_ptr;
    u8 *pvars = *(u8 **)(moby + 0x68);

    switch (state) {
    case 1:
        break;
    case 2:
        if (moby[0x43] != 0) {
            moby_anim_blend(moby, 0, 0, 0);
        }
        break;
    case 3:
        break;
    case 4:
        *(s32 *)(pvars + 0x68) |= 0x404;
        *(f32 *)(pvars + 0x50) = 0.0048f;
        *(f32 *)(pvars + 0x54) = 0.0048f;
        *(f32 *)(pvars + 0x58) = 0.24000001f;
        *(u16 *)(moby + 0x34) |= 0x5000;
        *(Quad_003AEAA0 *)(pvars + 0x260) = *(Quad_003AEAA0 *)(*(u8 **)(pvars + 0x240) + 0x10);
        *(f32 *)(pvars + 0x268) = *(f32 *)(moby + 0x18);
        break;
    case 5:
        break;
    case 6:
        *(s32 *)(pvars + 0x68) |= 0x414;
        *(f32 *)(pvars + 0x50) = 0.0048f;
        *(f32 *)(pvars + 0x54) = 0.0048f;
        *(f32 *)(pvars + 0x58) = 0.24000001f;
        arena_hover_enemy_pick_circle_spot(moby);
        break;
    case 7:
        *(s32 *)(pvars + 0x68) = (*(s32 *)(pvars + 0x68) | 0x404) & ~0x10;
        *(f32 *)(pvars + 0x50) = 0.024f;
        *(f32 *)(pvars + 0x58) = 0.6f;
        *(f32 *)(pvars + 0x54) = 0.024f;
        if (moby[0x43] != 0) {
            moby_anim_blend(moby, 0, 0, 2);
        }
        break;
    case 8:
        if (moby[0x43] != 1) {
            moby_anim_blend(moby, 1, 0, 2);
        }
        break;
    case 9:
        if (moby[0x43] != 3) {
            moby_anim_blend(moby, 3, 0, 2);
        }
        *(s16 *)(pvars + 0x284) = 42;
        break;
    case 10:
        *(f32 *)(pvars + 0x50) = 0.0016000001f;
        *(f32 *)(pvars + 0x58) = 0.060000002f;
        *(f32 *)(pvars + 0x54) = 0.0016000001f;
        if (moby[0x43] != 3) {
            moby_anim_blend(moby, 3, 0, 2);
        }
        break;
    case 11:
    case 12:
    case 13:
        break;
    case 14:
        *(s16 *)(pvars + 0x284) = 25;
        break;
    }
    moby_set_state(moby, state, -1);
}
/* localdecomp:end func_L07_003AEAA0 */
