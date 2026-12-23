#include "common.h"

/* localdecomp:start func_L39_0061C460 */
/* Returns the word at +0x70 of the moby's pvars, or 0 when there is no moby or it has no pvars. */
s32 func_L39_0061C460(void *moby) {
    void *pvars;

    if ((moby == 0) || (pvars = (*(void **)((u8 *)moby + 0x68)), (pvars == 0))) {
        return 0;
    }
    return (*(s32 *)((u8 *)pvars + 0x70));
}
/* localdecomp:end func_L39_0061C460 */

/* localdecomp:start func_L39_0061C488 */
typedef s32 (*Fn_00619D10)(void *);
extern Fn_00619D10 *func_L39_005C1018(void);
/* Calls the first entry of the moby's class interface on it and returns the result; 0 when there
   is no moby. */
s32 func_L39_0061C488(void *moby) {
    s32 result;
    if (moby) {
        result = func_L39_005C1018()[0](moby);
    } else {
        result = 0;
    }
    return result;
}
/* localdecomp:end func_L39_0061C488 */

/* localdecomp:start func_L39_0061C4D0 */
typedef struct { s32 w0; u8 pad[0x44C]; void *owner; } E_619D58;
typedef struct { u8 pad[0x90]; s32 w90; } M_619D58;
extern E_619D58 *D_L39_0024CE20[];
/* Finds the multiplayer player whose moby field is this moby, stores it in `player_out` and its
   UID in the moby's +0x90. Stores 0 in `player_out` when no player has it. */
void func_L39_0061C4D0(M_619D58 *moby, E_619D58 **player_out) {
    s32 i;
    for (i = 0; i < 8; i++) {
        E_619D58 *player = D_L39_0024CE20[i];
        if (player != 0 && player->owner == moby) {
            *player_out = player;
            moby->w90 = player->w0;
            return;
        }
    }
    *player_out = 0;
}
/* localdecomp:end func_L39_0061C4D0 */
