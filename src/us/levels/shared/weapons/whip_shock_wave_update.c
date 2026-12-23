#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00394AF0 (src/levels/shared/L01_00391F98.c). */
#include "common.h"
#include "vu0.h"
extern void func_00388830(void *dst, void *src, f32 scale);
extern void vec_copy_unless_flag(void *, void *);
extern void func_00388830(void *, void *, f32);
extern void func_003BD360(u8 *);
extern void func_00388830(void *out, void *in, f32 length);
extern void func_003BD360(u8 *);
#include "vu0.h"
extern void func_003BD360(u8 *);
#include "vu0.h"
extern void func_00388830(void *, void *, f32);
#include "vu0.h"
extern void func_00388830(void *, void *, f32);
#include "vu0.h"
extern void func_00388830(void *, void *, f32);
#include "vu0.h"
extern void func_00388830(void *, void *, f32);
#include "vu0.h"
#include "vu0.h"
extern float fe_func_00382538(void),func_0037E250(float,float),func_L01_00443A18(float,float);
extern void fe_func_0038D890(void *,void *,void *,float),func_00388830(void *,void *,float);
#include "vu0.h"
#include "vu0.h"
extern void func_00388830(void *dst, void *src, f32 s);


/* localdecomp:start func_L01_00393690 */
#include "vu0.h"
extern s32 D_L01_001DFBC0_00393690;
extern u8 arcing_shot_weapon_row_us[];
extern u8 weapon_table_l01_us[][240];
typedef struct { u8 pad[0x20]; f32 strength; s32 pad24; s32 frames, timer; } WhipWaveCameraShakeView;
extern WhipWaveCameraShakeView camera_transform_us;
extern s32 level_custom_gravity_us;
extern vu0_q coll_hit_point_us_l01;
void whip_shock_wave_update_us(u8 *m) {
    extern s32 hero_ground_carry_check(void *);
    extern void vec_copy_unless_flag(void *, void *);
    extern void projectile_curve_update(s32, void *, s32);
    extern void projectile_curve_release(s32);
    extern void func_00388830(void *, void *, f32);
    extern void gravity_up(void *, void *);
    extern s32 func_003CE740(void *, void *, s32, void *, s32);
    extern void whip_wave_dark_puffs_us(void *);
    extern void func_L01_0032FE90(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
    extern void ball_damage_pushed(void *, void *, s32, s32, s32, s32, f32, f32, f32);
    extern s32 func_003D00C0(void);
    extern void whip_wave_rocks_us(void *, s32);
    extern f32 func_0037E250(f32, f32);
    extern u8 *fx_ring_spawn_level(void *, s32, f32, f32);
    extern void moby_set_colour(void *, s32, s32, s32);
    extern void moby_set_state(void *, s32, s32);
    extern void func_003BD360(u8 *);
    vu0_v4 ray, delta, origin;
    vu0_q impact;
    u8 *p = *(u8 **)(m + 0x68);
    s32 old, kind, cheap, small, surface, rest, next;
    u8 (*rows)[0xF0];
    vu0_v4 *position;
    u8 *spawned;
    if (hero_ground_carry_check(m)) vec_copy_unless_flag(m + 0x10, m + 0x10);
    switch (m[0x20]) {
    case 0:
        projectile_curve_update(*(s32 *)(p + 0x4C), p, 0);
        vec_add_ab((vu0_v4 *)(m + 0x10), p, m + 0x10);
        rest = D_L01_001DFBC0_00393690 % 3;
        position = (vu0_v4 *)(m + 0x10);
        old = *(s32 *)(p + 0x34);
        next = old + 1;
        *(s32 *)(p + 0x34) = next;
        if (rest == 0 && next >= 11) {
            if ((u32)(old - 11) < 2) {
                camera_transform_us.strength = 0.45f;
                camera_transform_us.frames = 25;
                camera_transform_us.timer = 0;
            }
            rows = weapon_table_l01_us;
            kind = rows[arcing_shot_weapon_row_us[0]][1];
            gravity_up(position, &ray);
            func_00388830(&ray, &ray, -10.0f);
            func_00388830(&delta, p, -6.0f);
            vec_add_ba(&origin, &delta, m + 0x10);
            vec_add_ab(&ray, &ray, &origin);
            if (func_003CE740(&origin, &ray, 0, m, 0)) {
                impact = coll_hit_point_us_l01;
                small = kind < 4;
                cheap = level_custom_gravity_us == 0;
                if (!small) {
                    whip_wave_dark_puffs_us(&impact);
                    func_L01_0032FE90(&impact, 0.5f, 0, 2, 2, 2, 5, 2, 0, 0.0f, 0.0f, 2.0f, cheap, 0, 0, 0, 0, 0, 0x10000, 0, 0x00FF2E10, 0x00FF8020, 0x00FF7F40, 0x00FF3020, 0x00FF8F5F, 0x00FF8020, 0x7FFF3030, 0x28FF8020, 0x00FF8040, 0);
                    ball_damage_pushed(m, &impact, 0x210000, 0, 1, 0, 2.0f, *(f32 *)(p + 0x3C) * 0.5f, 0.5f);
                } else {
                    func_L01_0032FE90(&impact, 0.5f, 0, 2, 2, 2, 5, 2, 0, 0.0f, 0.0f, 2.0f, cheap, 0, 0, 0, 0, 0, 0x10000, 0, 0x00FF2E10, 0x00FF8020, 0x00FF7F40, 0x00FF3020, 0x00FF8F5F, 0x00FF8020, 0x7FFF3030, 0x28FF8020, 0x00FF8040, 0);
                    ball_damage_pushed(m, &impact, 0x210000, 0, 1, 0, 2.0f, *(f32 *)(p + 0x3C) * 0.5f, 0.5f);
                }
                surface = func_003D00C0();
                if ((u32)surface >= 2 && surface != 11) whip_wave_rocks_us(&impact, !small);
                spawned = fx_ring_spawn_level(&impact, 5, func_0037E250(3.5f, 4.5f), 1.04f);
                if (spawned) {
                    if (!small) moby_set_colour(spawned, 64, 16, 255);
                    else moby_set_colour(spawned, 16, 16, 255);
                }
            }
        }
        if (*(s32 *)(p + 0x34) >= 41 || *(f32 *)(m + 0x10) < 2.0f || *(f32 *)(m + 0x10) > 1021.0f ||
            *(f32 *)(m + 0x14) < 2.0f || *(f32 *)(m + 0x14) > 1021.0f ||
            *(f32 *)(m + 0x18) < 2.0f || *(f32 *)(m + 0x18) > 1021.0f) {
            moby_set_state(m, 1, -1);
        }
        break;
    case 1:
        projectile_curve_release(*(s32 *)(p + 0x4C));
        func_003BD360(m);
        break;
    }
}
/* localdecomp:end func_L01_00393690 */
