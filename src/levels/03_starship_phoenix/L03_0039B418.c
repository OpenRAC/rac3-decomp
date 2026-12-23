#include "common.h"

/* localdecomp:start func_L03_0039B418 */
s32 func_L01_00456250(void *);
extern s32 D_L03_001DF99C;

/* Once the moby is triggered, sets the word at pvars+0xC of the moby it names (index in its own
   pvars) to 1. */
void func_L03_0039B418(void *moby) {
    void *linked_pvars;

    if ((*(u8 *)((u8 *)moby + 0x20)) == 0) {
        *(u8 *)((u8 *)moby + 0x20) = 1U;
    }
    if (func_L01_00456250(moby) != 0) {
        linked_pvars = *(void **)((u8 *)((D_L03_001DF99C + (*(*(s32 **)((u8 *)moby + 0x68)) << 8))) + 0x68);
        if ((*(s32 *)((u8 *)linked_pvars + 0xC)) != 1) {
            *(s32 *)((u8 *)linked_pvars + 0xC) = 1;
        }
    }
}
/* localdecomp:end func_L03_0039B418 */
