#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/insomniac_museum_records.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L24_003B6050 */
extern s32 level_current;
extern s32 bomb_game_hold_players;
__asm__(".extern D_L24_001DD570, 16");
extern s32 bomb_game_player1_common_update(struct Moby *);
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
void bomb_game_player1_update(struct Moby *moby) {
    struct BombGamePlayer1Vars *pvars = moby->pvar;
    s32 level;
    if (bomb_game_player1_common_update(moby) != 0) {
        moby_remove(moby);
        return;
    }
    level = level_current;
    if (level != 0x539 && level != 0x18 && level != 3) {
        return;
    }
    if (pvars->unk_938 != 0) {
        return;
    }
    if (bomb_game_hold_players != 0 && moby->state < 2) {
        return;
    }
    if (moby->state == 1) {
        pvars->owner->mode_flags &= 0xFFBE;
        pvars->owner->mode_flags |= pvars->owner->pclass->mode_flags & 0x1000;
        pvars->owner->collision = pvars->owner->pclass->collision;
        moby->mode_flags &= 0xFFBE;
        moby->mode_flags |= moby->pclass->mode_flags & 0x1000;
        moby->collision = moby->pclass->collision;
        bomb_game_player_pad_control(moby, 1, 0, pvars->unk_910, pvars->max_items, pvars->item_value);
        if (damage_queue_get(moby, -1, 0) != 0) {
            moby_set_state(moby, 2, -1);
            if (moby->cur_seq != 4) {
                moby_anim_blend(moby, 4, 0, 3);
            }
        }
    } else if (moby->state == 2) {
        if (moby->anim_flags & 2) {
            u8 blast_pos[16] __attribute__((aligned(16)));
            moby_point_position(moby, 5, blast_pos);
            explosion_spawn(blast_pos, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 0.75f, 0.0f, 0.0f, 2.0f,
                0, 1, 0, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby->hit = 0xFF;
            pvars->owner->mode_flags |= 0x41;
            pvars->owner->mode_flags &= 0xEFFF;
            pvars->owner->collision = 0;
            moby_sounds_stop(&pvars->owner->bsphere, 1);
            moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
            moby->collision = 0;
            moby_sounds_stop(moby, 1);
            moby->mode_flags |= 2;
            moby_set_state(moby, 3, -1);
        }
    }
}
/* localdecomp:end func_L24_003B6050 */

/* localdecomp:start func_L24_003B6320 */
extern s32 bomb_game_player1_init();
extern void moby_attach_to_joint(void *, s32, s32, s32);
extern void draw_callback2_add(void *, void *);
extern void bomb_game_player1_beams_draw(struct Moby *);
extern void bomb_game_player1_trail_record(void *);
extern f32 moby_anim_frame_number(void *);
extern void approach_float(void *, f32, f32);

/* Shared start of the first player's update: runs its set-up in state 0, keeps the carried part
   attached and its trails drawn, eases the two trail lengths by animation, and fixes the height
   for the level. Returns 1 if set-up failed (the caller then removes the moby). */
s32 bomb_game_player1_common_update(struct Moby *moby) {
    struct BombGamePlayer1Vars *pvars = moby->pvar;
    f32 anim_frame;
    if (moby->state == 0 && bomb_game_player1_init() != 0) {
        return 1;
    }
    if (pvars->unk_900 < 6) {
        pvars->unk_900 += 1;
    }
    if (pvars->owner != 0) {
        moby_attach_to_joint(moby, (s32)pvars->owner, 0, 0);
        draw_callback2_add(bomb_game_player1_beams_draw, moby);
        bomb_game_player1_trail_record(moby);
    }
    anim_frame = moby_anim_frame_number(moby);
    if (moby->cur_seq == 0 || (moby->prev_seq == 3 && anim_frame > 17.0f)) {
        approach_float(&pvars->unk_8E4, 2.0f, 0.12000000476837158f);
        approach_float(&pvars->unk_8E8, 2.0f, 0.12000000476837158f);
    } else if (moby->prev_seq == 5 && anim_frame > 16.0f) {
        approach_float(&pvars->unk_8E4, 3.5f, 0.12000000476837158f);
        approach_float(&pvars->unk_8E8, 1.5f, 0.12000000476837158f);
    }
    if (level_current == 0x18) {
        moby->position.z = 101.86f;
    } else {
        moby->position.z = 48.84f;
    }
    return 0;
}
/* localdecomp:end func_L24_003B6320 */

/* localdecomp:start func_L24_003B64C8 */

__asm__(".extern D_L24_001DE800, 4");
extern f32 bomb_game_player1_scale;
extern s32 bomb_game_bomb_limit;
extern f32 bomb_game_blast_size;
extern f32 bomb_game_walk_speed;


extern BombGamePlayer1Moby *moby_spawn(s32, s32);
extern void moby_follow_parent(void *, void *);
extern void walker_set_params(void *, f32, f32, f32, f32);

/* Sets up the first player: health, walker settings, spawns the attached moby of class 0x1B5C,
   copies the bomb size and limit, and goes to state 1. Returns 0. */
s32 bomb_game_player1_init(struct Moby *moby_ptr) {
    BombGamePlayer1Moby *moby = (BombGamePlayer1Moby *)moby_ptr;
    BombGamePlayer1InitBombGamePlayer1Vars *pvars = moby_ptr->pvar;
    BombGamePlayer1Moby *part;
    pvars->unk_70 = 0.5f;
    pvars->unk_74 = 0.1f;
    pvars->unk_78 = 0.5f;
    pvars->unk_7C = 1.0f;
    pvars->unk_80 = 0.785398185f;
    pvars->unk_A0 = 0.34906584f;
    pvars->unk_9C = 0.00392000005f;
    if (pvars->unk_34 == 0) {
        pvars->unk_34 = 100;
        pvars->unk_30 = 100.0f;
    }
    pvars->unk_39 = 1;
    pvars->unk_40 = 2.0f;
    pvars->unk_58 = 0x14;
    pvars->unk_5A = 0xE;
    moby_follow_parent(pvars->unk_8DC = moby_spawn(0x1B5C, 0x80), moby);
    moby->scale = ((struct BombGamePlayer1Record *)moby->pclass)->unk_24 * bomb_game_player1_scale;
    pvars->unk_8F0 = 0x4096006B;
    pvars->unk_8F4 = 0x450030;
    pvars->unk_8E4 = 2.0f;
    pvars->unk_8E8 = 2.0f;
    part = pvars->unk_8DC;
    part->scale = ((struct BombGamePlayer1Record *)part->pclass)->unk_24 * 0.300000012f * bomb_game_player1_scale;
    moby->mode_flags &= 0xFFBE;
    moby->mode_flags |= ((struct BombGamePlayer1Record *)moby->pclass)->unk_44 & 0x1000;
    moby->collision = ((struct BombGamePlayer1Record *)moby->pclass)->collision;
    pvars->unk_8DC->mode_flags &= 0xFFBE;
    pvars->unk_8DC->mode_flags |= ((struct BombGamePlayer1Record *)pvars->unk_8DC->pclass)->unk_44 & 0x1000;
    pvars->unk_8DC->collision = ((struct BombGamePlayer1Record *)pvars->unk_8DC->pclass)->collision;
    pvars->unk_90C = bomb_game_bomb_limit;
    pvars->unk_930 = bomb_game_blast_size;
    walker_set_params(moby, bomb_game_walk_speed, bomb_game_walk_speed, 0.50265485f, 0.50265485f);
    pvars->unk_940 = moby->position;
    moby_set_state(moby, 1, -1);
    return 0;
}
/* localdecomp:end func_L24_003B64C8 */

/* localdecomp:start func_L24_003B66C8 */
#include "vu0.h"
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
void bomb_game_player1_beams_draw(struct Moby *moby) {
    struct BombGamePlayer1Vars *pvars = moby->pvar;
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

    scroll = pvars->scroll - 0.1f;
    pvars->scroll = scroll;
    if (scroll <= -8.0f) {
        pvars->scroll = scroll + 8.0f;
    }
    moby_point_position(&pvars->owner->bsphere, 0, point0);
    moby_point_position(&pvars->owner->bsphere, 2, point2);
    moby_point_position(&pvars->owner->bsphere, 1, point1);
    moby_point_position(&pvars->owner->bsphere, 3, point3);
    vec_sub_ba(w1, point0, point1);
    vec_set_length(w1, w1, pvars->unk_8E8);
    vec_add_ba(point1, w1, point0);
    vec_sub_ba(w2, point2, point3);
    vec_set_length(w2, w2, pvars->unk_8E4);
    vec_add_ab(point3, w2, point2);
    moby_joint_matrix(&pvars->owner->bsphere, 1, matrix);
    *(vu0_q *)w = *(vu0_q *)matrix;
    vec_set_length(w, w, -2.75f);
    *(vu0_q *)&pvars->unk_6D0 = *(vu0_q *)w;
    pvars->unk_6D0.w = 1.0f;
    *(vu0_q *)w = *(vu0_q *)matrix;
    vec_set_length(w, w, 0.75f);
    *(vu0_q *)&pvars->unk_6C0 = *(vu0_q *)w;
    pvars->unk_6C0.w = 1.0f;
    trail_colour = &pvars->unk_6C0;
    fx_beam(point0, point1, bomb_game_beam_texture, 1, 0x6FFFFFFF, 0x6FFFFFFF, 0x6FFFFFFF, 0x6FFFFFFF, 0.035f, 0.45f, pvars->scroll);
    fx_beam(point2, point3, bomb_game_beam_texture, 1, 0x6FFFFFFF, 0x6FFFFFFF, 0x6FFFFFFF, 0x6FFFFFFF, 0.035f, 0.45f, pvars->scroll);
    fx_beam(point0, point1, bomb_game_beam_texture, 1, 0x7F96006B, 0x7F96006B, 0x7F96006B, 0x7F96006B, 0.08f, 0.75f, pvars->scroll);
    fx_beam(point2, point3, bomb_game_beam_texture, 1, 0x7F96006B, 0x7F96006B, 0x7F96006B, 0x7F96006B, 0.08f, 0.75f, pvars->scroll);
    fx_trail(trail_colour, bomb_game_trail_point_count, pvars->unk_2C0, pvars->unk_4C0, pvars->unk_8EC, pvars->steps, pvars->color0, pvars->color1, pvars->tex, 5);
}
/* localdecomp:end func_L24_003B66C8 */

/* localdecomp:start func_L24_003B69F8 */
__asm__(".extern D_L24_001DE804, 4");
extern void dir_turn_towards(void *, void *, void *, s32, f32);
extern void matrix_from_angles_xyz(void *, void *);

/*
 * Adds this frame's position to the trail ring in pvars (16-byte points), lagging the previous
 * point towards it, and advances the write index.
 */
void bomb_game_player1_trail_record(void *moby_ptr) {
    struct Moby *moby = moby_ptr;
    f32 tip[4] __attribute__((aligned(16)));
    f32 matrix[16] __attribute__((aligned(16)));
    f32 e[4] __attribute__((aligned(16)));
    f32 f[4] __attribute__((aligned(16)));
    f32 g[4] __attribute__((aligned(16)));
    f32 h[4] __attribute__((aligned(16)));
    f32 i[4] __attribute__((aligned(16)));
    f32 j[4] __attribute__((aligned(16)));
    struct BombGamePlayer1Vars *pvars = moby->pvar;
    *(s32 *)&pvars->color0 = 0;
    moby_point_position(&pvars->owner->bsphere, 3, tip);
    moby_joint_matrix(&pvars->owner->bsphere, 3, matrix);
    moby_point_position(&pvars->owner->bsphere, 2, e);
    vec_sub_ab(f, e, tip);
    vec_set_length(f, f, pvars->unk_8E4);
    vec_add_ab(tip, f, e);
    if (pvars->color0 == 0.0f) {
        s32 n = bomb_game_trail_point_count;
        pvars->unk_8EC = (pvars->unk_8EC + 1) % n;
        if (pvars->steps < n) {
            pvars->steps = pvars->steps + 1;
        }
    }
    g[0] = 0;
    g[1] = 0;
    g[2] = 0;
    g[3] = 0;
    if (pvars->unk_900 >= 2) {
        s32 n = bomb_game_trail_point_count;
        s32 t = n - 1;
        s32 k = (pvars->unk_8EC + t) % n;
        vec_sub_ab(h, tip, &moby->position);
        vec_sub_ba(i, (u8 *)pvars->unk_2C0 + k * 16, &moby->position);
        dir_turn_towards(j, i, h, 0, 0.5f);
        matrix_from_angles_xyz((u8 *)pvars->unk_4C0 + pvars->unk_8EC * 16, g);
        vec_add_ba((u8 *)pvars->unk_2C0 + pvars->unk_8EC * 16, j, &moby->position);
        pvars->unk_8EC = (pvars->unk_8EC + 1) % bomb_game_trail_point_count;
    }
    matrix_from_angles_xyz((u8 *)pvars->unk_4C0 + pvars->unk_8EC * 16, g);
    ((vu0_q *)pvars->unk_2C0)[pvars->unk_8EC] = *(vu0_q *)tip;
}
/* localdecomp:end func_L24_003B69F8 */
