#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "pvars/insomniac_museum.h"

/* NTSC-U version of `bomb_game_player1_update`. Constants changed from PAL to NTSC-U: 3 -> 4. */
#include "vu0.h"
#include "structs/moby.h"
#include "structs/insomniac_museum_records.h"

/* localdecomp:start func_L24_003B4458 */
extern s32 level_current_us;
extern s32 D_L24_001DD5B0_003B4458;
__asm__(".extern D_L24_001DD5B0_003B4458, 16");
extern s32 bomb_game_player1_common_update_us(u8 *);
extern void moby_remove_us(void *);
extern void bomb_game_player_pad_control_us(u8 *, s32, s32, void *, s32, f32);
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_point_position_us(void *, s32, void *);
extern s32 explosion_spawn_us(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_sounds_stop(void *, s32);

/* Steps a moby that pairs with a linked one: removes itself when finished, only acts in certain
 * global modes, copies hero-relative flags, plays animation 4 in state 1, and on a hit event in
 * state 2 spawns a burst effect and disables both. */
void bomb_game_player1_update_us(struct Moby *a0) {
    struct BombGamePlayer1Vars *p = a0->pvar;
    s32 t;
    if (bomb_game_player1_common_update_us(a0) != 0) {
        moby_remove_us(a0);
        return;
    }
    t = level_current_us;
    if (t != 0x539 && t != 0x18 && t != 3) {
        return;
    }
    if (p->unk_938 != 0) {
        return;
    }
    if (D_L24_001DD5B0_003B4458 != 0 && a0->state < 2) {
        return;
    }
    if (a0->state == 1) {
        p->owner->mode_flags &= 0xFFBE;
        p->owner->mode_flags |= ((struct BombGamePlayer1Record2 *)p->owner->pclass)->unk_44 & 0x1000;
        p->owner->collision = ((struct BombGamePlayer1Record2 *)p->owner->pclass)->collision;
        a0->mode_flags &= 0xFFBE;
        a0->mode_flags |= a0->pclass->mode_flags & 0x1000;
        a0->collision = a0->pclass->collision;
        bomb_game_player_pad_control_us(a0, 1, 0, p->unk_910, p->max_items, p->item_value);
        if (damage_queue_get(a0, -1, 0) != 0) {
            moby_set_state(a0, 2, -1);
            if (a0->cur_seq != 4) {
                moby_anim_blend_us(a0, 4, 0, 4);
            }
        }
    } else if (a0->state == 2) {
        if (a0->anim_flags & 2) {
            u8 v[16] __attribute__((aligned(16)));
            moby_point_position_us(a0, 5, v);
            explosion_spawn_us(v, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 0.75f, 0.0f, 0.0f, 2.0f,
                0, 1, 0, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            a0->hit = 0xFF;
            p->owner->mode_flags |= 0x41;
            p->owner->mode_flags &= 0xEFFF;
            p->owner->collision = 0;
            moby_sounds_stop(p->owner, 1);
            a0->mode_flags = (a0->mode_flags | 0x41) & 0xEFFF;
            a0->collision = 0;
            moby_sounds_stop(a0, 1);
            a0->mode_flags |= 2;
            moby_set_state(a0, 3, -1);
        }
    }
}
/* localdecomp:end func_L24_003B4458 */
