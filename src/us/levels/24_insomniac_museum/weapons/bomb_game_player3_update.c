#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"
#include "vu0.h"

extern s32 D_L24_001DD5B0_003B5F90;
extern s32 level_current_us;
extern void bomb_game_player_pad_control_us(struct Moby *, s32, s32, void *, s32, f32);
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_point_position_us(void *, s32, void *);
extern s32 func_L01_0032FE90_003B5F90(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_sounds_stop(void *, s32);

/* localdecomp:start func_L24_003B5F90 */
__asm__(".extern D_L24_001DD5B0_003B5F90, 16");
__asm__(".extern D_001D545C, 16");
struct M_003B7DE8;
extern void bomb_game_player3_init_us(struct M_003B7DE8 *);

/* Update of player 3 of the bomb-dropping game: sets up in state 0, then lets its pad walk it and
   drop bombs; when a hit arrives it explodes and is hidden. Also fixes its height for the level.
   */
void bomb_game_player3_update_us(struct Moby *a0) {
    struct BombGamePlayer3Vars *p = a0->pvar;
    u8 buf[16];

    if (D_L24_001DD5B0_003B5F90 != 0 && a0->state < 2) return;
    if (level_current_us != 0x539 && level_current_us != 0x18) return;
    if (a0->state == 0) bomb_game_player3_init_us((struct M_003B7DE8 *)a0);
    if (a0->state == 1) {
        bomb_game_player_pad_control_us(a0, 2, 0, p->unk_940, p->max_items, p->item_value);
        if (damage_queue_get(a0, -1, 0) != 0) {
            moby_set_state(a0, 2, -1);
            if (a0->cur_seq != 1) moby_anim_blend_us(a0, 1, 0, 4);
        }
    } else if (a0->state == 2 && (a0->anim_flags & 2)) {
        a0->hit = 0xFF;
        moby_point_position_us(a0, 1, buf);
        func_L01_0032FE90_003B5F90(buf, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 0.75f, 0.0f, 0.0f, 2.0f,
            0, 1, 0, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
            0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        a0->mode_flags = (a0->mode_flags | 0x41) & 0xEFFF;
        a0->collision = 0;
        moby_sounds_stop(a0, 1);
        a0->position = p->unk_300;
        moby_set_state(a0, 3, -1);
        a0->mode_flags |= 2;
    }
    if (level_current_us == 0x18) a0->position.z = 101.86f;
    else a0->position.z = 48.84f;
}
/* localdecomp:end func_L24_003B5F90 */
