#include "common.h"
#include "names/levels/data_07.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"

typedef struct { f32 f0; s16 h4; } P_003BB1F0;

typedef struct S_003BB7A8 {
    u8 pad[0xA4];
    u16 flags;
} S_003BB7A8;

/* declared by functions of L07_003BB360.c, which this file was cut from */
extern s32 sound_stream_queue_add_003BB840(s32, s32, s32, s32) __asm__("func_L07_003A2380");

/* localdecomp:start func_L07_003BBBA8 */
#include "vu0.h"

typedef int u128_t_003BBBA8 __attribute__((mode(TI)));

extern u8 *annihilation_moby_base;
__asm__(".extern D_L07_001DF41C, 16");
extern u8 *sphere_hit_mobys_l07[];
extern u8 *map_path_table_annihilation[];
extern u8 zero_vector[8];

extern void arena_l07_hover_enemy_init(void *);
extern void arena_hover_enemy_common_update(void *);
extern s32 arena_hover_enemy_may_engage(void *);
extern void arena_hover_enemy_start_patrol(void *);
extern void arena_hover_enemy_bob(void *);
extern void arena_hover_enemy_remove_bob(void *);
extern void arena_hover_enemy_apply_bob(void *);
extern void arena_hover_enemy_engage(void *);
extern void arena_l07_hover_enemy_set_state(void *, s32);
extern void arena_hover_enemy_joint_damage(void *);
extern void arena_hover_enemy_disengage(void *);
extern void arena_l07_hover_enemy_reset(void *);
extern s32 moby_state_entered(void *);
extern s32 timer_tick_short(void *);
extern void moby_set_state(void *, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern s32 ball_damage(void *, s32, f32, void *, void *);
extern f32 fast_atan2(f32, f32);
extern void teleport_fade_start(void *, void *, void *, s32, s32, s32, s32, s32, s32, s32);
extern void walker_set_spline_index(void *, s32, s32, s32);
extern void walker_follow_spline_index(void *, s32);
extern s32 path_nearest_point(void *, void *, u8);
extern s32 walker_follow_path_by_index(void *, s32);
extern f32 rand_range(f32, f32);
extern s32 walker_step_facing_point(void *, void *);
extern f32 dist2_xy(void *, void *);
extern f32 angle_add(f32, f32);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern void explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);
extern void moby_killed(void *, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);

/* Per-frame update of the hovering arena enemy (class 0x19D2 and its variants): setup, damage,
   then states for spawning, following paths, approaching, winding up an attack and exploding on
   death. */
void arena_l07_hover_enemy_update(u8 *moby) {
    u8 *vars;
    vu0_v4 point;
    vu0_v4 rotation;

    if (moby[0x20] == 0) {
        arena_l07_hover_enemy_init(moby);
    }
    arena_hover_enemy_common_update(moby);
    vars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 1:
        break;
    case 2:
        if (moby_state_entered(moby)) {
            *(s16 *)(vars + 0x29E) = (*(s16 *)(vars + 0x29C) * 5 + 2) / 6;
        }
        if (arena_hover_enemy_may_engage(moby)) {
            if (timer_tick_short(vars + 0x29E)) {
                moby_set_state(moby, 3, -1);
            }
        }
        break;
    case 3: {
        u8 *e;
        s32 n;
        s32 i;
        s32 ok;
        e = annihilation_moby_base + (*(s32 *)(vars + 0x298) << 8);
        vec_set_length(&point, e + 0xE0, 0.8f);
        vec_add_ab(&point, e + 0x10, &point);
        n = ball_damage(&point, 1, 0.8f, moby, 0);
        ok = 1;
        for (i = 0; i < n; i++) {
            s16 c = *(s16 *)(sphere_hit_mobys_l07[i] + 0xAA);
            if (c == 0x1A85 || c == 0x19D2 || c == 0x1D88) {
                ok = 0;
                break;
            }
        }
        if (ok) {
            qzero(&rotation);
            rotation.z = fast_atan2(*(f32 *)(vars + 0x220) - *(f32 *)(moby + 0x10), *(f32 *)(vars + 0x224) - *(f32 *)(moby + 0x14));
            teleport_fade_start(moby, &point, &rotation, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
            arena_hover_enemy_start_patrol(moby);
        }
        break;
    }
    case 4:
        arena_hover_enemy_bob(moby);
        if (arena_hover_enemy_may_engage(moby)) {
            arena_hover_enemy_engage(moby);
        }
        break;
    case 5:
        if (moby_state_entered(moby)) {
            u8 *q = vars + 0x30;
            *(f32 *)(q + 0x20) = *(f32 *)(vars + 0x2A0) * 0.00040000002f;
            *(f32 *)(q + 0x24) = *(f32 *)(vars + 0x2A0) * 0.00040000002f;
            *(f32 *)(q + 0x28) = *(f32 *)(vars + 0x2A0) * 0.020000001f;
            walker_set_spline_index(moby, *(s32 *)(vars + 0x290), 1, -1);
        }
        arena_hover_enemy_remove_bob(moby);
        walker_follow_spline_index(moby, *(s32 *)(vars + 0x290));
        arena_hover_enemy_apply_bob(moby);
        if (arena_hover_enemy_may_engage(moby)) {
            arena_hover_enemy_engage(moby);
        }
        break;
    case 6:
        if (moby_state_entered(moby)) {
            u8 *q = vars + 0x30;
            u8 *t;
            *(f32 *)(q + 0x20) = *(f32 *)(vars + 0x2A4) * 0.00040000002f;
            *(f32 *)(q + 0x24) = *(f32 *)(vars + 0x2A4) * 0.00040000002f;
            *(f32 *)(q + 0x28) = *(f32 *)(vars + 0x2A4) * 0.020000001f;
            t = map_path_table_annihilation[*(s32 *)(vars + 0x294)];
            *(u8 **)(q + 0xC4) = t;
            *(u128_t_003BBBA8 *)&point = *(u128_t_003BBBA8 *)(moby + 0x10);
            *(s16 *)(q + 0xC8) = path_nearest_point(&point, t, 1);
            *(s16 *)(q + 0xCA) = 0;
        }
        if (arena_hover_enemy_may_engage(moby)) {
            arena_hover_enemy_engage(moby);
            break;
        }
        arena_hover_enemy_remove_bob(moby);
        {
        s32 r = (u8)walker_follow_path_by_index(moby, *(s32 *)(vars + 0x294));
        arena_hover_enemy_apply_bob(moby);
        if (r) {
            arena_hover_enemy_start_patrol(moby);
        }
        }
        break;
    case 8:
        if (moby_state_entered(moby)) {
            *(s16 *)(vars + 0x29E) = (rand_range(0.0f, 0.5f) + 1.0f) * 100.0f;
        }
        arena_hover_enemy_bob(moby);
        if (arena_hover_enemy_may_engage(moby)) {
            arena_l07_hover_enemy_set_state(moby, 8);
        } else if (timer_tick_short(vars + 0x29E)) {
            arena_hover_enemy_disengage(moby);
        }
        break;
    case 9:
        if (moby_state_entered(moby)) {
            u8 *q = vars + 0x30;
            u8 *t;
            *(f32 *)(q + 0x20) = *(f32 *)(vars + 0x2A4) * 0.00040000002f;
            *(f32 *)(q + 0x24) = *(f32 *)(vars + 0x2A4) * 0.00040000002f;
            *(f32 *)(q + 0x28) = *(f32 *)(vars + 0x2A4) * 0.020000001f;
            t = map_path_table_annihilation[*(s32 *)(vars + 0x294)];
            *(u8 **)(q + 0xC4) = t;
            *(u128_t_003BBBA8 *)&point = *(u128_t_003BBBA8 *)(moby + 0x10);
            *(s16 *)(q + 0xC8) = path_nearest_point(&point, t, 1);
            *(s16 *)(q + 0xCA) = *(u16 *)t - 1;
        }
        if (!arena_hover_enemy_may_engage(moby)) {
            arena_l07_hover_enemy_set_state(moby, 8);
            break;
        }
        arena_hover_enemy_remove_bob(moby);
        {
        s32 r = (u8)walker_follow_path_by_index(moby, *(s32 *)(vars + 0x294));
        arena_hover_enemy_apply_bob(moby);
        if (r) {
            arena_l07_hover_enemy_set_state(moby, 0xA);
        }
        }
        break;
    case 10:
        if (moby_state_entered(moby)) {
            u8 *q = vars + 0x30;
            *(f32 *)(q + 0x20) = 0.024f;
            *(f32 *)(q + 0x28) = 0.6f;
            *(f32 *)(q + 0x24) = 0.024f;
        }
        vec_sub_ba(&point, moby + 0x10, vars + 0x220);
        point.z = 0.0f;
        vec_set_length(&point, &point, 3.0f);
        vec_add_ba(&point, vars + 0x220, &point);
        arena_hover_enemy_remove_bob(moby);
        {
        s32 r = walker_step_facing_point(moby, &point);
        arena_hover_enemy_apply_bob(moby);
        if (r & 0x80) {
            arena_l07_hover_enemy_set_state(moby, 0xB);
        }
        }
        break;
    case 11:
        *(f32 *)(moby + 0xF0) *= 0.97f;
        *(f32 *)(moby + 0xF4) *= 0.97f;
        if (moby[0x60] & 2) {
            arena_l07_hover_enemy_set_state(moby, 0xC);
        }
        break;
    case 12:
        if (moby_state_entered(moby)) {
            *(f32 *)(moby + 0x48) = 0.0f;
        }
        *(f32 *)(moby + 0x48) += 0.024f;
        *(f32 *)(moby + 0xF0) *= 0.97f;
        *(f32 *)(moby + 0xF4) *= 0.97f;
        if (*(f32 *)(moby + 0x48) >= 1.0f) {
            *(f32 *)(moby + 0x48) = 1.0f;
            arena_l07_hover_enemy_set_state(moby, 0xD);
        }
        break;
    case 13:
        if (moby_state_entered(moby)) {
            u8 *q = vars + 0x30;
            *(f32 *)(q + 0x20) = 0.0016000001f;
            *(f32 *)(q + 0x28) = 0.060000002f;
            *(f32 *)(q + 0x24) = 0.0016000001f;
        }
        *(f32 *)(moby + 0xF0) *= 0.97f;
        *(f32 *)(moby + 0xF4) *= 0.97f;
        walker_step_facing_point(moby, vars + 0x220);
        arena_hover_enemy_joint_damage(moby);
        if (!arena_hover_enemy_may_engage(moby)) {
            arena_hover_enemy_disengage(moby);
        } else if (dist2_xy(moby + 0x10, vars + 0x220) > 144.0f) {
            arena_l07_hover_enemy_set_state(moby, 0xA);
        }
        break;
    case 14: {
        u8 *pos;
        vu0_v4 *p;
        if (moby_state_entered(moby)) {
            *(s16 *)(vars + 0x29E) = 0x19;
        }
        pos = moby + 0x10;
        *(f32 *)(moby + 0xF8) = angle_add(*(f32 *)(moby + 0xF8), 0.50265485f);
        p = &point;
        vec_add_ba(moby + 0x10, moby + 0x10, vars + 0xD0);
        *(u128_t_003BBBA8 *)p = *(u128_t_003BBBA8 *)(moby + 0x10);
        point.z += 0.8f;
        if (timer_tick_short(vars + 0x29E) || coll_sphere_push(p, 0, moby, 0.9f)) {
            explosion_spawn(pos, 0, 5, 10, 10, 3, 0x14, 0, 0.3f, 0.0f, vars[0x135], 1.0f,
                              0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                              0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            func_L01_00451FE0(moby, 0x1F, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, 0xB4, 0, 0, 0x23, 0, 3,
                              -1.0f, -1.0f, 1.0f, 1.0f);
            moby_killed(moby, 0, 3);
            arena_l07_hover_enemy_reset(moby);
            moby_play_sound(2, 0, moby);
        }
        break;
    }
    }
}
/* localdecomp:end func_L07_003BBBA8 */
