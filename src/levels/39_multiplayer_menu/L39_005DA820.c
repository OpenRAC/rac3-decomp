#include "common.h"

/* localdecomp:start func_L39_005DA820 */
/*
 * Part of the per-player GUI setup (see func_L39_0067C408): selects GUI context arg0
 * (func_003E82F8), hides the element 0x20001 (gui_element_set_visible, func_L01_00516D60) and
 * calls func_L01_00516010 on the result of func_L01_0047B638(arg0).
 */
extern void func_003E82F8(char *);
extern s32 func_L01_00516D60(int, int);
extern s32 func_L01_0047B638(char *);
extern s32 func_L01_00516010(char *);

void func_L39_005DA820(char *player) {
    func_003E82F8(player);
    func_L01_00516D60(0x20001, 0);
    func_L01_00516010(func_L01_0047B638(player));
}
/* localdecomp:end func_L39_005DA820 */
