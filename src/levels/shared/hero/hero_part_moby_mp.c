#include "common.h"

/* localdecomp:start func_L39_0063E9E8 */
/* Returns one of the hero's mobys by slot: 0 his own, 1 the one at +0x544, 2 the held item; 0
   for any other slot. */
s32 func_L39_0063E9E8(u8 *hero, s32 slot) {
    if (slot == 0) {
        return *(s32 *)(hero + 0x2524);
    }
    if (slot == 1) {
        return *(s32 *)(hero + 0x544);
    }
    if (slot == 2) {
        return *(s32 *)(hero + 0x450);
    }
    return 0;
}
/* localdecomp:end func_L39_0063E9E8 */
