#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_21.h"
#include "pvars/obani_draco.h"
#include "structs/moby.h"

/* localdecomp:start func_L21_003BE250 */
extern void moby_remove(void *);

/* Removes the moby if it has no pvars; on its first frame sets bit 0 of the flags at pvars
   +0x6C. */
void obani_boss_part_setup(struct Moby *moby) {
    struct ClassL21_003be250Vars *pvars = moby->pvar;

    if (pvars == 0) {
        moby_remove(moby);
        return;
    }
    if (moby->state == 0) {
        pvars->unk_6C |= 1;
        moby->state = 1;
    }
}
/* localdecomp:end func_L21_003BE250 */
