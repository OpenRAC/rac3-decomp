#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_003D9CA0 */
typedef int u128_t __attribute__((mode(TI)));
extern u8 *moby_spawn(s32 a0, s32 a1);
/* moby_spawn_linked_effect: Spawns a helper moby of class 0x1AF3 at the position of another moby.
 * The new moby is linked to its owner (+0xB8), carries a one-byte argument in its pVar (+0x43) and is made visible (+0x34 |= 0x41).
 * @param owner the owner moby; nothing is made when its state byte is negative.
 * @param arg stored in the new moby's pVar at +0x43.
 * @return the new moby, or 0.
 */
u8 *moby_spawn_linked_effect(u8 *owner, s32 arg) {
    u8 *child;
    u8 *pvar;
    if (*(s8 *)(owner + 32) < 0) {
        return 0;
    }
    child = moby_spawn(6899, 128);
    if (child != 0) {
        pvar = *(u8 **)(child + 104);
        child[48] = 64;
        child[32] = 0;
        *(u8 **)(child + 184) = owner;
        pvar[67] = arg;
        *(s32 *)(child + 152) = 0;
        *(u16 *)(child + 52) |= 0x41;
        *(u128_t *)(child + 16) = *(u128_t *)(owner + 16);
    }
    return child;
}
/* localdecomp:end func_L40_003D9CA0 */
