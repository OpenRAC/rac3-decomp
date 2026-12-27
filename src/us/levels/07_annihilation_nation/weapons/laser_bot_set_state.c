#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

extern void laser_bot_set_state_us(void *, s32);

/* localdecomp:start func_L07_003C6D58 */
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);

/* Switches the moby's animation according to kind (blending to the matching animation unless
 * already playing it, with a few kinds also setting the speed to 0.15), then sets the moby's state
 * to kind. */
void laser_bot_set_state_us(void *moby, s32 kind) {
    struct Moby *obj = moby;

    switch (kind) {
    case 1:
    case 2:
    case 3:
        if (obj->cur_seq != 0) {
            moby_anim_blend_us(obj, 0, 0, 0);
        }
        break;
    case 4:
        if (obj->cur_seq != 0) {
            moby_anim_blend_us(obj, 0, 0, 8);
        }
        break;
    case 5:
        if (obj->cur_seq != 0) {
            moby_anim_blend_us(obj, 0, 0, 8);
        }
        break;
    case 6:
        if (obj->cur_seq != 0) {
            moby_anim_blend_us(obj, 0, 0, 8);
        }
        break;
    case 9:
        if (obj->cur_seq != 1) {
            moby_anim_blend_us(obj, 1, 0, 8);
        }
        break;
    case 13:
        if (obj->cur_seq != 0) {
            moby_anim_blend_us(obj, 0, 0, 8);
        }
        break;
    case 14:
        if (obj->cur_seq != 5) {
            moby_anim_blend_us(obj, 5, 0, 8);
        }
        break;
    case 15:
        if (obj->cur_seq != 6) {
            moby_anim_blend_us(obj, 6, 0, 8);
        }
        break;
    case 16:
        if (obj->cur_seq != 7) {
            moby_anim_blend_us(obj, 7, 0, 8);
        }
        break;
    case 17:
        if (obj->cur_seq != 8) {
            moby_anim_blend_us(obj, 8, 0, 8);
        }
        break;
    case 18:
        if (obj->cur_seq != 9) {
            moby_anim_blend_us(obj, 9, 0, 8);
        }
        break;
    case 19:
        if (obj->cur_seq != 10) {
            moby_anim_blend_us(obj, 10, 0, 8);
        }
        break;
    case 20:
        if (obj->cur_seq != 11) {
            moby_anim_blend_us(obj, 11, 0, 8);
        }
        break;
    case 21:
        if (obj->cur_seq != 12) {
            moby_anim_blend_us(obj, 12, 0, 8);
        }
        break;
    case 22:
        if (obj->cur_seq != 14) {
            moby_anim_blend_us(obj, 14, 0, 8);
        }
        break;
    case 7:
    case 10:
    case 11:
    case 12:
    case 23:
        if (obj->cur_seq != 3) {
            moby_anim_blend_us(obj, 3, 0, 8);
        }
        break;
    case 24:
    case 25:
        if (obj->cur_seq != 0xD) {
            moby_anim_blend_us(obj, 0xD, 0, 8);
        }
        obj->anim_speed = 0.15f;
        break;
    case 26:
        if (obj->cur_seq != 0xB) {
            moby_anim_blend_us(obj, 0xB, 0, 0x1E);
        }
        break;
    }
    moby_set_state(obj, kind, -1);
}
/* localdecomp:end func_L07_003C6D58 */
