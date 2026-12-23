#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005B81C0 */
extern u8 *hero_local_get(s32 a0);
/* Copies the 8 bytes at +0x38 of local hero 0's moby to the given moby, if the hero has one. */
void func_L39_005B81C0(u8 *moby) {
    u8 *ratchet = hero_local_get(0);
    if (ratchet) {
        u8 *ratchet_moby = *(u8 **)(ratchet + 9508);
        if (ratchet_moby) {
            *(long *)(moby + 56) = *(long *)(ratchet_moby + 56);
        }
    }
}
/* localdecomp:end func_L39_005B81C0 */
