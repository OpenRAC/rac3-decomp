#include "common.h"

/* localdecomp:start func_L39_005B81C0 */
extern u8 *func_L39_0061BF38(s32 a0);
/* Copies the 8 bytes at +0x38 of local hero 0's moby to the given moby, if the hero has one. */
void func_L39_005B81C0(u8 *moby) {
    u8 *hero = func_L39_0061BF38(0);
    if (hero) {
        u8 *hero_moby = *(u8 **)(hero + 9508);
        if (hero_moby) {
            *(long *)(moby + 56) = *(long *)(hero_moby + 56);
        }
    }
}
/* localdecomp:end func_L39_005B81C0 */
