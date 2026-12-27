#include "common.h"
#include "names/levels/level_03.h"
#include "names/levels/single/d_l03_001df99c.h"
#include "structs/moby.h"

/* localdecomp:start func_L03_0032ED88 */
extern u8 *moby_array;
extern void challenge_spawner_reset(u8 *);

/* Resets all eight enemy spawners of the challenge console. */
void challenge_reset_spawners(struct Moby *console) {
    s32 *spawner_index = (console->pvar + 0x60);
    s32 i;

    for (i = 7; i >= 0; i--) {
        challenge_spawner_reset(moby_array + (*spawner_index++ << 8));
    }
}
/* localdecomp:end func_L03_0032ED88 */
