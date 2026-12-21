#include "common.h"

/* localdecomp:start func_L39_005E0450 */
/*
 * Part of the per-player GUI setup (see func_L39_0067C408): selects GUI context a0
 * (func_003E82F8), sets flags 0x30000 on (gui_element_set_flags) and calls func_L01_00516010 on
 * the result of func_L39_005E1ED0(a0).
 */
extern void func_003E82F8(char *);
extern s32 func_L01_00516AA0(int, int, int);
extern s32 func_L39_005E1ED0(char *);
extern s32 func_L01_00516010(char *);
void func_L39_005E0450(char *player)
{
    func_003E82F8(player);
    func_L01_00516AA0(0x30000, 1, 0);
    func_L01_00516010(func_L39_005E1ED0(player));
}
/* localdecomp:end func_L39_005E0450 */
