#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
extern void vec_set_length_us(void *dst, void *src, f32 scale);
extern void vec_copy_unless_flag(void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void moby_remove_us(struct Moby *);
extern void vec_set_length_us(void *out, void *in, f32 length);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/globals_camera.h"
extern void vec_set_length_us(void *dst, void *src, f32 s);


/* localdecomp:start func_L01_00393690 */
#include "vu0.h"
extern s32 D_L01_001DFBC0_00393690;
extern u8 arcing_shot_weapon_row_us[];
extern u8 weapon_table_l01_us[][240];
extern struct CameraTransform camera_transform_us;
extern s32 level_custom_gravity_us;
extern vu0_q coll_hit_point_us_l01;
/* Update of the Plasma Whip's V4 shock wave: it flies forward and, every third frame after the
   first eight, casts downward and sets off an explosion where it hits; it ends after 41 frames or
   outside the level. */
void whip_shock_wave_update_us(struct Moby *m) {
    extern s32 hero_ground_carry_check(void *);
    extern void vec_copy_unless_flag(void *, void *);
    extern void projectile_curve_update(s32, void *, s32);
    extern void projectile_curve_release(s32);
    extern void vec_set_length_us(void *, void *, f32);
    extern void gravity_up(void *, void *);
    extern s32 coll_line_us(void *, void *, s32, void *, s32);
    extern void whip_wave_dark_puffs_us(void *);
    extern void explosion_spawn_us(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
    extern void ball_damage_pushed(void *, void *, s32, s32, s32, s32, f32, f32, f32);
    extern s32 collision_hit_material_us(void);
    extern void whip_wave_rocks_us(void *, s32);
    extern f32 rand_range_us(f32, f32);
    extern u8 *fx_ring_spawn_level(void *, s32, f32, f32);
    extern void moby_set_colour(void *, s32, s32, s32);
    extern void moby_set_state(void *, s32, s32);
    extern void moby_remove_us(struct Moby *);
    vu0_v4 ray, delta, origin;
    vu0_q impact;
    struct WhipShockWaveVars *p = m->pvar;
    s32 old, kind, cheap, small, surface, rest, next;
    u8 (*rows)[0xF0];
    vu0_v4 *position;
    u8 *spawned;
    if (hero_ground_carry_check(m)) vec_copy_unless_flag(&m->position, &m->position);
    switch (m->state) {
    case 0:
        projectile_curve_update(p->unk_4C, p, 0);
        vec_add_ab(&m->position, p, &m->position);
        rest = D_L01_001DFBC0_00393690 % 3;
        position = &m->position;
        old = p->old_frames;
        next = old + 1;
        p->old_frames = next;
        if (rest == 0 && next >= 11) {
            if ((u32)(old - 11) < 2) {
                camera_transform_us.shake = 0.45f;
                camera_transform_us.timer = 25;
                camera_transform_us.timer_2C = 0;
            }
            rows = weapon_table_l01_us;
            kind = rows[arcing_shot_weapon_row_us[0]][1];
            gravity_up(position, &ray);
            vec_set_length_us(&ray, &ray, -10.0f);
            vec_set_length_us(&delta, p, -6.0f);
            vec_add_ba(&origin, &delta, &m->position);
            vec_add_ab(&ray, &ray, &origin);
            if (coll_line_us(&origin, &ray, 0, m, 0)) {
                impact = coll_hit_point_us_l01;
                small = kind < 4;
                cheap = level_custom_gravity_us == 0;
                if (!small) {
                    whip_wave_dark_puffs_us(&impact);
                    explosion_spawn_us(&impact, 0.5f, 0, 2, 2, 2, 5, 2, 0, 0.0f, 0.0f, 2.0f, cheap, 0, 0, 0, 0, 0, 0x10000, 0, 0x00FF2E10, 0x00FF8020, 0x00FF7F40, 0x00FF3020, 0x00FF8F5F, 0x00FF8020, 0x7FFF3030, 0x28FF8020, 0x00FF8040, 0);
                    ball_damage_pushed(m, &impact, 0x210000, 0, 1, 0, 2.0f, p->unk_3C * 0.5f, 0.5f);
                } else {
                    explosion_spawn_us(&impact, 0.5f, 0, 2, 2, 2, 5, 2, 0, 0.0f, 0.0f, 2.0f, cheap, 0, 0, 0, 0, 0, 0x10000, 0, 0x00FF2E10, 0x00FF8020, 0x00FF7F40, 0x00FF3020, 0x00FF8F5F, 0x00FF8020, 0x7FFF3030, 0x28FF8020, 0x00FF8040, 0);
                    ball_damage_pushed(m, &impact, 0x210000, 0, 1, 0, 2.0f, p->unk_3C * 0.5f, 0.5f);
                }
                surface = collision_hit_material_us();
                if ((u32)surface >= 2 && surface != 11) whip_wave_rocks_us(&impact, !small);
                spawned = fx_ring_spawn_level(&impact, 5, rand_range_us(3.5f, 4.5f), 1.04f);
                if (spawned) {
                    if (!small) moby_set_colour(spawned, 64, 16, 255);
                    else moby_set_colour(spawned, 16, 16, 255);
                }
            }
        }
        if (p->old_frames >= 41 || m->position.x < 2.0f || m->position.x > 1021.0f ||
            m->position.y < 2.0f || m->position.y > 1021.0f ||
            m->position.z < 2.0f || m->position.z > 1021.0f) {
            moby_set_state(m, 1, -1);
        }
        break;
    case 1:
        projectile_curve_release(p->unk_4C);
        moby_remove_us(m);
        break;
    }
}
/* localdecomp:end func_L01_00393690 */
