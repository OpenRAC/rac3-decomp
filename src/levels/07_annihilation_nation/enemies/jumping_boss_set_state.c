#include "common.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L07_003B64D0 */
/* Moves the jumping boss to a new state, starting that state's animation. */
void func_L07_003B64D0(u8 *moby, s32 state) {
    extern void func_003C3A10(void *, s32, s32, s32);
    extern f32 func_L07_003B6DC8(u8 *, u8 *);
    u8 *pvars = *(u8 **)(moby+0x68);
    switch (state) {
    case 1: case 3: case 16:
        break;
    case 2:
        if (moby[0x43] != 22) func_003C3A10(moby,22,0,0);
        break;
    case 4:
        if (moby[0x43] != 1) func_003C3A10(moby,1,0,7);
        break;
    case 5:
        if (moby[0x43] != 0) func_003C3A10(moby,0,0,8);
        break;
    case 6:
        if (moby[0x43] != 17) func_003C3A10(moby,17,0,7);
        break;
    case 7:
        if (moby[0x43] != 5) func_003C3A10(moby,5,0,3);
        break;
    case 8:
        if (func_L07_003B6DC8(moby,pvars+0x80) > 0.0f) {
            if (moby[0x43] != 7) func_003C3A10(moby,7,0,2);
        } else {
            if (moby[0x43] != 8) func_003C3A10(moby,8,0,2);
        }
        break;
    case 9:
        if (moby[0x43] != 9) func_003C3A10(moby,9,0,3);
        break;
    case 10:
        if (moby[0x43] != 10) func_003C3A10(moby,10,0,3);
        break;
    case 11:
        if (moby[0x43] != 19) func_003C3A10(moby,19,0,3);
        break;
    case 12:
        if (moby[0x43] != 11) func_003C3A10(moby,11,0,3);
        break;
    case 13:
        if (moby[0x43] != 12) func_003C3A10(moby,12,0,3);
        break;
    case 14:
        if (moby[0x43] != 13) func_003C3A10(moby,13,0,3);
        break;
    case 15:
        if (moby[0x43] != 18) func_003C3A10(moby,18,0,3);
        break;
    case 17:
        if (moby[0x43] != 14) func_003C3A10(moby,14,0,25);
        break;
    case 18:
        if (moby[0x43] != 24) func_003C3A10(moby,24,0,3);
        break;
    case 19:
        if (moby[0x43] != 2) func_003C3A10(moby,2,0,3);
        *(f32 *)(moby+0x48) = 0.5f;
        break;
    case 20:
        if (moby[0x43] != 3) func_003C3A10(moby,3,0,3);
        break;
    case 21:
        if (moby[0x43] != 4) func_003C3A10(moby,4,0,3);
        *(f32 *)(moby+0x48) = 0.5f;
        break;
    case 22:
        if (moby[0x43] != 22) func_003C3A10(moby,22,0,3);
        break;
    case 23:
        if (moby[0x43] != 23) func_003C3A10(moby,23,0,3);
        break;
    case 24:
        if (moby[0x43] != 20) func_003C3A10(moby,20,0,3);
        break;
    case 25:
        if (moby[0x43] != 25) func_003C3A10(moby,25,0,3);
        break;
    }
    func_L01_004450F0(moby,state,-1);
}
/* localdecomp:end func_L07_003B64D0 */
