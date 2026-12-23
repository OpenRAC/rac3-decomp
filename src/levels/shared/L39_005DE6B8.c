#include "common.h"

/* localdecomp:start func_L39_005DE6B8 */
extern u8 D_L39_002438EC;
extern s32 func_L39_006121B0();
/* Stop callback of the multiplayer map screen: clears its open flag and releases GUI slot 23. */
void func_L39_005DE6B8(void) {
    D_L39_002438EC = 0;
    func_L39_006121B0(23);
}
/* localdecomp:end func_L39_005DE6B8 */
