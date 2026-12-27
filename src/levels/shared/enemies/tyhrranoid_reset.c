#include "common.h"
#include "names/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"


/* localdecomp:start func_L13_003ADA98 */
extern void tyhrranoid_enter_start_state(struct Moby *a);

/* Chooses flying (byte +0x95 = 0, when pvars +0x3AB is set) or on foot (1), clears the
   has-retreated flag at pvars +0x3AF and enters the starting state. */
void tyhrranoid_reset(struct Moby *moby, struct TyhrranoidVars *pvars) {
    if (pvars->unk_3AB != 0) {
        moby->behavior = 0;
    } else {
        moby->behavior = 1;
    }
    pvars->unk_3AF = 0;
    tyhrranoid_enter_start_state(moby);
}
/* localdecomp:end func_L13_003ADA98 */
