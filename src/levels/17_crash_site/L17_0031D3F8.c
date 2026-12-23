#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L17_0031D3F8 */
typedef struct { s32 f0; } S_D3F8_D;
typedef struct { u8 p0[0x20]; u8 state; u8 p21[0xF]; u8 b30; u8 p31[0x37]; S_D3F8_D *pvars; } S_D3F8_O;
extern void moby_set_state(S_D3F8_O *, s32, s32);
/* Setup for a moby in state 0: sets byte +0x30 to 0xFF (probably so that it is updated at any
   distance), clears the first word of its pvars and enters state 1. */
void func_L17_0031D3F8(S_D3F8_O *a0) {
    S_D3F8_O *moby = a0;
    S_D3F8_D *pvars = moby->pvars;
    if (moby->state == 0) {
        moby->b30 = 0xFF;
        pvars->f0 = 0;
        moby_set_state(a0, 1, -1);
    }
}
/* localdecomp:end func_L17_0031D3F8 */
