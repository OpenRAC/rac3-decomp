#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L24_003C0FC0 */
extern void moby_class_bangles(void *, s32 *, s32 *);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern void moby_set_state(void *, s32, s32);

/* In state 0, chooses which of the class's optional parts (bits of +0x7C) this moby shows: one
   of the first three at random, plus either a part picked by a pvar flag or a random mix of the
   others. Then goes to state 1. */
void randomise_moby_parts(u8 *moby) {
    s32 *pvars = *(s32 **)(moby + 0x68);
    s32 bangles[2];
    s32 i;
    if (moby[0x20] == 0) {
        moby_class_bangles(moby, &bangles[0], &bangles[1]);
        *(u16 *)(moby + 0x7C) |= 1 << rand_below(3);
        if (pvars[0] != 0) {
            *(u16 *)(moby + 0x7C) |= 1 << (bangles[1] - 2);
        } else if (pvars[1] != 0) {
            *(u16 *)(moby + 0x7C) |= 1 << (bangles[1] - 1);
        } else {
            *(u16 *)(moby + 0x7C) |= 1 << rand_int(3, 4);
            for (i = 5; i < bangles[1] - 2; i++) {
                if (rand_below(2) != 0) {
                    *(u16 *)(moby + 0x7C) |= 1 << i;
                }
            }
        }
        *(u16 *)(moby + 0x34) |= 2;
        moby_set_state(moby, 1, -1);
    }
}
/* localdecomp:end func_L24_003C0FC0 */
