#include "common.h"

/* localdecomp:start func_L03_003E0F30 */
extern s32 D_L03_001DF180[2];
extern s32 D_L03_001DF140[2];

/* Adds a callback to the player's list of up to 16, unless it is already there. */
void func_L03_003E0F30(s32 player, s32 callback) {
    s32 count = D_L03_001DF180[player];
    s32 i;
    if (count >= 16) {
        return;
    }
    for (i = 0; i < count; i++) {
        if (callback == ((s32 (*)[16])D_L03_001DF140)[player][i]) {
            return;
        }
    }
    *(s32 *)((u8 *)D_L03_001DF140 + (player * 64 + D_L03_001DF180[player] * 4)) = callback;
    D_L03_001DF180[player]++;
}
/* localdecomp:end func_L03_003E0F30 */
