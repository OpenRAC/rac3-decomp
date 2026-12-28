#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/insomniac_museum_records.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L24_00354BE0 */
#include "vu0.h"
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void walker_move_by(void *, void *);
extern u8 *bomb_game_spawn_bomb(void *, f32);
extern BombGamePad pad_records_us[];
extern s32 D_L24_001E0FD0_00354BE0[] __attribute__((section(".sdata")));
__asm__(".extern D_L24_001DD5B8, 4");
__asm__(".extern D_L24_001DD5BC_00354BE0, 4");
__asm__(".extern D_L24_001DD5C8_00354BE0, 4");
__asm__(".extern D_L24_001DD5CC_00354BE0, 4");
extern f32 bomb_game_grid_cell_size_us;
extern f32 D_L24_001DD5BC_00354BE0;
extern f32 D_L24_001DD5C8_00354BE0;
extern f32 D_L24_001DD5CC_00354BE0;


/* Lets a controller drive a minigame character: the d-pad moves and turns it, playing the walk or
   idle animation, and cross spawns an item into a free slot, snapped to the nearest grid cell.
   The character's class selects which player's controller is read. */
void bomb_game_player_pad_control_us(struct Moby *obj, s32 anim, s32 idle, u8 **slots, s32 n, f32 size) {
    f32 v[4];
    s32 i;
    s32 p;
    s32 j;
    u32 btn;
    BombGamePlayerPadControlItem *m;
    f32 fx;
    f32 fy;
    f32 rx;
    f32 ry;
    s32 ix;
    s32 iy;

    i = 0;
    if (obj == 0) {
        return;
    }
    qzero(v);
    switch (obj->oclass) {
    case 0x1B95:
        i = 0;
        break;
    case 0x1B96:
        i = 1;
        break;
    case 0x1B97:
        i = 2;
        break;
    case 0x1B9A:
        i = 3;
        break;
    }
    p = D_L24_001E0FD0_00354BE0[i];
    if (p == -1) {
        return;
    }
    i = p;
    btn = (pad_records_us + i)->held;
    if (btn & 0x1000) {
        v[1] = v[1] - D_L24_001DD5BC_00354BE0;
        obj->rotation.z = -DEG_TO_RAD(90.0f);
    } else if (btn & 0x4000) {
        v[1] = v[1] + D_L24_001DD5BC_00354BE0;
        obj->rotation.z = DEG_TO_RAD(90.0f);
    } else if (btn & 0x8000) {
        v[0] = v[0] + D_L24_001DD5BC_00354BE0;
        obj->rotation.z = 0.0f;
    } else if (btn & 0x2000) {
        v[0] = v[0] - D_L24_001DD5BC_00354BE0;
        obj->rotation.z = DEG_TO_RAD(180.0f);
    }
    if ((pad_records_us + i)->held & 0xF000) {
        if (obj->cur_seq != anim) {
            moby_anim_blend_us(obj, anim, 0, 4);
        }
        walker_move_by(obj, v);
    } else if (obj->cur_seq != idle) {
        moby_anim_blend_us(obj, idle, 0, 4);
    }
    if ((pad_records_us + i)->pressed & 0x40) {
        for (j = 0; j < n; j++) {
            if (slots[j] == 0) {
                slots[j] = bomb_game_spawn_bomb(obj, size);
                if (slots[j] != 0) {
                    fx = (((struct BombGamePlayerPadControlSlots *)slots[j])->unk_10 - D_L24_001DD5C8_00354BE0) / bomb_game_grid_cell_size_us;
                    fy = (((struct BombGamePlayerPadControlSlots *)slots[j])->unk_14 - D_L24_001DD5CC_00354BE0) / bomb_game_grid_cell_size_us;
                    rx = fx - cvtsw_asm(cvtws_asm(fx));
                    ry = fy - cvtsw_asm(cvtws_asm(fy));
                    ix = (s32)((fx - rx) + 0.0001f);
                    iy = (s32)((fy - ry) + 0.0001f);
                    if (0.5f < rx) {
                        ((struct BombGamePlayerPadControlSlots *)slots[j])->unk_10 = D_L24_001DD5C8_00354BE0 + bomb_game_grid_cell_size_us * (f32)(ix + 1);
                    } else {
                        ((struct BombGamePlayerPadControlSlots *)slots[j])->unk_10 = D_L24_001DD5C8_00354BE0 + bomb_game_grid_cell_size_us * (f32)ix;
                    }
                    m = slots[j];
                    if (0.5f < ry) {
                        m->unk_14 = D_L24_001DD5CC_00354BE0 + bomb_game_grid_cell_size_us * (f32)(iy + 1);
                    } else {
                        m->unk_14 = D_L24_001DD5CC_00354BE0 + bomb_game_grid_cell_size_us * (f32)iy;
                    }
                    ((struct BombGamePlayerPadControlSlots *)slots[j])->unk_98 = 0;
                    j = n;
                }
            }
        }
    }
}
/* localdecomp:end func_L24_00354BE0 */
