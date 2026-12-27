#include "common.h"
#include "names/levels/level_24.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"

/* localdecomp:start func_L24_0035A550 */
/*
 * Raises the hover height value at pvars +0x1BC by the given amount and lowers the two offsets by
 * the same, so a jump of the moby's position does not disturb its hovering.
 */
void hover_enemy_shift_height(struct Moby *moby, f32 dz) {
    struct HoverEnemyShiftHeightVars *pvars;

    pvars = moby->pvar;
    pvars->unk_1BC = (f32) ((pvars->unk_1BC) + dz);
    pvars->unk_1F4 = (f32) ((pvars->unk_1F4) - dz);
    pvars->unk_1FC = (f32) ((pvars->unk_1FC) - dz);
}
/* localdecomp:end func_L24_0035A550 */
