#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/insomniac_museum_records.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L24_00355C18 */
#include "vu0.h"
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 walker_move_by(void *, void *);
extern u8 *bomb_game_spawn_bomb(void *, f32);
extern BombGamePad D_001CD0C0[];
extern s32 bomb_game_player_ports[] __attribute__((section(".sdata")));
__asm__(".extern D_L24_001DD578, 4");
__asm__(".extern D_L24_001DD57C, 4");
__asm__(".extern D_L24_001DD588, 4");
__asm__(".extern D_L24_001DD58C, 4");
extern f32 bomb_game_grid_cell_size;
extern f32 bomb_game_walk_speed;
extern f32 bomb_game_grid_origin_x;
extern f32 bomb_game_grid_origin_y;


/* Lets a controller drive a minigame character: the d-pad moves and turns it, playing the walk
   or idle animation, and cross spawns an item into a free slot, snapped to the nearest grid
   cell. The character's class selects which player's controller is read. */
void bomb_game_player_pad_control(struct Moby *moby, s32 walk_anim, s32 idle_anim, u8 **items, s32 max_items, f32 item_value) {
    f32 move[4];
    s32 player;
    s32 port;
    s32 slot;
    u32 held;
    BombGamePlayerPadControlItem *item;
    f32 grid_x;
    f32 grid_y;
    f32 frac_x;
    f32 frac_y;
    s32 cell_x;
    s32 cell_y;

    player = 0;
    if (moby == 0) {
        return;
    }
    qzero(move);
    switch (moby->oclass) {
    case 0x1B95:
        player = 0;
        break;
    case 0x1B96:
        player = 1;
        break;
    case 0x1B97:
        player = 2;
        break;
    case 0x1B9A:
        player = 3;
        break;
    }
    port = bomb_game_player_ports[player];
    if (port == -1) {
        return;
    }
    player = port;
    held = (D_001CD0C0 + player)->held;
    if (held & 0x1000) {
        move[1] = move[1] - bomb_game_walk_speed;
        moby->rotation.z = -1.5707964f;
    } else if (held & 0x4000) {
        move[1] = move[1] + bomb_game_walk_speed;
        moby->rotation.z = 1.5707964f;
    } else if (held & 0x8000) {
        move[0] = move[0] + bomb_game_walk_speed;
        moby->rotation.z = 0.0f;
    } else if (held & 0x2000) {
        move[0] = move[0] - bomb_game_walk_speed;
        moby->rotation.z = 3.1415927f;
    }
    if ((D_001CD0C0 + player)->held & 0xF000) {
        if (moby->cur_seq != walk_anim) {
            moby_anim_blend(moby, walk_anim, 0, 3);
        }
        walker_move_by(moby, move);
    } else if (moby->cur_seq != idle_anim) {
        moby_anim_blend(moby, idle_anim, 0, 3);
    }
    if ((D_001CD0C0 + player)->pressed & 0x40) {
        for (slot = 0; slot < max_items; slot++) {
            if (items[slot] == 0) {
                items[slot] = bomb_game_spawn_bomb(moby, item_value);
                if (items[slot] != 0) {
                    grid_x = (((struct BombGamePlayerPadControlItems *)items[slot])->unk_10 - bomb_game_grid_origin_x) / bomb_game_grid_cell_size;
                    grid_y = (((struct BombGamePlayerPadControlItems *)items[slot])->unk_14 - bomb_game_grid_origin_y) / bomb_game_grid_cell_size;
                    frac_x = grid_x - cvtsw_asm(cvtws_asm(grid_x));
                    frac_y = grid_y - cvtsw_asm(cvtws_asm(grid_y));
                    cell_x = (s32)((grid_x - frac_x) + 0.0001f);
                    cell_y = (s32)((grid_y - frac_y) + 0.0001f);
                    if (0.5f < frac_x) {
                        ((struct BombGamePlayerPadControlItems *)items[slot])->unk_10 = bomb_game_grid_origin_x + bomb_game_grid_cell_size * (f32)(cell_x + 1);
                    } else {
                        ((struct BombGamePlayerPadControlItems *)items[slot])->unk_10 = bomb_game_grid_origin_x + bomb_game_grid_cell_size * (f32)cell_x;
                    }
                    item = items[slot];
                    if (0.5f < frac_y) {
                        item->unk_14 = bomb_game_grid_origin_y + bomb_game_grid_cell_size * (f32)(cell_y + 1);
                    } else {
                        item->unk_14 = bomb_game_grid_origin_y + bomb_game_grid_cell_size * (f32)cell_y;
                    }
                    ((struct BombGamePlayerPadControlItems *)items[slot])->unk_98 = 0;
                    slot = max_items;
                }
            }
        }
    }
}
/* localdecomp:end func_L24_00355C18 */
