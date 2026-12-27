#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"


/* localdecomp:start func_L01_00303658 */
extern void *nanotech_holder_leader[];
extern void particle_free(void *);
extern void moby_remove(struct Moby *);

/* Frees the holder's eight orb particles, then removes the holder, except the first holder,
   which goes to state 4 and stays. */
void nanotech_holder_dismiss(struct Moby *moby) {
    void **orb = (void **)((u8 *)moby->pvar + 0x30);
    s32 i;

    for (i = 7; i >= 0; i--, orb++) {
        if (*orb != 0) {
            particle_free(*orb);
            *orb = 0;
        }
    }
    if (nanotech_holder_leader[0] == moby) {
        moby->state = 4;
    } else {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L01_00303658 */
