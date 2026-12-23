#include "common.h"

/* localdecomp:start func_L40_003DB068 */
extern void *D_L40_00249640[];
extern void func_003CD250(void *);
extern void func_003C2880(void *);

/* glow_destroy: frees a glow moby's four sparkles. The shared master glow (the first made, D_L40_00249640) goes to state 4 and stays; any other is removed.
 * @param moby the glow moby */
void func_L40_003DB068(u8 *moby) {
    void **sparkle_slot = (void **)(*(u8 **)(moby + 0x68) + 0x30);
    s32 i;

    for (i = 3; i >= 0; i--, sparkle_slot++) {
        if (*sparkle_slot != 0) {
            func_003CD250(*sparkle_slot);
            *sparkle_slot = 0;
        }
    }
    if (D_L40_00249640[0] == moby) {
        moby[0x20] = 4;
    } else {
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L40_003DB068 */
