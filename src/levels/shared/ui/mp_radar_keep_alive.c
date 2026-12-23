#include "common.h"

/* localdecomp:start func_L39_005E04A0 */
extern s32 D_L39_00243958[2];
extern u8 D_L39_00243968[4];
extern s32 func_L39_005E1ED0(void);
extern s32 func_L39_00610490(s32 a0);
extern void func_L01_00516AA0(s32 a0, s32 a1, s32 a2);

/* Keeps the player's radar up for the given number of frames, while the radar screen is in state
   1. */
void func_L39_005E04A0(s32 player, s32 frames) {
    if (func_L39_00610490(func_L39_005E1ED0()) == 1) {
        D_L39_00243958[player] = frames;
        D_L39_00243968[player] = 0;
        func_L01_00516AA0(0x30000, 1, 1);
    }
}
/* localdecomp:end func_L39_005E04A0 */
