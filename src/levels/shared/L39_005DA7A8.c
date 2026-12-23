#include "common.h"

/* localdecomp:start func_L39_005DA7A8 */
extern s32 D_L39_00243648[2];
extern s8 D_L39_00243658[8];
extern s32 func_L01_0047B638(void);
extern s32 func_L39_00610490(s32);
extern void func_003E82F8(s32);
extern void func_L01_00516D60(s32, s32);
/* If func_L39_00610490 reports 1 for the screen from func_L01_0047B638, selects context
   `player`, records `value` for that player, clears its byte in D_L39_00243658 and shows HUD
   element 0x20001. */
void func_L39_005DA7A8(s32 player, s32 value) {
    if (func_L39_00610490(func_L01_0047B638()) == 1) {
        s32 *p;
        s8 *q;
        func_003E82F8(player);
        q = D_L39_00243658;
        p = D_L39_00243648;
        p[player] = value;
        q[player] = 0;
        func_L01_00516D60(0x20001, 1);
    }
}
/* localdecomp:end func_L39_005DA7A8 */
