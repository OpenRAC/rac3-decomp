#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"


/* localdecomp:start func_L19_00349880 */
extern void moby_set_state(struct Moby *, s32, s32);
extern s32 moby_is_triggered(struct Moby *);
extern f32 approach_eased(void *, void *, f32, f32, f32, f32);

/* Update of an object that Gadgebots lift. While triggered its height follows the lift amount at
   pvar +0xB0 above the start position; once released it eases up to 2.8 above the start and then
   sets bit 2 of its flags. */
void gadgebot_liftable_update(struct Moby *moby)
{
    struct GadgebotLiftableVars *pvars = moby->pvar;
    switch (moby->state) {
    case 0:
        moby->scale = moby->pclass->scale * 0.2f;
        pvars->unk_6C |= 1;
        pvars->position = moby->position;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_is_triggered(moby) != 0)
            moby_set_state(moby, 2, -1);
        break;
    case 2:
        moby->position.z = pvars->unk_B0 + pvars->position.z;
        if (moby_is_triggered(moby) == 0) {
            moby->position.z = pvars->unk_B0 + pvars->position.z;
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        approach_eased(&moby->position.z, pvars->vel, pvars->position.z + 2.8f,
                      0.0006000000284984708f, 0.0006000000284984708f,
                      0.06000000238418579f);
        if (pvars->position.z + 2.8f <= moby->position.z)
            moby->mode_flags |= 2;
        break;
    }
}
/* localdecomp:end func_L19_00349880 */
