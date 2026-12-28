#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/annihilation_nation_records.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `arena_blade_enemy_update` in
 * src/levels/07_annihilation_nation/vehicles/arena_hover_enemy_bob.c. Constants changed from PAL
 * to NTSC-U: 37 -> 45 and 250 -> 300 frames, per-frame rates x 5/6 or (5/6)^2, frame count not
 * scaled by 5/6.
 */
extern f32 fast_sin_us(f32);

/* localdecomp:start func_L07_003BB8B8 */
#include "vu0.h"
extern u8 *annihilation_moby_base_us;
extern u8 *cuboids_annihilation_us;
extern s32 *map_path_table_annihilation_us[];

/* Per-frame update of the bladed arena enemy (class 0x19BE and its variants): setup and damage,
   then states for spawning, following paths, waiting, closing in, swinging its blades and attack
   runs. */
void arena_blade_enemy_update_us(struct Moby *obj) {
    extern void arena_blade_enemy_init_us(struct Moby *);
    extern void arena_blade_enemy_common_update(struct Moby *);
    extern void arena_blade_enemy_orient_us(struct Moby *, f32 *);
    extern s32 arena_blade_enemy_may_engage(void *);
    extern void arena_blade_enemy_set_state_us(void *, s32);
    extern void arena_blade_enemy_begin(void *);
    extern void arena_blade_enemy_patrol(void *);
    extern void arena_blade_enemy_disengage(struct Moby *);
    extern void func_U_L07_003BCDC0(void *);
    extern void arena_blade_enemy_swing(void *);
    extern void arena_blade_enemy_end_swing_us(void *);
    extern void arena_blade_enemy_attack_run(void *);
    extern void arena_blade_enemy_blade_damage(struct Moby *);
    extern void arena_blade_enemy_record_trails(struct Moby *);
    extern void arena_blade_enemy_draw_trails(void *);
    extern s32 moby_state_entered(struct Moby *);
    extern s32 timer_tick_short_us(void *);
    extern void teleport_fade_start(void *, void *, void *, s32, s32, s32, s32, s32, s32, s32);
    extern s32 path_nearest_point(void *, s32 *, s32);
    extern s32 walker_follow_path_by_index(void *, s32);
    extern s32 walker_step_in_place(void *);
    extern s32 enemy_knockback_update(void *, void *);
    extern s32 walker_step_facing_point(void *, void *);
    extern f32 dist2_xy(void *, void *);
    extern f32 moby_anim_frame_number(void *);
    extern void draw_callback2_add(void (*)(void *), void *);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    extern f32 rand_angle_us(void);
    struct ArenaBladeEnemyVars *s;
    union { vu0_q q; vu0_v4 v; } saved;
    union { vu0_q q; vu0_v4 v; } tmp;
    f32 d;

    if (obj->state == 0) {
        arena_blade_enemy_init_us(obj);
    }
    arena_blade_enemy_common_update(obj);
    saved.q = *(vu0_q *)&obj->position;
    s = obj->pvar;

    switch (obj->state) {
    case 2:
        if (moby_state_entered(obj) != 0) {
            s->timer_4F6 = s->unk_4F4;
        }
        if (arena_blade_enemy_may_engage(obj) != 0) {
            if (timer_tick_short_us(&s->timer_4F6) != 0) {
                arena_blade_enemy_set_state_us(obj, 3);
            }
        }
        break;
    case 3: {
        u8 *base = annihilation_moby_base_us + (s->moby_index << 8);
        teleport_fade_start(obj, base + 0x10, base + 0xF0, 0, 2, 3, 0x2D, 0x2D, 0xFF8040, 0x8F1010);
        arena_blade_enemy_begin(obj);
        break;
    }
    case 4:
        if (moby_state_entered(obj) != 0) {
            s32 *p = map_path_table_annihilation_us[s->path_index];
            s32 v;
            s->unk_214 = p;
            tmp.q = *(vu0_q *)&obj->position;
            v = path_nearest_point(&tmp, p, 0);
            s->path_point = v;
            if ((p[0] >> 1) < (s16)v) {
                s->path_end_point = 0;
            } else {
                s->path_end_point = *(u16 *)p - 1;
            }
        }
        if (arena_blade_enemy_may_engage(obj) != 0) {
            arena_blade_enemy_set_state_us(obj, 0xA);
        } else if (walker_follow_path_by_index(obj, s->path_index) != 0) {
            arena_blade_enemy_set_state_us(obj, 4);
        }
        break;
    case 5:
        walker_step_in_place(obj);
        if (arena_blade_enemy_may_engage(obj) != 0) {
            arena_blade_enemy_set_state_us(obj, 0xA);
        }
        break;
    case 10:
        walker_step_in_place(obj);
        if (obj->anim_flags & 2) {
            func_U_L07_003BCDC0(obj);
        }
        break;
    case 6:
        if (moby_state_entered(obj) != 0) {
            s32 *p = map_path_table_annihilation_us[s->path_index2];
            s32 v;
            s->unk_214 = p;
            tmp.q = *(vu0_q *)&obj->position;
            v = path_nearest_point(&tmp, p, 1);
            s->path_point = v;
            s->path_end_point = 0;
        }
        if (arena_blade_enemy_may_engage(obj) != 0) {
            arena_blade_enemy_set_state_us(obj, 0xB);
        } else if (walker_follow_path_by_index(obj, s->path_index2) != 0) {
            arena_blade_enemy_patrol(obj);
        }
        break;
    case 7:
        if (arena_blade_enemy_may_engage(obj) != 0) {
            arena_blade_enemy_attack_run(obj);
        }
        break;
    case 8:
        walker_step_in_place(obj);
        if ((enemy_knockback_update(obj, &s->reaction) & 2) != 0) {
            if (*(long *)&s->path == -1) {
                arena_blade_enemy_set_state_us(obj, 9);
            } else {
                arena_blade_enemy_attack_run(obj);
            }
        }
        break;
    case 9:
        if (moby_state_entered(obj) != 0) {
            s->timer_4F6 = 0x12C;
        }
        if (arena_blade_enemy_may_engage(obj) != 0) {
            func_U_L07_003BCDC0(obj);
        } else if (timer_tick_short_us(&s->timer_4F6) != 0) {
            arena_blade_enemy_disengage(obj);
        }
        break;
    case 11:
        if (moby_state_entered(obj) != 0) {
            s32 *p = map_path_table_annihilation_us[s->path_index2];
            s32 v;
            s->unk_214 = p;
            tmp.q = *(vu0_q *)&obj->position;
            v = path_nearest_point(&tmp, p, 1);
            s->path_point = v;
            s->path_end_point = *(u16 *)p - 1;
        }
        if (arena_blade_enemy_may_engage(obj) == 0) {
            arena_blade_enemy_set_state_us(obj, 9);
        } else if (walker_follow_path_by_index(obj, s->path_index2) != 0) {
            arena_blade_enemy_set_state_us(obj, 0xC);
        }
        break;
    case 12:
        if (moby_state_entered(obj) != 0) {
            struct ArenaBladeEnemyRecord *q = &s->walker_radius;
            q->unk_38 |= 0x10;
        }
        walker_step_facing_point(obj, &s->target_info.position);
        if (arena_blade_enemy_may_engage(obj) == 0) {
            arena_blade_enemy_set_state_us(obj, 9);
        } else if (timer_tick_short_us(&s->timer_4F8) != 0) {
            d = dist2_xy(&obj->position, &s->target_info.position);
            if (d < 6.25f) {
                arena_blade_enemy_swing(obj);
            }
        }
        break;
    case 13:
    case 14:
        walker_step_in_place(obj);
        d = moby_anim_frame_number(obj);
        if (d > 10.0f) {
            s->timer_4F6 += 1;
            if (s->timer_4F6 % 2 == 0) {
                arena_blade_enemy_record_trails(obj);
            }
            draw_callback2_add(arena_blade_enemy_draw_trails, obj);
        }
        if (d > 13.0f && d < 16.0f) {
            arena_blade_enemy_blade_damage(obj);
        }
        walker_step_in_place(obj);
        if (obj->anim_flags & 2) {
            arena_blade_enemy_end_swing_us(obj);
        }
        break;
    case 15:
        walker_step_in_place(obj);
        if (obj->anim_flags & 2) {
            arena_blade_enemy_set_state_us(obj, 0xC);
        }
        break;
    case 16:
        if (moby_state_entered(obj) != 0) {
            struct ArenaBladeEnemyRecord *q = &s->walker_radius;
            s32 *p;
            s32 v;

            q->unk_38 |= 0x10;
            q->unk_20 = 0.0022222223f;
            q->unk_28 = 0.083333336f;
            q->unk_14 = DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME;
            q->unk_24 = 0.0022222223f;
            q->unk_1C = DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME;
            q->unk_18 = DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME;
            p = map_path_table_annihilation_us[s->path];
            s->unk_214 = p;
            tmp.q = *(vu0_q *)&obj->position;
            v = path_nearest_point(&tmp, p, 0);
            s->path_point = v;
            if ((p[0] >> 1) < (s16)v) {
                s->path_end_point = 0;
            } else {
                s->path_end_point = *(u16 *)p - 1;
            }
        }
        if (arena_blade_enemy_may_engage(obj) != 0) {
            s->timer_4F6 += 1;
            if (s->timer_4F6 % 2 == 0) {
                arena_blade_enemy_record_trails(obj);
            }
            draw_callback2_add(arena_blade_enemy_draw_trails, obj);
            arena_blade_enemy_blade_damage(obj);
            if (walker_follow_path_by_index(obj, s->path) != 0) {
                arena_blade_enemy_set_state_us(obj, 0x10);
            }
        } else {
            arena_blade_enemy_set_state_us(obj, 7);
        }
        break;
    case 17:
        if (moby_state_entered(obj) != 0) {
            struct ArenaBladeEnemyRecord *q = &s->walker_radius;
            f32 ang;
            q->unk_38 |= 0x10;
            q->unk_20 = 0.1388889f;
            q->unk_28 = 0.16666667f;
            q->unk_14 = DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME;
            q->unk_24 = 0.1388889f;
            q->unk_1C = DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME;
            q->unk_18 = DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME;
            ang = rand_angle_us();
            tmp.v.x = fast_cos_us(ang) * s->unk_3A8;
            tmp.v.y = fast_sin_us(ang) * s->unk_3A8;
            tmp.v.z = 0.0f;
            vec_add_ba(&s->point2, (cuboids_annihilation_us + (s->cuboid_index << 7) + 0x30), &tmp.v);
        }
        if (arena_blade_enemy_may_engage(obj) != 0) {
            s->timer_4F6 += 1;
            if (s->timer_4F6 % 2 == 0) {
                arena_blade_enemy_record_trails(obj);
            }
            draw_callback2_add(arena_blade_enemy_draw_trails, obj);
            arena_blade_enemy_blade_damage(obj);
            if ((walker_step_facing_point(obj, &s->point2) & 0x80) != 0) {
                arena_blade_enemy_set_state_us(obj, 0x11);
            }
        } else {
            arena_blade_enemy_set_state_us(obj, 7);
        }
        break;
    case 1:
    default:
        break;
    }
    arena_blade_enemy_orient_us(obj, (f32 *)&saved);
}
/* localdecomp:end func_L07_003BB8B8 */
