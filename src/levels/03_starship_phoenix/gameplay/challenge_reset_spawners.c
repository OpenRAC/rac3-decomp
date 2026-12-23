#include "common.h"
#include "names/levels/level_03.h"
#include "names/levels/single/d_l03_001df99c.h"

/* localdecomp:start func_L03_0032ED88 */
extern u8 *moby_array;
extern void challenge_spawner_reset(u8 *);

/* Resets all eight enemy spawners of the challenge console. */
void challenge_reset_spawners(u8 *console) {
    s32 *spawner_index = (s32 *)(*(u8 **)(console + 0x68) + 0x60);
    s32 i;

    for (i = 7; i >= 0; i--) {
        challenge_spawner_reset(moby_array + (*spawner_index++ << 8));
    }
}
/* localdecomp:end func_L03_0032ED88 */
