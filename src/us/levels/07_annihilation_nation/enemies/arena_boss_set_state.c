#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003B6DA0 */
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);

/* Switches the moby to state id, first starting the matching animation blend (moby_anim_blend) for
 * ids 2 and 5 to 17 when it is not already playing, then calls moby_set_state. */
void arena_boss_set_state_us(struct Moby *a0, s32 id) {
    switch (id) {
    case 1:
        break;
    case 2:
        if (a0->cur_seq != 0xC) {
            moby_anim_blend_us(a0, 0xC, 0, 0);
        }
        break;
    case 3:
    case 4:
        break;
    case 5:
        if (a0->cur_seq != 9) {
            moby_anim_blend_us(a0, 9, 0, 4);
        }
        break;
    case 6:
        if (a0->cur_seq != 6) {
            moby_anim_blend_us(a0, 6, 0, 4);
        }
        break;
    case 7:
        if (a0->cur_seq != 0xA) {
            moby_anim_blend_us(a0, 0xA, 0, 4);
        }
        break;
    case 8:
        if (a0->cur_seq != 4) {
            moby_anim_blend_us(a0, 4, 0, 4);
        }
        break;
    case 9:
        if (a0->cur_seq != 5) {
            moby_anim_blend_us(a0, 5, 0, 4);
        }
        break;
    case 10:
        if (a0->cur_seq != 1) {
            moby_anim_blend_us(a0, 1, 0, 4);
        }
        break;
    case 11:
        if (a0->cur_seq != 2) {
            moby_anim_blend_us(a0, 2, 0, 4);
        }
        break;
    case 12:
        if (a0->cur_seq != 3) {
            moby_anim_blend_us(a0, 3, 0, 4);
        }
        break;
    case 13:
        if (a0->cur_seq != 0xF) {
            moby_anim_blend_us(a0, 0xF, 0, 4);
        }
        break;
    case 14:
        if (a0->cur_seq != 0xC) {
            moby_anim_blend_us(a0, 0xC, 0, 4);
        }
        break;
    case 15:
        if (a0->cur_seq != 0xE) {
            moby_anim_blend_us(a0, 0xE, 0, 4);
        }
        break;
    case 16:
        if (a0->cur_seq != 0xD) {
            moby_anim_blend_us(a0, 0xD, 0, 4);
        }
        break;
    case 17:
        if (a0->cur_seq != 0x10) {
            moby_anim_blend_us(a0, 0x10, 0, 4);
        }
        break;
    }
    moby_set_state(a0, id, -1);
}
/* localdecomp:end func_L07_003B6DA0 */
