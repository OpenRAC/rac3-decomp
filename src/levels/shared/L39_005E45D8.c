#include "common.h"

/* localdecomp:start func_L39_005E45D8 */
extern s32 func_L39_005D6458(s32);
extern s32 func_L01_004910C0(s32);
extern s32 func_L39_00610490(s32);
extern void func_L39_005D6468(s32, s32);
extern void func_003E82F8(s32);
extern void func_003E8440(s32);
/* Opens the menu for a player unless one is already open or the screen is busy. Returns 1 when
   it opened it. */
s32 func_L39_005E45D8(s32 player) {
    if (func_L39_005D6458(player) != 0) {
        return 0;
    }
    if (func_L39_00610490(func_L01_004910C0(player)) != 0) {
        return 0;
    }
    func_L39_005D6468(player, 1);
    func_003E82F8(player);
    func_003E8440(func_L01_004910C0(player));
    return 1;
}
/* localdecomp:end func_L39_005E45D8 */
