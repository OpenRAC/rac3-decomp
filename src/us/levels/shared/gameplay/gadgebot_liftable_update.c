#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"

/*
 * NTSC-U version of `gadgebot_liftable_update`. Constants changed from PAL to NTSC-U: 0.0006 ->
 * 0.000416667; 0.06 -> 0.05.
 */

/* localdecomp:start func_L19_00348AD0 */
extern void moby_set_state(struct Moby *, s32, s32);
extern s32 moby_is_triggered(struct Moby *);
extern f32 approach_eased_us(void *, void *, f32, f32, f32, f32);

/* Steps a moby's state machine: scales it and stores its start position, waits for
 * `moby_is_triggered` in states 1 and 2, then in state 3 eases its height up to a target and sets a
 * flag bit when reached. */
void gadgebot_liftable_update_us(struct Moby *object)
{
    struct GadgebotLiftableVars *vars = object->pvar;
    switch (object->state) {
    case 0:
        object->scale = object->pclass->scale * 0.2f;
        vars->unk_6C |= 1;
        vars->position = object->position;
        moby_set_state(object, 1, -1);
        break;
    case 1:
        if (moby_is_triggered(object) != 0)
            moby_set_state(object, 2, -1);
        break;
    case 2:
        object->position.z = vars->unk_B0 + vars->position.z;
        if (moby_is_triggered(object) == 0) {
            object->position.z = vars->unk_B0 + vars->position.z;
            moby_set_state(object, 3, -1);
        }
        break;
    case 3:
        approach_eased_us(&object->position.z, vars->vel, vars->position.z + 2.8f,
                      0.000416666677f, 0.000416666677f,
                      0.0500000045f);
        if (vars->position.z + 2.8f <= object->position.z)
            object->mode_flags |= 2;
        break;
    }
}
/* localdecomp:end func_L19_00348AD0 */
