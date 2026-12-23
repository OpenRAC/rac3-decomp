#include "common.h"

/* localdecomp:start func_L12_003CA478 */
/* First-frame setup: in state 0 it sets mode bit 0x8000 if the first pvar word is non-zero, sets
   mode bit 1 and moves to state 1. */
void func_L12_003CA478(void *moby) {
    if ((*(u8 *)((u8 *)moby + 0x20)) == 0) {
        if (*(*(s32 **)((u8 *)moby + 0x68)) != 0) {
            *(u16 *)((u8 *)moby + 0x34) = (u16) ((*(u16 *)((u8 *)moby + 0x34)) | 0x8000);
        }
        *(u8 *)((u8 *)moby + 0x20) = 1U;
        *(u16 *)((u8 *)moby + 0x34) = (u16) ((*(u16 *)((u8 *)moby + 0x34)) | 1);
    }
}
/* localdecomp:end func_L12_003CA478 */
