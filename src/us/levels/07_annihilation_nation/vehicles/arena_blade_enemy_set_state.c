#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

extern void arena_blade_enemy_set_state_us(void *, int);

/* localdecomp:start func_L07_003BCA60 */
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);

/* Switches the moby to the animation that matches the given kind (1-17), blending over 8 frames
 * unless it is already playing, then calls `moby_set_state` with the kind. */
void arena_blade_enemy_set_state_us(void *moby, s32 kind) {
    u8 *obj = moby;

    switch (kind) {
    case 1:
    case 2:
    case 3:
        if (obj[0x43] != 0) {
            moby_anim_blend_us(obj, 0, 0, 0);
        }
        break;
    case 4:
        if (obj[0x43] != 0) {
            moby_anim_blend_us(obj, 0, 0, 8);
        }
        break;
    case 5:
        if (obj[0x43] != 0) {
            moby_anim_blend_us(obj, 0, 0, 8);
        }
        break;
    case 10:
        if (obj[0x43] != 2) {
            moby_anim_blend_us(obj, 2, 0, 8);
        }
        break;
    case 6:
        if (obj[0x43] != 0) {
            moby_anim_blend_us(obj, 0, 0, 8);
        }
        break;
    case 7:
        if (obj[0x43] != 0) {
            moby_anim_blend_us(obj, 0, 0, 8);
        }
        break;
    case 9:
        if (obj[0x43] != 1) {
            moby_anim_blend_us(obj, 1, 0, 8);
        }
        break;
    case 11:
        if (obj[0x43] != 3) {
            moby_anim_blend_us(obj, 3, 0, 8);
        }
        break;
    case 12:
        if (obj[0x43] != 3) {
            moby_anim_blend_us(obj, 3, 0, 8);
        }
        break;
    case 13:
        if (obj[0x43] != 5) {
            moby_anim_blend_us(obj, 5, 0, 8);
        }
        break;
    case 14:
        if (obj[0x43] != 6) {
            moby_anim_blend_us(obj, 6, 0, 8);
        }
        break;
    case 15:
        if (obj[0x43] != 8) {
            moby_anim_blend_us(obj, 8, 0, 8);
        }
        break;
    case 16:
        if (obj[0x43] != 7) {
            moby_anim_blend_us(obj, 7, 0, 8);
        }
        break;
    case 17:
        if (obj[0x43] != 7) {
            moby_anim_blend_us(obj, 7, 0, 8);
        }
        break;
    }
    moby_set_state(obj, kind, -1);
}
/* localdecomp:end func_L07_003BCA60 */
