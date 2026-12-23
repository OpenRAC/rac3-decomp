#include "common.h"
#include "names/levels/level_24.h"

/* localdecomp:start func_L24_003A75F0 */
/* Initialises the controllable exhibit: scale at three quarters of its class's, health 100 and
   the starting settings in its pvars. */
void exhibit_fighter_init(u8 *moby, u8 *pvars) {
    *(u16 *)(moby + 0x34) |= 0x8000;
    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 0.75f;
    *(f32 *)(pvars + 0x30) = 100.0f;
    *(u16 *)(pvars + 0x34) = 100;
    pvars[0x170] = 4;
    pvars[0x1A8] = 5;
    *(f32 *)(pvars + 0x1B8) = 0.01f;
    *(f32 *)(pvars + 0x1BC) = 0.5f;
    *(f32 *)(pvars + 0x190) = 0.5f;
    *(f32 *)(pvars + 0x194) = 0.5f;
    *(f32 *)(pvars + 0x19C) = 0.15f;
    pvars[0x1D7] = 1;
    pvars[0x1D8] = 0;
    pvars[0x1D9] = 0;
    pvars[0x1DA] = 0;
    pvars[0x1DB] = 0xFF;
    pvars[0x171] = 0xB;
    pvars[0x172] = 0xB;
    pvars[0x176] = 1;
    *(s32 *)(pvars + 0x980) = 0;
    *(s32 *)(pvars + 0x984) = 0;
    pvars[0x39] = 0;
    pvars[0x177] = 1;
    *(f32 *)(pvars + 0x98C) = 0.75f;
}
/* localdecomp:end func_L24_003A75F0 */
