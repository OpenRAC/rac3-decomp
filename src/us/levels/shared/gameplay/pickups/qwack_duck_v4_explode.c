#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"
#include "structs/globals_network.h"
extern s32 carry_platform_us;
extern void qwack_duck_v4_explode_us(struct Moby *);
extern f32 fast_atan2_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern void moby_play_sound_us(s32, s32, struct Moby *);
extern f32 angle_add_us(f32, f32);
extern void moby_remove_us(void *);

/* localdecomp:start func_L01_0039E8A0 */
extern s32 qwack_duck_v4_count_us;
__asm__(".extern D_L01_001DDBCC, 16");
__asm__(".extern D_L01_001DB02C, 4");
extern struct GameCameraMp game_camera_us;
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern u8 *ball_touched_mobys_us[];
extern f32 rand_angle_us(void);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern void particle_spawn_growing_puff_us(void *, void *, s32, s32, f32, s32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void particle_spawn_fluttering_scrap_us(void *, void *, s32);
extern void flutter_pieces_spawn_from_moby_us(void *, s32, s32, s32, s32, f32, f32);
extern void flutter_piece_spawn_us(void *, void *, void *);
extern u8 *explosion_spawn_us(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 ball_damage_us(void *, s32, void *, s32, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void damage_queue(void *, void *);
extern void duck_list_remove(void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0xB8];
    /* 0xB8 */ s32 parent;
} QwackDuckV4ExplodeSpawn;

/* Blows up a Qwack-O-Ray V4 duck: throws particles and debris, spawns an explosion, damages the
   enemies within 3 units and removes the duck. */
void qwack_duck_v4_explode_us(struct Moby *m) {
    vu0_v4 v90, va0;
    struct { vu0_v4 v; u8 pad10[8]; u8 b18, b19; u16 h1a; u8 pad1c[4]; s32 w20; } hit;
    s32 i, j, k, l, n;
    QwackDuckV4ExplodeSpawn *spawn;
    f32 a, b, angle, speed, dir;
    if (m) moby_play_sound_us(1, 0, m);
    for (i = 0; i < 25 - qwack_duck_v4_count_us; i++) {
        a = rand_range_us(0.0f, 0.37f);
        dir_from_angles_us(&va0, a, rand_angle_us(), rand_angle_us());
        va0.z += rand_range_us(0.35f, 0.6f);
        vec_add_ba(&va0, &va0, &m->position);
        a = rand_range_us(0.00250000018f, 0.0200000014f);
        dir_from_angles_us(&v90, a, rand_angle_us(), rand_angle_us());
        particle_spawn_growing_puff_us(&va0, &v90, 0x4F7F7F7F, 0x202020, 150000.0f, rand_int_us(30, 57));
    }
    for (j = 0; j < 30 - qwack_duck_v4_count_us; j++) {
        dir = fast_atan2_us(game_camera_us.x - m->position.x, game_camera_us.y - m->position.y);
        rand_range_signed_us(1.0f, 2.0f);
        v90.x = m->position.x + rand_range_signed_us(0.0f, 0.15f);
        v90.y = m->position.y + rand_range_signed_us(0.0f, 0.15f);
        v90.z = m->position.z + rand_range_signed_us(0.0f, 0.15f);
        speed = rand_range_us(3.0f, 7.0f);
        angle = angle_add_us(dir, rand_range_signed_us(0.0f, 2.61799383f));
        va0.x = fast_cos_us(angle) * (speed * 0.0166666675f);
        va0.y = fast_sin_us(angle) * (speed * 0.0166666675f);
        va0.z = 0.0f;
        va0.z = rand_range_us(5.0f, 10.0f) * 0.0166666675f;
        particle_spawn_fluttering_scrap_us(&v90, &va0, 170);
    }
    flutter_pieces_spawn_from_moby_us(m, 78, 79, 10, 1, 1.5f, 1.2f);
    for (k = 9; k >= 0; k--) {
        a = rand_range_us(0.0f, 0.35f);
        dir_from_angles_us(&va0, a, rand_angle_us(), rand_angle_us());
        va0.z += 0.25f;
        vec_add_ba(&va0, &va0, &m->position);
        b = rand_range_us(0.0500000045f, 0.100000009f);
        dir_from_angles_us(&v90, b, rand_angle_us(), 1.22173047f);
        v90.z = rand_range_us(3.0f, 5.0f) * 0.0166666675f;
        flutter_piece_spawn_us(m, &va0, &v90);
    }
    spawn = explosion_spawn_us(&m->position, 1, 25, 20, 20, 20, 45, 2, 0.8f, 0.0f, 0.0f, 0.0f,
                              0, 1, 1, 0, 0, 0, 0x10000, carry_platform_us, 0x388EF7, 0x63F7, 0x407FFF,
                              0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    if (spawn) spawn->parent = (s32)m->parent;
    n = ball_damage_us(&m->position, 0, m, 0, 3.0f);
    for (l = 0; l < n; l++) {
        struct Moby *o = ball_touched_mobys_us[l];
        if (o->pclass->kind == 5 || (o->mode_flags & 0x4000)) {
            vec_sub_ba(&v90, &o->position, &m->position);
            vec_set_length_us(&v90, &v90, 1.0f);
            vec_set_length_us(&hit, &hit, 1.0f); /* as retail: scales the hit record before anything is written to it */
            damage_info_fill(&hit, m, 0x1010000, (weapon_table_l01_us + item_weapon_rows_us[0x8F])->damage * 0.2f, &v90);
            hit.v = v90;
            hit.v.w = 5627.9248f;
            hit.w20 = 1;
            hit.b18 = 5;
            hit.b19 = 3;
            hit.h1a = o->oclass;
            damage_queue(o, &hit);
        }
    }
    qwack_duck_v4_count_us--;
    duck_list_remove(m);
    moby_remove_us(m);
}
/* localdecomp:end func_L01_0039E8A0 */
