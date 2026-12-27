#include "common.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L19_003361E0 */

extern s32 random_vector_table_frame;
__asm__(".extern D_L19_001DCD20, 4");

/* Fills the strand obstacle's pvars with defaults and colors, and converts its phase times from
   60 to 50 frames a second. */
void strand_obstacle_init(struct Moby *moby)
{
    struct StrandObstacleVars *pvars = moby->pvar;

    pvars->unk_94 = 0;
    if (pvars->ray_coll < 0) {
        pvars->ray_coll = 0xE;
    }
    if (pvars->unk_80 < 0) {
        pvars->unk_80 = 0x10;
    }
    pvars->unk_A8 = 0;
    pvars->unk_A4 = 1.0f;
    pvars->unk_A0 = 0.25f;
    pvars->unk_60 = 0x807F0000;
    pvars->unk_BC = 0x80402080;
    pvars->unk_C0 = 0x80004880;
    pvars->update = 0x8000007F;
    pvars->unk_6C = 0x8000007F;
    pvars->pvar = 0x807F0000;
    pvars->matrix = moby->position;
    pvars->sound_slot = -1;
    pvars->unk_DC = pvars->unk_DC << 3;
    pvars->matrix.z = pvars->matrix.z + 1.1f;
    pvars->timer2 = (pvars->timer2 * 5 + 2) / 6;
    pvars->timer22 = (pvars->timer22 * 5 + 2) / 6;
    pvars->timer3 = (pvars->timer3 * 5 + 2) / 6;
    random_vector_table_frame = 0;
}
/* localdecomp:end func_L19_003361E0 */

LINKER_REMNANT("asm/levels", func_L19_003362F8);
