#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L07_003B64D0 */
/* Moves the jumping boss to a new state, starting that state's animation. */
void jumping_boss_set_state(u8 *moby, s32 state) {
    extern void moby_anim_blend(void *, s32, s32, s32);
    extern f32 jumping_boss_lead_yaw(u8 *, u8 *);
    u8 *pvars = *(u8 **)(moby+0x68);
    switch (state) {
    case 1: case 3: case 16:
        break;
    case 2:
        if (moby[0x43] != 22) moby_anim_blend(moby,22,0,0);
        break;
    case 4:
        if (moby[0x43] != 1) moby_anim_blend(moby,1,0,7);
        break;
    case 5:
        if (moby[0x43] != 0) moby_anim_blend(moby,0,0,8);
        break;
    case 6:
        if (moby[0x43] != 17) moby_anim_blend(moby,17,0,7);
        break;
    case 7:
        if (moby[0x43] != 5) moby_anim_blend(moby,5,0,3);
        break;
    case 8:
        if (jumping_boss_lead_yaw(moby,pvars+0x80) > 0.0f) {
            if (moby[0x43] != 7) moby_anim_blend(moby,7,0,2);
        } else {
            if (moby[0x43] != 8) moby_anim_blend(moby,8,0,2);
        }
        break;
    case 9:
        if (moby[0x43] != 9) moby_anim_blend(moby,9,0,3);
        break;
    case 10:
        if (moby[0x43] != 10) moby_anim_blend(moby,10,0,3);
        break;
    case 11:
        if (moby[0x43] != 19) moby_anim_blend(moby,19,0,3);
        break;
    case 12:
        if (moby[0x43] != 11) moby_anim_blend(moby,11,0,3);
        break;
    case 13:
        if (moby[0x43] != 12) moby_anim_blend(moby,12,0,3);
        break;
    case 14:
        if (moby[0x43] != 13) moby_anim_blend(moby,13,0,3);
        break;
    case 15:
        if (moby[0x43] != 18) moby_anim_blend(moby,18,0,3);
        break;
    case 17:
        if (moby[0x43] != 14) moby_anim_blend(moby,14,0,25);
        break;
    case 18:
        if (moby[0x43] != 24) moby_anim_blend(moby,24,0,3);
        break;
    case 19:
        if (moby[0x43] != 2) moby_anim_blend(moby,2,0,3);
        *(f32 *)(moby+0x48) = 0.5f;
        break;
    case 20:
        if (moby[0x43] != 3) moby_anim_blend(moby,3,0,3);
        break;
    case 21:
        if (moby[0x43] != 4) moby_anim_blend(moby,4,0,3);
        *(f32 *)(moby+0x48) = 0.5f;
        break;
    case 22:
        if (moby[0x43] != 22) moby_anim_blend(moby,22,0,3);
        break;
    case 23:
        if (moby[0x43] != 23) moby_anim_blend(moby,23,0,3);
        break;
    case 24:
        if (moby[0x43] != 20) moby_anim_blend(moby,20,0,3);
        break;
    case 25:
        if (moby[0x43] != 25) moby_anim_blend(moby,25,0,3);
        break;
    }
    moby_set_state(moby,state,-1);
}
/* localdecomp:end func_L07_003B64D0 */
