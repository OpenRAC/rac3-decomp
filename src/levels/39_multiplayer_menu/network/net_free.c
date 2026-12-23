#include "common.h"

/* localdecomp:start func_L39_00519018 */
/*
 * net_free: Frees a block from the socket layer's allocator: calls the free hook in
 * D_L39_00453DD4 when one is set, otherwise func_0011C810. The pointer is passed in a0.
 */
/* follows func_L39_00518FE0 (from rac4-decomp's func_L00_005668D8) */
extern s32 D_L39_00453DD4[];
extern void func_0011C810(void);

void func_L39_00519018(void) {
    void (*free_hook)(void) = (void (*)(void))D_L39_00453DD4[0];
    if (free_hook != 0) {
        free_hook();
        return;
    }
    func_0011C810();
}
/* localdecomp:end func_L39_00519018 */

LINKER_REMNANT("asm/levels", func_L39_00519050);
