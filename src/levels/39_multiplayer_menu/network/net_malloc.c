#include "common.h"

/* localdecomp:start func_L39_00518FE0 */
/*
 * net_malloc: Allocator used by the socket layer. Calls the allocator hook stored in
 * D_L39_00453DD0 when one is set; otherwise falls back to func_0011C7B8. The takes-a-size
 * prototype is hidden: callers cast it to s32 -> pointer. See net_free (func_L39_00519018) for
 * the free side.
 */
extern s32 D_L39_00453DD0[];
extern void func_0011C7B8(void);

/* from rac4-decomp's func_L00_005668D8, renamed */
void func_L39_00518FE0(void) {
    void (*alloc_hook)(void) = (void (*)(void))D_L39_00453DD0[0];
    if (alloc_hook != 0) {
        alloc_hook();
        return;
    }
    func_0011C7B8();
}
/* localdecomp:end func_L39_00518FE0 */
