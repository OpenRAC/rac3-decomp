#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L24_003B6050 */
extern s32 level_current;
extern s32 bomb_game_hold_players;
__asm__(".extern D_L24_001DD570, 16");
extern s32 bomb_game_player1_common_update(u8 *);
extern void moby_remove(void *);
extern void bomb_game_player_pad_control(u8 *, s32, s32, void *, s32, f32);
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_point_position(void *, s32, void *);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_sounds_stop(void *, s32);

/* Update of one player in the museum's bomb-dropping game (probably the first): waits for the
   game, then lets its pad walk it and drop bombs, and when a hit arrives shows an explosion and
   hides it. */
void bomb_game_player1_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 level;
    if (bomb_game_player1_common_update(moby) != 0) {
        moby_remove(moby);
        return;
    }
    level = level_current;
    if (level != 0x539 && level != 0x18 && level != 3) {
        return;
    }
    if (*(s32 *)(pvars + 0x938) != 0) {
        return;
    }
    if (bomb_game_hold_players != 0 && moby[0x20] < 2) {
        return;
    }
    if (moby[0x20] == 1) {
        *(u16 *)(*(u8 **)(pvars + 0x8DC) + 0x34) &= 0xFFBE;
        *(u16 *)(*(u8 **)(pvars + 0x8DC) + 0x34) |= *(u16 *)(*(u8 **)(*(u8 **)(pvars + 0x8DC) + 0x24) + 0x44) & 0x1000;
        *(s32 *)(*(u8 **)(pvars + 0x8DC) + 0x98) = *(s32 *)(*(u8 **)(*(u8 **)(pvars + 0x8DC) + 0x24) + 0x10);
        *(u16 *)(moby + 0x34) &= 0xFFBE;
        *(u16 *)(moby + 0x34) |= *(u16 *)(*(u8 **)(moby + 0x24) + 0x44) & 0x1000;
        *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        bomb_game_player_pad_control(moby, 1, 0, pvars + 0x910, *(s32 *)(pvars + 0x90C), *(f32 *)(pvars + 0x930));
        if (damage_queue_get(moby, -1, 0) != 0) {
            moby_set_state(moby, 2, -1);
            if (moby[0x43] != 4) {
                moby_anim_blend(moby, 4, 0, 3);
            }
        }
    } else if (moby[0x20] == 2) {
        if (moby[0x60] & 2) {
            u8 blast_pos[16] __attribute__((aligned(16)));
            moby_point_position(moby, 5, blast_pos);
            explosion_spawn(blast_pos, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 0.75f, 0.0f, 0.0f, 2.0f,
                0, 1, 0, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby[0xA8] = 0xFF;
            *(u16 *)(*(u8 **)(pvars + 0x8DC) + 0x34) |= 0x41;
            *(u16 *)(*(u8 **)(pvars + 0x8DC) + 0x34) &= 0xEFFF;
            *(s32 *)(*(u8 **)(pvars + 0x8DC) + 0x98) = 0;
            moby_sounds_stop(*(u8 **)(pvars + 0x8DC), 1);
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
            *(s32 *)(moby + 0x98) = 0;
            moby_sounds_stop(moby, 1);
            *(u16 *)(moby + 0x34) |= 2;
            moby_set_state(moby, 3, -1);
        }
    }
}
/* localdecomp:end func_L24_003B6050 */

/* localdecomp:start func_L24_003B6320 */
extern s32 level_current;
extern s32 bomb_game_player1_init();
extern void moby_attach_to_joint(void *, s32, s32, s32);
extern void draw_callback2_add(void *, void *);
extern void bomb_game_player1_beams_draw(u8 *);
extern void bomb_game_player1_trail_record(void *);
extern f32 moby_anim_frame_number(void *);
extern void approach_float(void *, f32, f32);

/* Shared start of the first player's update: runs its set-up in state 0, keeps the carried part
   attached and its trails drawn, eases the two trail lengths by animation, and fixes the height
   for the level. Returns 1 if set-up failed (the caller then removes the moby). */
s32 bomb_game_player1_common_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 anim_frame;
    if (moby[0x20] == 0 && bomb_game_player1_init() != 0) {
        return 1;
    }
    if (*(s32 *)(pvars + 0x900) < 6) {
        *(s32 *)(pvars + 0x900) += 1;
    }
    if (*(s32 *)(pvars + 0x8DC) != 0) {
        moby_attach_to_joint(moby, *(s32 *)(pvars + 0x8DC), 0, 0);
        draw_callback2_add(bomb_game_player1_beams_draw, moby);
        bomb_game_player1_trail_record(moby);
    }
    anim_frame = moby_anim_frame_number(moby);
    if (moby[0x43] == 0 || (moby[0x42] == 3 && anim_frame > 17.0f)) {
        approach_float(pvars + 0x8E4, 2.0f, 0.12000000476837158f);
        approach_float(pvars + 0x8E8, 2.0f, 0.12000000476837158f);
    } else if (moby[0x42] == 5 && anim_frame > 16.0f) {
        approach_float(pvars + 0x8E4, 3.5f, 0.12000000476837158f);
        approach_float(pvars + 0x8E8, 1.5f, 0.12000000476837158f);
    }
    if (level_current == 0x18) {
        *(f32 *)(moby + 0x18) = 101.86f;
    } else {
        *(f32 *)(moby + 0x18) = 48.84f;
    }
    return 0;
}
/* localdecomp:end func_L24_003B6320 */

/* localdecomp:start func_L24_003B64C8 */
typedef int vu0_q_003B64C8 __attribute__((mode(TI)));

__asm__(".extern D_L24_001DE800, 4");
extern f32 bomb_game_player1_scale;
extern s32 bomb_game_bomb_limit;
extern f32 bomb_game_blast_size;
extern f32 bomb_game_walk_speed;

typedef struct {
    u8 pad0[0x10];
    vu0_q_003B64C8 x10;
    u8 pad20[0x4];
    u8 *x24;
    u8 pad28[0x4];
    f32 x2C;
    u8 pad30[0x4];
    u16 x34;
    u8 pad36[0x62];
    s32 x98;
} BombGamePlayer1Moby;

typedef struct {
    u8 pad0[0x30];
    f32 x30;
    s16 x34;
    u8 pad36[0x3];
    u8 x39;
    u8 pad3A[0x6];
    f32 x40;
    u8 pad44[0x14];
    u8 x58;
    u8 pad59;
    u8 x5A;
    u8 pad5B[0x15];
    f32 x70;
    f32 x74;
    f32 x78;
    f32 x7C;
    f32 x80;
    u8 pad84[0x18];
    f32 x9C;
    f32 xA0;
    u8 padA4[0x8DC - 0xA4];
    BombGamePlayer1Moby *x8DC;
    u8 pad8E0[0x4];
    f32 x8E4;
    f32 x8E8;
    u8 pad8EC[0x4];
    s32 x8F0;
    s32 x8F4;
    u8 pad8F8[0x14];
    s32 x90C;
    u8 pad910[0x20];
    f32 x930;
    u8 pad934[0xC];
    vu0_q_003B64C8 x940;
} BombGamePlayer1Vars;

extern BombGamePlayer1Moby *moby_spawn(s32, s32);
extern void moby_follow_parent(void *, void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_set_state(void *, s32, s32);

/* Sets up the first player: health, walker settings, spawns the attached moby of class 0x1B5C,
   copies the bomb size and limit, and goes to state 1. Returns 0. */
s32 bomb_game_player1_init(u8 *moby_ptr) {
    BombGamePlayer1Moby *moby = (BombGamePlayer1Moby *)moby_ptr;
    BombGamePlayer1Vars *pvars = *(BombGamePlayer1Vars **)(moby_ptr + 0x68);
    BombGamePlayer1Moby *part;
    pvars->x70 = 0.5f;
    pvars->x74 = 0.1f;
    pvars->x78 = 0.5f;
    pvars->x7C = 1.0f;
    pvars->x80 = 0.785398185f;
    pvars->xA0 = 0.34906584f;
    pvars->x9C = 0.00392000005f;
    if (pvars->x34 == 0) {
        pvars->x34 = 100;
        pvars->x30 = 100.0f;
    }
    pvars->x39 = 1;
    pvars->x40 = 2.0f;
    pvars->x58 = 0x14;
    pvars->x5A = 0xE;
    moby_follow_parent(pvars->x8DC = moby_spawn(0x1B5C, 0x80), moby);
    moby->x2C = *(f32 *)(moby->x24 + 0x24) * bomb_game_player1_scale;
    pvars->x8F0 = 0x4096006B;
    pvars->x8F4 = 0x450030;
    pvars->x8E4 = 2.0f;
    pvars->x8E8 = 2.0f;
    part = pvars->x8DC;
    part->x2C = *(f32 *)(part->x24 + 0x24) * 0.300000012f * bomb_game_player1_scale;
    moby->x34 &= 0xFFBE;
    moby->x34 |= *(u16 *)(moby->x24 + 0x44) & 0x1000;
    moby->x98 = *(s32 *)(moby->x24 + 0x10);
    pvars->x8DC->x34 &= 0xFFBE;
    pvars->x8DC->x34 |= *(u16 *)(pvars->x8DC->x24 + 0x44) & 0x1000;
    pvars->x8DC->x98 = *(s32 *)(pvars->x8DC->x24 + 0x10);
    pvars->x90C = bomb_game_bomb_limit;
    pvars->x930 = bomb_game_blast_size;
    walker_set_params(moby, bomb_game_walk_speed, bomb_game_walk_speed, 0.50265485f, 0.50265485f);
    pvars->x940 = moby->x10;
    moby_set_state(moby, 1, -1);
    return 0;
}
/* localdecomp:end func_L24_003B64C8 */

/* localdecomp:start func_L24_003B66C8 */
#include "vu0.h"
extern void moby_point_position(void *, s32, void *);
extern void moby_joint_matrix(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void fx_beam(void *, void *, u32, s32, u32, u32, u32, u32, f32, f32, f32);
extern void fx_trail(void *, s32, void *, void *, s32, s32, f32, s32, s32, s32);
__asm__(".extern D_L24_001DE808, 4");
__asm__(".extern D_L24_001DE804, 4");
extern const u32 bomb_game_beam_texture;
extern s32 bomb_game_trail_point_count;

/* Draw callback for the attached part: two pairs of scrolling beams between its points and a
   trail ribbon behind it. */
void bomb_game_player1_beams_draw(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 point0[4] __attribute__((aligned(16)));
    f32 point2[4] __attribute__((aligned(16)));
    f32 point1[4] __attribute__((aligned(16)));
    f32 point3[4] __attribute__((aligned(16)));
    f32 w1[4] __attribute__((aligned(16)));
    f32 w2[4] __attribute__((aligned(16)));
    f32 matrix[16] __attribute__((aligned(16)));
    f32 w[4] __attribute__((aligned(16)));
    f32 scroll;
    u8 *trail_colour;

    scroll = *(f32 *)(pvars + 0x8E0) - 0.1f;
    *(f32 *)(pvars + 0x8E0) = scroll;
    if (scroll <= -8.0f) {
        *(f32 *)(pvars + 0x8E0) = scroll + 8.0f;
    }
    moby_point_position(*(u8 **)(pvars + 0x8DC), 0, point0);
    moby_point_position(*(u8 **)(pvars + 0x8DC), 2, point2);
    moby_point_position(*(u8 **)(pvars + 0x8DC), 1, point1);
    moby_point_position(*(u8 **)(pvars + 0x8DC), 3, point3);
    vec_sub_ba(w1, point0, point1);
    vec_set_length(w1, w1, *(f32 *)(pvars + 0x8E8));
    vec_add_ba(point1, w1, point0);
    vec_sub_ba(w2, point2, point3);
    vec_set_length(w2, w2, *(f32 *)(pvars + 0x8E4));
    vec_add_ab(point3, w2, point2);
    moby_joint_matrix(*(u8 **)(pvars + 0x8DC), 1, matrix);
    *(vu0_q *)w = *(vu0_q *)matrix;
    vec_set_length(w, w, -2.75f);
    *(vu0_q *)(pvars + 0x6D0) = *(vu0_q *)w;
    *(f32 *)(pvars + 0x6DC) = 1.0f;
    *(vu0_q *)w = *(vu0_q *)matrix;
    vec_set_length(w, w, 0.75f);
    *(vu0_q *)(pvars + 0x6C0) = *(vu0_q *)w;
    *(f32 *)(pvars + 0x6CC) = 1.0f;
    trail_colour = pvars + 0x6C0;
    fx_beam(point0, point1, bomb_game_beam_texture, 1, 0x6FFFFFFF, 0x6FFFFFFF, 0x6FFFFFFF, 0x6FFFFFFF, 0.035f, 0.45f, *(f32 *)(pvars + 0x8E0));
    fx_beam(point2, point3, bomb_game_beam_texture, 1, 0x6FFFFFFF, 0x6FFFFFFF, 0x6FFFFFFF, 0x6FFFFFFF, 0.035f, 0.45f, *(f32 *)(pvars + 0x8E0));
    fx_beam(point0, point1, bomb_game_beam_texture, 1, 0x7F96006B, 0x7F96006B, 0x7F96006B, 0x7F96006B, 0.08f, 0.75f, *(f32 *)(pvars + 0x8E0));
    fx_beam(point2, point3, bomb_game_beam_texture, 1, 0x7F96006B, 0x7F96006B, 0x7F96006B, 0x7F96006B, 0.08f, 0.75f, *(f32 *)(pvars + 0x8E0));
    fx_trail(trail_colour, bomb_game_trail_point_count, pvars + 0x2C0, pvars + 0x4C0, *(s32 *)(pvars + 0x8EC), *(s32 *)(pvars + 0x8FC), *(f32 *)(pvars + 0x8F8), *(s32 *)(pvars + 0x8F0), *(s32 *)(pvars + 0x8F4), 5);
}
/* localdecomp:end func_L24_003B66C8 */

/* localdecomp:start func_L24_003B69F8 */
__asm__(".extern D_L24_001DE804, 4");
extern s32 bomb_game_trail_point_count;
extern void moby_point_position(void *, s32, void *);
extern void moby_joint_matrix(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void dir_turn_towards(void *, void *, void *, s32, f32);
extern void matrix_from_angles_xyz(void *, void *);

/* Adds this frame's position to the trail ring in pvars (16-byte points at +0x2C0), lagging the
   previous point towards it, and advances the write index. */
void bomb_game_player1_trail_record(void *moby_ptr) {
    u8 *moby = moby_ptr;
    f32 tip[4] __attribute__((aligned(16)));
    f32 matrix[16] __attribute__((aligned(16)));
    f32 e[4] __attribute__((aligned(16)));
    f32 f[4] __attribute__((aligned(16)));
    f32 g[4] __attribute__((aligned(16)));
    f32 h[4] __attribute__((aligned(16)));
    f32 i[4] __attribute__((aligned(16)));
    f32 j[4] __attribute__((aligned(16)));
    u8 *pvars = *(u8 **)(moby + 0x68);
    *(s32 *)(pvars + 0x8F8) = 0;
    moby_point_position(*(u8 **)(pvars + 0x8DC), 3, tip);
    moby_joint_matrix(*(u8 **)(pvars + 0x8DC), 3, matrix);
    moby_point_position(*(u8 **)(pvars + 0x8DC), 2, e);
    vec_sub_ab(f, e, tip);
    vec_set_length(f, f, *(f32 *)(pvars + 0x8E4));
    vec_add_ab(tip, f, e);
    if (*(f32 *)(pvars + 0x8F8) == 0.0f) {
        s32 n = bomb_game_trail_point_count;
        *(s32 *)(pvars + 0x8EC) = (*(s32 *)(pvars + 0x8EC) + 1) % n;
        if (*(s32 *)(pvars + 0x8FC) < n) {
            *(s32 *)(pvars + 0x8FC) = *(s32 *)(pvars + 0x8FC) + 1;
        }
    }
    g[0] = 0;
    g[1] = 0;
    g[2] = 0;
    g[3] = 0;
    if (*(s32 *)(pvars + 0x900) >= 2) {
        s32 n = bomb_game_trail_point_count;
        s32 t = n - 1;
        s32 k = (*(s32 *)(pvars + 0x8EC) + t) % n;
        vec_sub_ab(h, tip, moby + 0x10);
        vec_sub_ba(i, pvars + 0x2C0 + k * 16, moby + 0x10);
        dir_turn_towards(j, i, h, 0, 0.5f);
        matrix_from_angles_xyz(pvars + 0x4C0 + *(s32 *)(pvars + 0x8EC) * 16, g);
        vec_add_ba(pvars + 0x2C0 + *(s32 *)(pvars + 0x8EC) * 16, j, moby + 0x10);
        *(s32 *)(pvars + 0x8EC) = (*(s32 *)(pvars + 0x8EC) + 1) % bomb_game_trail_point_count;
    }
    matrix_from_angles_xyz(pvars + 0x4C0 + *(s32 *)(pvars + 0x8EC) * 16, g);
    *(vu0_q *)(pvars + 0x2C0 + *(s32 *)(pvars + 0x8EC) * 16) = *(vu0_q *)tip;
}
/* localdecomp:end func_L24_003B69F8 */
