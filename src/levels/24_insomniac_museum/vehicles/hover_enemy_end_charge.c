#include "common.h"
#include "names/levels/level_24.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"

/* localdecomp:start func_L24_0035A908 */
#include "vu0.h"

extern void hover_enemy_shift_height(void *, f32);

/* Ends the charge if the moby is in state 9 or the flag is set: adds the flight velocity back
   onto its position, undoes the hover height shift and clears mode bit 0x100. */
void hover_enemy_end_charge(struct Moby *moby, s32 force) {
    struct HoverEnemyEndChargeVars *pvars;
    if (force != 0 || moby->state == 9) {
        pvars = moby->pvar;
        vec_add_ab(&moby->position, &moby->position, &pvars->unk_170);
        hover_enemy_shift_height(moby, -pvars->unk_1BC);
        moby->mode_flags &= 0xFEFF;
    }
}
/* localdecomp:end func_L24_0035A908 */
