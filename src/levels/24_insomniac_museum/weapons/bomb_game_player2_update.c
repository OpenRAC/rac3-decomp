#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/weapons_types.h"


/* localdecomp:start func_L24_003B7820 */
extern s32 bomb_game_hold_players_2_to_4;
__asm__(".extern D_001DD570, 16");
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern void bomb_game_player2_init(struct Moby *);
extern void bomb_game_player_pad_control(struct Moby *, s32, s32, void *, s32, f32);
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_point_position(void *, s32, void *);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_sounds_stop(void *, s32);

/* Update of player 2 of the bomb-dropping game: sets up in state 0, then lets its pad walk it
   and drop bombs; when a hit arrives it explodes and is hidden. Also fixes its height for the
   level. */
void bomb_game_player2_update(struct Moby *moby) {
    struct BombGamePlayer2Vars *pvars = moby->pvar;
    u8 blast_pos[16];

    if (bomb_game_hold_players_2_to_4 != 0 && moby->state < 2) return;
    if (level_current != 0x539 && level_current != 0x18) return;
    if (moby->state == 0) bomb_game_player2_init(moby);
    if (moby->state == 1) {
        bomb_game_player_pad_control(moby, 1, 0, pvars->items, pvars->max_items, pvars->item_value);
        if (damage_queue_get(moby, -1, 0) != 0) {
            moby_set_state(moby, 2, -1);
            if (moby->cur_seq != 7) moby_anim_blend(moby, 7, 0, 3);
        }
    } else if (moby->state == 2 && (moby->anim_flags & 2)) {
        moby->hit = 0xFF;
        moby_point_position(moby, 0, blast_pos);
        explosion_spawn(blast_pos, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 0.75f, 0.0f, 0.0f, 2.0f,
            0, 1, 0, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
            0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby->collision = 0;
        moby_sounds_stop(moby, 1);
        moby_set_state(moby, 3, -1);
        moby->mode_flags |= 2;
    }
    if (level_current == 0x18) moby->position.z = 101.86f;
    else moby->position.z = 48.84f;
}
/* localdecomp:end func_L24_003B7820 */

/* localdecomp:start func_L24_003B7A70 */
extern s32 bomb_game_bomb_limit;
__asm__(".extern D_L24_001DD584, 16");
extern f32 bomb_game_blast_size;
__asm__(".extern D_L24_001DD580, 16");
extern f32 bomb_game_walk_speed;
__asm__(".extern D_L24_001DD57C, 16");
extern void walker_set_params(void *, f32, f32, f32, f32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x150];
    /* 0x150 */ vu0_q unk_150;
    /* 0x160 */ u8 pad_160[0x30];
    /* 0x190 */ vu0_q unk_190;
} BombGamePlayer2UpdatePvars;


/* Sets up player 2 of the bomb-dropping game: clears two mode bits, sets walker settings, bomb
   limit and size, remembers the start position in pvars+0x150, then goes to state 1. */
void bomb_game_player2_init(struct Moby *moby_ptr) {
    struct Moby *moby = moby_ptr;
    BombGamePlayer2InitBombGamePlayer2Vars *pvars;
    moby->mode_flags &= ~0x41;
    moby->mode_flags |= ((BombGamePlayerClass *)moby->pclass)->unk_44 & 0x1000;
    moby->collision = ((BombGamePlayerClass *)moby->pclass)->collision;
    pvars = moby->pvar;
    pvars->walker.clearance = 0.1f;
    pvars->walker.radius = 0.5f;
    pvars->walker.step_up = 0.5f;
    pvars->walker.step_down = 1.0f;
    pvars->walker.max_slope = 0.7853982f;
    pvars->walker.turn_limit = 0.34906584f;
    pvars->walker.gravity = 0.00392f;
    pvars->unk_124 = bomb_game_bomb_limit;
    pvars->unk_128 = bomb_game_blast_size;
    *(vu0_q *)&((BombGamePlayer2UpdatePvars *)pvars)->unk_150 = *(vu0_q *)&moby_ptr->position;
    walker_set_params(moby, bomb_game_walk_speed, bomb_game_walk_speed, 0.50265485f, 0.50265485f);
    if (moby->cur_seq != 0) moby_anim_blend(moby, 0, 0, 3);
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L24_003B7A70 */

/* localdecomp:start func_L24_003B7B88 */
__asm__(".extern D_001DD570, 16");
__asm__(".extern D_001D545C, 16");
extern void bomb_game_player3_init(struct Moby *);

/* Update of player 3 of the bomb-dropping game: sets up in state 0, then lets its pad walk it
   and drop bombs; when a hit arrives it explodes and is hidden. Also fixes its height for the
   level. */
void bomb_game_player3_update(struct Moby *moby) {
    struct BombGamePlayer3Vars *pvars = moby->pvar;
    u8 blast_pos[16];

    if (bomb_game_hold_players_2_to_4 != 0 && moby->state < 2) return;
    if (level_current != 0x539 && level_current != 0x18) return;
    if (moby->state == 0) bomb_game_player3_init((struct Moby *)moby);
    if (moby->state == 1) {
        bomb_game_player_pad_control(moby, 2, 0, pvars->unk_940, pvars->max_items, pvars->item_value);
        if (damage_queue_get(moby, -1, 0) != 0) {
            moby_set_state(moby, 2, -1);
            if (moby->cur_seq != 1) moby_anim_blend(moby, 1, 0, 3);
        }
    } else if (moby->state == 2 && (moby->anim_flags & 2)) {
        moby->hit = 0xFF;
        moby_point_position(moby, 1, blast_pos);
        explosion_spawn(blast_pos, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 0.75f, 0.0f, 0.0f, 2.0f,
            0, 1, 0, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
            0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby->collision = 0;
        moby_sounds_stop(moby, 1);
        moby->position = pvars->unk_300;
        moby_set_state(moby, 3, -1);
        moby->mode_flags |= 2;
    }
    if (level_current == 0x18) moby->position.z = 101.86f;
    else moby->position.z = 48.84f;
}
/* localdecomp:end func_L24_003B7B88 */

/* localdecomp:start func_L24_003B7DE8 */
extern s32 bomb_game_bomb_limit_player3;
__asm__(".extern D_001DD584, 16");
extern f32 bomb_game_blast_size_player3;
__asm__(".extern D_001DD580, 16");
extern f32 bomb_game_walk_speed_player3;
__asm__(".extern D_001DD57C, 16");

/* Sets up player 3 of the bomb-dropping game: clears two mode bits, sets walker settings, bomb
   limit and size, remembers the start position in pvars+0x300, then goes to state 1. */
void bomb_game_player3_init(struct Moby *moby) {
    BombGamePlayer3Class *obj;
    BombGamePlayer3InitBombGamePlayer3Vars *pvars;

    moby->mode_flags &= ~0x41;
    obj = *(BombGamePlayer3Class **)&moby->pclass;
    pvars = *(BombGamePlayer3InitBombGamePlayer3Vars **)&moby->pvar;
    moby->mode_flags |= obj->unk_44 & 0x1000;
    moby->collision = obj->collision;
    pvars->unk_70 = 0.5f;
    pvars->unk_74 = 0.1f;
    pvars->unk_78 = 0.5f;
    pvars->unk_7C = 1.0f;
    pvars->unk_80 = 0.785398185f;
    pvars->unk_A0 = 0.34906584f;
    pvars->unk_9C = 0.00392f;
    pvars->unk_93C = bomb_game_bomb_limit_player3;
    pvars->unk_960 = bomb_game_blast_size_player3;
    *(vu0_q *)&pvars->start_position = *(vu0_q *)&moby->position;
    walker_set_params(moby, bomb_game_walk_speed_player3, bomb_game_walk_speed_player3, 0.50265485f, 0.50265485f);
    if (moby->cur_seq != 0) moby_anim_blend(moby, 0, 0, 3);
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L24_003B7DE8 */

/* localdecomp:start func_L24_003B7F00 */
__asm__(".extern D_001DD570, 16");
__asm__(".extern D_001D545C, 16");
extern void bomb_game_player4_init(struct Moby *);

/* Update of player 4 of the bomb-dropping game: sets up in state 0, then lets its pad walk it
   and drop bombs; when a hit arrives it explodes and is hidden. Also fixes its height for the
   level. */
void bomb_game_player4_update(struct Moby *moby) {
    struct BombGamePlayer4Vars *pvars = moby->pvar;
    u8 blast_pos[16];

    if (bomb_game_hold_players_2_to_4 != 0 && moby->state < 2) return;
    if (level_current != 0x539 && level_current != 0x18) return;
    if (moby->state == 0) bomb_game_player4_init(moby);
    if (moby->state == 1) {
        bomb_game_player_pad_control(moby, 2, 0, pvars->items, pvars->max_items, pvars->item_value);
        if (damage_queue_get(moby, -1, 0) != 0) {
            moby_set_state(moby, 2, -1);
            if (moby->cur_seq != 1) moby_anim_blend(moby, 1, 0, 3);
        }
    } else if (moby->state == 2 && (moby->anim_flags & 2)) {
        moby->hit = 0xFF;
        moby_point_position(moby, 2, blast_pos);
        explosion_spawn(blast_pos, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 0.75f, 0.0f, 0.0f, 2.0f,
            0, 1, 0, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
            0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby->collision = 0;
        moby_sounds_stop(moby, 1);
        moby->position = pvars->position;
        moby_set_state(moby, 3, -1);
        moby->mode_flags |= 2;
    }
    if (level_current == 0x18) moby->position.z = 101.86f;
    else moby->position.z = 48.84f;
}
/* localdecomp:end func_L24_003B7F00 */

/* localdecomp:start func_L24_003B8160 */

/* Sets up player 4 of the bomb-dropping game: clears two mode bits, sets walker settings, bomb
   limit and size, remembers the start position in pvars+0x190, then goes to state 1. */
void bomb_game_player4_init(struct Moby *moby_ptr) {
    struct Moby *moby = moby_ptr;
    BombGamePlayer4InitBombGamePlayer4Vars *pvars;
    moby->mode_flags &= ~0x41;
    moby->mode_flags |= ((BombGamePlayerClass *)moby->pclass)->unk_44 & 0x1000;
    moby->collision = ((BombGamePlayerClass *)moby->pclass)->collision;
    pvars = moby->pvar;
    pvars->walker.clearance = 0.1f;
    pvars->walker.radius = 0.5f;
    pvars->walker.step_up = 0.5f;
    pvars->walker.step_down = 1.0f;
    pvars->walker.max_slope = 0.7853982f;
    pvars->walker.turn_limit = 0.34906584f;
    pvars->walker.gravity = 0.00392f;
    pvars->unk_168 = bomb_game_bomb_limit;
    pvars->unk_16C = bomb_game_blast_size;
    *(vu0_q *)&((BombGamePlayer2UpdatePvars *)pvars)->unk_190 = *(vu0_q *)&moby_ptr->position;
    walker_set_params(moby, bomb_game_walk_speed, bomb_game_walk_speed, 0.50265485f, 0.50265485f);
    if (moby->cur_seq != 0) moby_anim_blend(moby, 0, 0, 3);
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L24_003B8160 */
