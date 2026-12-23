#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_003DB068 */
extern void *orb_direction_owner[];
extern void particle_free(void *);
extern void moby_remove(void *);

/* glow_destroy: frees a glow moby's four sparkles. The shared master glow (the first made, `orb_direction_owner`) goes to state 4 and stays; any other is removed.
 * @param moby the glow moby */
void glow_destroy(u8 *moby) {
    void **sparkle_slot = (void **)(*(u8 **)(moby + 0x68) + 0x30);
    s32 i;

    for (i = 3; i >= 0; i--, sparkle_slot++) {
        if (*sparkle_slot != 0) {
            particle_free(*sparkle_slot);
            *sparkle_slot = 0;
        }
    }
    if (orb_direction_owner[0] == moby) {
        moby[0x20] = 4;
    } else {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L40_003DB068 */
