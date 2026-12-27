#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003BB200 */
extern void moby_anim_blend_us(u8 *, s32, s32, s32);
extern void moby_set_state(u8 *, s32, s32);

/* Switches a moby to the given state: first blends to anim 0 (states 1-10), anim 1 (state 11) or
 * anim 3 (states 12-14) when not already playing it, then calls moby_set_state. */
void arena_l07_hover_enemy_set_state_us(struct Moby *obj, s32 state) {
    switch (state) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        if (obj->cur_seq != 0) {
            moby_anim_blend_us(obj, 0, 0, 8);
        }
        break;
    case 11:
        if (obj->cur_seq != 1) {
            moby_anim_blend_us(obj, 1, 0, 8);
        }
        break;
    case 12:
        if (obj->cur_seq != 3) {
            moby_anim_blend_us(obj, 3, 0, 8);
        }
        break;
    case 13:
    case 14:
        if (obj->cur_seq != 3) {
            moby_anim_blend_us(obj, 3, 0, 8);
        }
        break;
    }
    moby_set_state(obj, state, -1);
}
/* localdecomp:end func_L07_003BB200 */
