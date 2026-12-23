#include "common.h"

/* localdecomp:start func_L03_0032F600 */
extern s32 func_L01_004AA710(s32, s32);
extern void func_003A4F28(s32);

/* Stops every sound slot, of the first 52, that is playing for the moby. */
void func_L03_0032F600(s32 moby) {
    s32 slot;

    for (slot = 0; slot < 52; slot++) {
        if (func_L01_004AA710(moby, slot)) func_003A4F28(slot);
    }
}
/* localdecomp:end func_L03_0032F600 */
