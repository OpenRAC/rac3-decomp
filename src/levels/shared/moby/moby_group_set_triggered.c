#include "common.h"

LINKER_REMNANT("asm/levels", func_L03_00433088);

/* localdecomp:start func_L03_004330B8 */
extern s16 *D_L03_0021C620[];
extern u8 *D_L03_001DF99C;
extern void func_L01_00456230(u8 *, s32);

/* Sets or clears the triggered bit on every moby in a moby group. */
void func_L03_004330B8(s32 group, s32 on) {
    s16 *list = D_L03_0021C620[group];
    s16 *entry;
    if (list != 0) {
        entry = list;
        do {
            func_L01_00456230(D_L03_001DF99C + ((*entry & 0x7fff) << 8), on);
        } while (*entry++ >= 0);
    }
}
/* localdecomp:end func_L03_004330B8 */
