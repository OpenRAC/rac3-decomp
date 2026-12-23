#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L07_003BD1E8 (src/levels/07_annihilation_nation/L07_003BCDD0.c): 37 -> 45 and 250 -> 300 frames, per-frame rates x 5/6 or (5/6)^2, frame count not scaled by 5/6 */
extern f32 fe_func_0038D0B0(f32);
extern f32 fe_func_0038D0B0(f32);

/* localdecomp:start func_L07_003BB8B8 */
#include "vu0.h"
typedef int Quad_003BD1E8 __attribute__((mode(TI)));
extern u8 *annihilation_moby_base_us;
extern u8 *cuboids_annihilation_us;
extern s32 *map_path_table_annihilation_us[];

void arena_blade_enemy_update_us(u8 *obj) {
    extern void arena_blade_enemy_init_us(u8 *);
    extern void arena_blade_enemy_common_update(u8 *);
    extern void arena_blade_enemy_orient_us(u8 *, f32 *);
    extern s32 arena_blade_enemy_may_engage(void *);
    extern void arena_blade_enemy_set_state_us(void *, s32);
    extern void arena_blade_enemy_begin(void *);
    extern void arena_blade_enemy_patrol(void *);
    extern void arena_blade_enemy_disengage(char *);
    extern void func_U_L07_003BCDC0(void *);
    extern void arena_blade_enemy_swing(void *);
    extern void arena_blade_enemy_end_swing_us(void *);
    extern void arena_blade_enemy_attack_run(void *);
    extern void arena_blade_enemy_blade_damage(u8 *);
    extern void arena_blade_enemy_record_trails(u8 *);
    extern void arena_blade_enemy_draw_trails(void *);
    extern s32 moby_state_entered(u8 *);
    extern s32 fe_func_0038CB00(void *);
    extern void teleport_fade_start(void *, void *, void *, s32, s32, s32, s32, s32, s32, s32);
    extern s32 path_nearest_point(void *, s32 *, s32);
    extern s32 walker_follow_path_by_index(void *, s32);
    extern s32 walker_step_in_place(void *);
    extern s32 enemy_knockback_update(void *, void *);
    extern s32 walker_step_facing_point(void *, void *);
    extern f32 dist2_xy(void *, void *);
    extern f32 moby_anim_frame_number(void *);
    extern void draw_callback2_add(void (*)(void *), void *);
    extern f32 fe_func_0038D098(f32);
    extern f32 fe_func_0038D0B0(f32);
    extern f32 fe_func_00382538(void);
    u8 *s;
    union { Quad_003BD1E8 q; vu0_v4 v; } saved;
    union { Quad_003BD1E8 q; vu0_v4 v; } tmp;
    f32 d;

    if (obj[0x20] == 0) {
        arena_blade_enemy_init_us(obj);
    }
    arena_blade_enemy_common_update(obj);
    saved.q = *(Quad_003BD1E8 *)(obj + 0x10);
    s = *(u8 **)(obj + 0x68);

    switch (obj[0x20]) {
    case 2:
        if (moby_state_entered(obj) != 0) {
            *(s16 *)(s + 0x4F6) = *(s16 *)(s + 0x4F4);
        }
        if (arena_blade_enemy_may_engage(obj) != 0) {
            if (fe_func_0038CB00(s + 0x4F6) != 0) {
                arena_blade_enemy_set_state_us(obj, 3);
            }
        }
        break;
    case 3: {
        u8 *base = annihilation_moby_base_us + (*(s32 *)(s + 0x3AC) << 8);
        teleport_fade_start(obj, base + 0x10, base + 0xF0, 0, 2, 3, 0x2D, 0x2D, 0xFF8040, 0x8F1010);
        arena_blade_enemy_begin(obj);
        break;
    }
    case 4:
        if (moby_state_entered(obj) != 0) {
            s32 *p = map_path_table_annihilation_us[*(s32 *)(s + 0x398)];
            s32 v;
            *(s32 **)(s + 0x214) = p;
            tmp.q = *(Quad_003BD1E8 *)(obj + 0x10);
            v = path_nearest_point(&tmp, p, 0);
            *(s16 *)(s + 0x218) = v;
            if ((p[0] >> 1) < (s16)v) {
                *(s16 *)(s + 0x21A) = 0;
            } else {
                *(s16 *)(s + 0x21A) = *(u16 *)p - 1;
            }
        }
        if (arena_blade_enemy_may_engage(obj) != 0) {
            arena_blade_enemy_set_state_us(obj, 0xA);
        } else if (walker_follow_path_by_index(obj, *(s32 *)(s + 0x398)) != 0) {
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
        if (obj[0x60] & 2) {
            func_U_L07_003BCDC0(obj);
        }
        break;
    case 6:
        if (moby_state_entered(obj) != 0) {
            s32 *p = map_path_table_annihilation_us[*(s32 *)(s + 0x39C)];
            s32 v;
            *(s32 **)(s + 0x214) = p;
            tmp.q = *(Quad_003BD1E8 *)(obj + 0x10);
            v = path_nearest_point(&tmp, p, 1);
            *(s16 *)(s + 0x218) = v;
            *(s16 *)(s + 0x21A) = 0;
        }
        if (arena_blade_enemy_may_engage(obj) != 0) {
            arena_blade_enemy_set_state_us(obj, 0xB);
        } else if (walker_follow_path_by_index(obj, *(s32 *)(s + 0x39C)) != 0) {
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
        if ((enemy_knockback_update(obj, s + 0x70) & 2) != 0) {
            if (*(long *)(s + 0x3A0) == -1) {
                arena_blade_enemy_set_state_us(obj, 9);
            } else {
                arena_blade_enemy_attack_run(obj);
            }
        }
        break;
    case 9:
        if (moby_state_entered(obj) != 0) {
            *(s16 *)(s + 0x4F6) = 0x12C;
        }
        if (arena_blade_enemy_may_engage(obj) != 0) {
            func_U_L07_003BCDC0(obj);
        } else if (fe_func_0038CB00(s + 0x4F6) != 0) {
            arena_blade_enemy_disengage(obj);
        }
        break;
    case 11:
        if (moby_state_entered(obj) != 0) {
            s32 *p = map_path_table_annihilation_us[*(s32 *)(s + 0x39C)];
            s32 v;
            *(s32 **)(s + 0x214) = p;
            tmp.q = *(Quad_003BD1E8 *)(obj + 0x10);
            v = path_nearest_point(&tmp, p, 1);
            *(s16 *)(s + 0x218) = v;
            *(s16 *)(s + 0x21A) = *(u16 *)p - 1;
        }
        if (arena_blade_enemy_may_engage(obj) == 0) {
            arena_blade_enemy_set_state_us(obj, 9);
        } else if (walker_follow_path_by_index(obj, *(s32 *)(s + 0x39C)) != 0) {
            arena_blade_enemy_set_state_us(obj, 0xC);
        }
        break;
    case 12:
        if (moby_state_entered(obj) != 0) {
            u8 *q = s + 0x150;
            *(u32 *)(q + 0x38) |= 0x10;
        }
        walker_step_facing_point(obj, s + 0x130);
        if (arena_blade_enemy_may_engage(obj) == 0) {
            arena_blade_enemy_set_state_us(obj, 9);
        } else if (fe_func_0038CB00(s + 0x4F8) != 0) {
            d = dist2_xy(obj + 0x10, s + 0x130);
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
            *(u16 *)(s + 0x4F6) += 1;
            if (*(u16 *)(s + 0x4F6) % 2 == 0) {
                arena_blade_enemy_record_trails(obj);
            }
            draw_callback2_add(arena_blade_enemy_draw_trails, obj);
        }
        if (d > 13.0f && d < 16.0f) {
            arena_blade_enemy_blade_damage(obj);
        }
        walker_step_in_place(obj);
        if (obj[0x60] & 2) {
            arena_blade_enemy_end_swing_us(obj);
        }
        break;
    case 15:
        walker_step_in_place(obj);
        if (obj[0x60] & 2) {
            arena_blade_enemy_set_state_us(obj, 0xC);
        }
        break;
    case 16:
        if (moby_state_entered(obj) != 0) {
            u8 *q = s + 0x150;
            s32 *p;
            s32 v;

            *(u32 *)(q + 0x38) |= 0x10;
            *(f32 *)(q + 0x20) = 0.0022222223f;
            *(f32 *)(q + 0x28) = 0.083333336f;
            *(f32 *)(q + 0x14) = 0.0034906587f;
            *(f32 *)(q + 0x24) = 0.0022222223f;
            *(f32 *)(q + 0x1C) = 0.104719765f;
            *(f32 *)(q + 0x18) = 0.0034906587f;
            p = map_path_table_annihilation_us[*(s32 *)(s + 0x3A0)];
            *(s32 **)(s + 0x214) = p;
            tmp.q = *(Quad_003BD1E8 *)(obj + 0x10);
            v = path_nearest_point(&tmp, p, 0);
            *(s16 *)(s + 0x218) = v;
            if ((p[0] >> 1) < (s16)v) {
                *(s16 *)(s + 0x21A) = 0;
            } else {
                *(s16 *)(s + 0x21A) = *(u16 *)p - 1;
            }
        }
        if (arena_blade_enemy_may_engage(obj) != 0) {
            *(u16 *)(s + 0x4F6) += 1;
            if (*(u16 *)(s + 0x4F6) % 2 == 0) {
                arena_blade_enemy_record_trails(obj);
            }
            draw_callback2_add(arena_blade_enemy_draw_trails, obj);
            arena_blade_enemy_blade_damage(obj);
            if (walker_follow_path_by_index(obj, *(s32 *)(s + 0x3A0)) != 0) {
                arena_blade_enemy_set_state_us(obj, 0x10);
            }
        } else {
            arena_blade_enemy_set_state_us(obj, 7);
        }
        break;
    case 17:
        if (moby_state_entered(obj) != 0) {
            u8 *q = s + 0x150;
            f32 ang;
            *(u32 *)(q + 0x38) |= 0x10;
            *(f32 *)(q + 0x20) = 0.1388889f;
            *(f32 *)(q + 0x28) = 0.16666667f;
            *(f32 *)(q + 0x14) = 0.0069813174f;
            *(f32 *)(q + 0x24) = 0.1388889f;
            *(f32 *)(q + 0x1C) = 0.41887906f;
            *(f32 *)(q + 0x18) = 0.0069813174f;
            ang = fe_func_00382538();
            tmp.v.x = fe_func_0038D098(ang) * *(f32 *)(s + 0x3A8);
            tmp.v.y = fe_func_0038D0B0(ang) * *(f32 *)(s + 0x3A8);
            tmp.v.z = 0.0f;
            vec_add_ba((vu0_v4 *)(s + 0x360), (vu0_v4 *)(cuboids_annihilation_us + (*(s32 *)(s + 0x3A4) << 7) + 0x30), &tmp.v);
        }
        if (arena_blade_enemy_may_engage(obj) != 0) {
            *(u16 *)(s + 0x4F6) += 1;
            if (*(u16 *)(s + 0x4F6) % 2 == 0) {
                arena_blade_enemy_record_trails(obj);
            }
            draw_callback2_add(arena_blade_enemy_draw_trails, obj);
            arena_blade_enemy_blade_damage(obj);
            if ((walker_step_facing_point(obj, s + 0x360) & 0x80) != 0) {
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
