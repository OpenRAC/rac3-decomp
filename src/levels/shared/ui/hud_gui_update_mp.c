#include "common.h"

/* localdecomp:start func_L39_00607330 */
extern s32 D_L39_002412DC[];
extern s32 *D_L39_00241120[];
extern void func_L39_00605EF8(void *, s32);
extern void func_L39_006073C8(void *, s32);

/* Except on level 39, updates each local player's quick select menu and message box. */
void func_L39_00607330(u8 *hud) {
    s32 player;

    if (D_L39_002412DC[0] != 39) {
        for (player = 0; player < *D_L39_00241120[0]; player++) {
            func_L39_00605EF8(hud + 6304 + player * 2896, player);
            func_L39_006073C8(hud, player);
        }
    }
}
/* localdecomp:end func_L39_00607330 */
