#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_weapon_mask_index */
/* mp_weapon_mask_index: Map a weapon ID to its bit index in the room's weapon list. Return -1
   for an unrecognized ID. */
s32 mp_weapon_mask_index(s32 weaponId)
{
    s32 bitIndex = -1;

    switch (weaponId) {
    case 3:
        bitIndex = 0;
        break;
    case 1:
        bitIndex = 1;
        break;
    case 2:
        bitIndex = 2;
        break;
    case 4:
        bitIndex = 3;
        break;
    case 5:
        bitIndex = 4;
        break;
    case 6:
        bitIndex = 5;
        break;
    case 9:
        bitIndex = 6;
        break;
    case 7:
        bitIndex = 7;
        break;
    case 10:
        bitIndex = 8;
        break;
    }
    return bitIndex;
}
/* localdecomp:end mp_weapon_mask_index */
