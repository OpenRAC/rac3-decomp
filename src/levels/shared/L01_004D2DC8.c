#include "common.h"

/* localdecomp:start func_L01_004D2DC8 */
/* NTSC-U level 39 uses its own callee and data address for this wrapper. */
extern s32 func_L01_004D33C8_004D2DC8();
extern s32 D_L01_001E11E8_004D2DC8[];

/* Passes the word at D_L01_001E11E8, probably the movie's audio decoder, to func_L01_004D33C8. */
void func_L01_004D2DC8(void) {
    func_L01_004D33C8_004D2DC8(D_L01_001E11E8_004D2DC8[0]);
}
/* localdecomp:end func_L01_004D2DC8 */
