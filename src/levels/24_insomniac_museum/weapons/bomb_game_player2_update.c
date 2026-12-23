#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L24_003B7820 */
extern s32 bomb_game_hold_players_2_to_4;
__asm__(".extern D_001DD570, 16");
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern void bomb_game_player2_init(u8 *);
extern void bomb_game_player_pad_control(u8 *, s32, s32, void *, s32, f32);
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
void bomb_game_player2_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 blast_pos[16];

    if (bomb_game_hold_players_2_to_4 != 0 && moby[0x20] < 2) return;
    if (level_current != 0x539 && level_current != 0x18) return;
    if (moby[0x20] == 0) bomb_game_player2_init(moby);
    if (moby[0x20] == 1) {
        bomb_game_player_pad_control(moby, 1, 0, pvars + 0x130, *(s32 *)(pvars + 0x124), *(f32 *)(pvars + 0x128));
        if (damage_queue_get(moby, -1, 0) != 0) {
            moby_set_state(moby, 2, -1);
            if (moby[0x43] != 7) moby_anim_blend(moby, 7, 0, 3);
        }
    } else if (moby[0x20] == 2 && (moby[0x60] & 2)) {
        moby[0xA8] = 0xFF;
        moby_point_position(moby, 0, blast_pos);
        explosion_spawn(blast_pos, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 0.75f, 0.0f, 0.0f, 2.0f,
            0, 1, 0, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
            0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        *(s32 *)(moby + 0x98) = 0;
        moby_sounds_stop(moby, 1);
        moby_set_state(moby, 3, -1);
        *(u16 *)(moby + 0x34) |= 2;
    }
    if (level_current == 0x18) *(f32 *)(moby + 0x18) = 101.86f;
    else *(f32 *)(moby + 0x18) = 48.84f;
}
/* localdecomp:end func_L24_003B7820 */

/* localdecomp:start func_L24_003B7A70 */
typedef struct { u8 p0[0x10]; s32 w10; u8 p14[0x30]; u16 h44; } BombGamePlayerClass;
typedef struct {
    u8 p0[0x24]; BombGamePlayerClass *p24; u8 p28[0xC]; u16 h34; u8 p36[0xD];
    u8 b43; u8 p44[0x24]; u8 *p68; u8 p6C[0x2C]; s32 w98;
} BombGamePlayerMoby;
typedef struct {
    u8 p0[0x30]; f32 f30; f32 f34; f32 f38; f32 f3C; f32 f40; u8 p44[0x18]; f32 f5C; f32 f60;
    u8 p64[0xC0]; s32 w124; f32 f128;
} BombGamePlayer2Vars;
extern s32 bomb_game_bomb_limit;
__asm__(".extern D_L24_001DD584, 16");
extern f32 bomb_game_blast_size;
__asm__(".extern D_L24_001DD580, 16");
extern f32 bomb_game_walk_speed;
__asm__(".extern D_L24_001DD57C, 16");
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);

/* Sets up player 2 of the bomb-dropping game: clears two mode bits, sets walker settings, bomb
   limit and size, remembers the start position in pvars+0x150, then goes to state 1. */
void bomb_game_player2_init(u8 *moby_ptr) {
    BombGamePlayerMoby *moby = (BombGamePlayerMoby *)moby_ptr;
    BombGamePlayer2Vars *pvars;
    moby->h34 &= ~0x41;
    moby->h34 |= moby->p24->h44 & 0x1000;
    moby->w98 = moby->p24->w10;
    pvars = (BombGamePlayer2Vars *)moby->p68;
    pvars->f34 = 0.1f;
    pvars->f30 = 0.5f;
    pvars->f38 = 0.5f;
    pvars->f3C = 1.0f;
    pvars->f40 = 0.7853982f;
    pvars->f60 = 0.34906584f;
    pvars->f5C = 0.00392f;
    pvars->w124 = bomb_game_bomb_limit;
    pvars->f128 = bomb_game_blast_size;
    *(u128_t *)((u8 *)pvars + 0x150) = *(u128_t *)(moby_ptr + 0x10);
    walker_set_params(moby, bomb_game_walk_speed, bomb_game_walk_speed, 0.50265485f, 0.50265485f);
    if (moby->b43 != 0) moby_anim_blend(moby, 0, 0, 3);
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L24_003B7A70 */

/* localdecomp:start func_L24_003B7B88 */
/* log:
 * 1. copy of `bomb_game_player2_update` (same file) with this one's offsets, state 1, and the 0x300 copy
 */
extern s32 bomb_game_hold_players_2_to_4;
__asm__(".extern D_001DD570, 16");
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
struct BombGamePlayer3Moby;
extern void bomb_game_player3_init(struct BombGamePlayer3Moby *);
extern void bomb_game_player_pad_control(u8 *, s32, s32, void *, s32, f32);
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_point_position(void *, s32, void *);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_sounds_stop(void *, s32);

/* Update of player 3 of the bomb-dropping game: sets up in state 0, then lets its pad walk it
   and drop bombs; when a hit arrives it explodes and is hidden. Also fixes its height for the
   level. */
void bomb_game_player3_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 blast_pos[16];

    if (bomb_game_hold_players_2_to_4 != 0 && moby[0x20] < 2) return;
    if (level_current != 0x539 && level_current != 0x18) return;
    if (moby[0x20] == 0) bomb_game_player3_init((struct BombGamePlayer3Moby *)moby);
    if (moby[0x20] == 1) {
        bomb_game_player_pad_control(moby, 2, 0, pvars + 0x940, *(s32 *)(pvars + 0x93C), *(f32 *)(pvars + 0x960));
        if (damage_queue_get(moby, -1, 0) != 0) {
            moby_set_state(moby, 2, -1);
            if (moby[0x43] != 1) moby_anim_blend(moby, 1, 0, 3);
        }
    } else if (moby[0x20] == 2 && (moby[0x60] & 2)) {
        moby[0xA8] = 0xFF;
        moby_point_position(moby, 1, blast_pos);
        explosion_spawn(blast_pos, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 0.75f, 0.0f, 0.0f, 2.0f,
            0, 1, 0, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
            0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        *(s32 *)(moby + 0x98) = 0;
        moby_sounds_stop(moby, 1);
        *(u128_t *)(moby + 0x10) = *(u128_t *)(pvars + 0x300);
        moby_set_state(moby, 3, -1);
        *(u16 *)(moby + 0x34) |= 2;
    }
    if (level_current == 0x18) *(f32 *)(moby + 0x18) = 101.86f;
    else *(f32 *)(moby + 0x18) = 48.84f;
}
/* localdecomp:end func_L24_003B7B88 */

/* localdecomp:start func_L24_003B7DE8 */
typedef struct BombGamePlayer3Vars {
    u8 pad0[0x70];
    f32 f70, f74, f78, f7C, f80;
    u8 pad84[0x18];
    f32 f9C, fA0;
    u8 padA4[0x898];
    s32 f93C;
    u8 pad940[0x20];
    f32 f960;
} BombGamePlayer3Vars;
typedef struct BombGamePlayer3Class {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x30];
    u16 f44;
} BombGamePlayer3Class;
typedef struct BombGamePlayer3Moby {
    u8 pad0[0x10];
    u128_t f10;
    u8 pad20[4];
    BombGamePlayer3Class *f24;
    u8 pad28[0xC];
    u16 f34;
    u8 pad36[0xD];
    u8 f43;
    u8 pad44[0x24];
    BombGamePlayer3Vars *f68;
    u8 pad6C[0x2C];
    s32 f98;
} BombGamePlayer3Moby;
extern s32 bomb_game_bomb_limit_player3;
__asm__(".extern D_001DD584, 16");
extern f32 bomb_game_blast_size_player3;
__asm__(".extern D_001DD580, 16");
extern f32 bomb_game_walk_speed_player3;
__asm__(".extern D_001DD57C, 16");
extern void walker_set_params(void *, f32, f32, f32, f32);

/* Sets up player 3 of the bomb-dropping game: clears two mode bits, sets walker settings, bomb
   limit and size, remembers the start position in pvars+0x300, then goes to state 1. */
void bomb_game_player3_init(BombGamePlayer3Moby *moby) {
    BombGamePlayer3Class *obj;
    BombGamePlayer3Vars *pvars;

    moby->f34 &= ~0x41;
    obj = moby->f24;
    pvars = moby->f68;
    moby->f34 |= obj->f44 & 0x1000;
    moby->f98 = obj->f10;
    pvars->f70 = 0.5f;
    pvars->f74 = 0.1f;
    pvars->f78 = 0.5f;
    pvars->f7C = 1.0f;
    pvars->f80 = 0.785398185f;
    pvars->fA0 = 0.34906584f;
    pvars->f9C = 0.00392f;
    pvars->f93C = bomb_game_bomb_limit_player3;
    pvars->f960 = bomb_game_blast_size_player3;
    *(u128_t *)((u8 *)pvars + 0x300) = moby->f10;
    walker_set_params(moby, bomb_game_walk_speed_player3, bomb_game_walk_speed_player3, 0.50265485f, 0.50265485f);
    if (moby->f43 != 0) moby_anim_blend(moby, 0, 0, 3);
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L24_003B7DE8 */

/* localdecomp:start func_L24_003B7F00 */
/* log:
 * 1. copy of `bomb_game_player3_update` (same task) with this one's offsets and callee
 */
extern s32 bomb_game_hold_players_2_to_4;
__asm__(".extern D_001DD570, 16");
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern void bomb_game_player4_init(u8 *);
extern void bomb_game_player_pad_control(u8 *, s32, s32, void *, s32, f32);
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_point_position(void *, s32, void *);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_sounds_stop(void *, s32);

/* Update of player 4 of the bomb-dropping game: sets up in state 0, then lets its pad walk it
   and drop bombs; when a hit arrives it explodes and is hidden. Also fixes its height for the
   level. */
void bomb_game_player4_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 blast_pos[16];

    if (bomb_game_hold_players_2_to_4 != 0 && moby[0x20] < 2) return;
    if (level_current != 0x539 && level_current != 0x18) return;
    if (moby[0x20] == 0) bomb_game_player4_init(moby);
    if (moby[0x20] == 1) {
        bomb_game_player_pad_control(moby, 2, 0, pvars + 0x170, *(s32 *)(pvars + 0x168), *(f32 *)(pvars + 0x16C));
        if (damage_queue_get(moby, -1, 0) != 0) {
            moby_set_state(moby, 2, -1);
            if (moby[0x43] != 1) moby_anim_blend(moby, 1, 0, 3);
        }
    } else if (moby[0x20] == 2 && (moby[0x60] & 2)) {
        moby[0xA8] = 0xFF;
        moby_point_position(moby, 2, blast_pos);
        explosion_spawn(blast_pos, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 0.75f, 0.0f, 0.0f, 2.0f,
            0, 1, 0, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
            0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        *(s32 *)(moby + 0x98) = 0;
        moby_sounds_stop(moby, 1);
        *(u128_t *)(moby + 0x10) = *(u128_t *)(pvars + 0x190);
        moby_set_state(moby, 3, -1);
        *(u16 *)(moby + 0x34) |= 2;
    }
    if (level_current == 0x18) *(f32 *)(moby + 0x18) = 101.86f;
    else *(f32 *)(moby + 0x18) = 48.84f;
}
/* localdecomp:end func_L24_003B7F00 */

/* localdecomp:start func_L24_003B8160 */
/* log: v1 from `bomb_game_player2_init` (same file), offsets +0x40 */
typedef struct {
    u8 p0[0x70]; f32 f70; f32 f74; f32 f78; f32 f7C; f32 f80; u8 p84[0x18]; f32 f9C; f32 fA0;
    u8 pA4[0xC4]; s32 w168; f32 f16C;
} BombGamePlayer4Vars;

/* Sets up player 4 of the bomb-dropping game: clears two mode bits, sets walker settings, bomb
   limit and size, remembers the start position in pvars+0x190, then goes to state 1. */
void bomb_game_player4_init(u8 *moby_ptr) {
    BombGamePlayerMoby *moby = (BombGamePlayerMoby *)moby_ptr;
    BombGamePlayer4Vars *pvars;
    moby->h34 &= ~0x41;
    moby->h34 |= moby->p24->h44 & 0x1000;
    moby->w98 = moby->p24->w10;
    pvars = (BombGamePlayer4Vars *)moby->p68;
    pvars->f74 = 0.1f;
    pvars->f70 = 0.5f;
    pvars->f78 = 0.5f;
    pvars->f7C = 1.0f;
    pvars->f80 = 0.7853982f;
    pvars->fA0 = 0.34906584f;
    pvars->f9C = 0.00392f;
    pvars->w168 = bomb_game_bomb_limit;
    pvars->f16C = bomb_game_blast_size;
    *(u128_t *)((u8 *)pvars + 0x190) = *(u128_t *)(moby_ptr + 0x10);
    walker_set_params(moby, bomb_game_walk_speed, bomb_game_walk_speed, 0.50265485f, 0.50265485f);
    if (moby->b43 != 0) moby_anim_blend(moby, 0, 0, 3);
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L24_003B8160 */
