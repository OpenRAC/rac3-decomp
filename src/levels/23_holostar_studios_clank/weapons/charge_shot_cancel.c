#include "common.h"
#include "version.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
#include "pvars/holostar_studios_clank.h"
#include "structs/moby.h"
#include "vu0.h"


/* localdecomp:start func_L23_003098F8 */
extern s32 hero_moby[];
extern s32 charge_shot_sound_slot;
extern s32 charge_shot_hero_moby_slot;
extern void sound_stop(s32);
extern void moby_remove(s32);
extern void light_remove(s32);

/* Releases owner's shot: stops the looping sound if owner is the hero, and removes the shot and
   its light if it is still in state 0 (charging). Only the `charge_shot_hero_moby_slot` slot is checked. */
void charge_shot_cancel(s32 owner)
{
    s32 ratchet_moby = hero_moby[0];
    s32 *slot = &charge_shot_hero_moby_slot;
    struct Moby *shot;

    if (owner == ratchet_moby) {
        if (charge_shot_sound_slot != -1) {
            sound_stop(charge_shot_sound_slot);
            charge_shot_sound_slot = -1;
        }
    }
    shot = *slot;
    if (shot == 0)
        return;
    if (shot->oclass != 0x5F3) {
        *slot = 0;
        return;
    }
    if (shot->state != 0)
        return;
    {
        struct ChargeShotVars *vars = shot->pvar;
        s32 light;

        *(u8 *)LEVEL_ADDRESS(0x001D6160) = 0;
        *(u8 *)LEVEL_ADDRESS(0x001D6170) = 0;
        light = vars->light;
        if (light != -1)
            light_remove(light);
    }
    moby_remove(*slot);
    *slot = 0;
}
/* localdecomp:end func_L23_003098F8 */

/* localdecomp:start func_L23_003099A8 */
extern s32 charge_shot_other_moby_slot;

/* Returns whether the owner has a live shot: the hero uses the slot `charge_shot_hero_moby_slot`, any other
   owner `charge_shot_other_moby_slot`. */
s32 charge_shot_exists(s32 owner) {
    return *(((owner ^ hero_moby[0]) == 0) ? &charge_shot_hero_moby_slot : &charge_shot_other_moby_slot) != 0;
}
/* localdecomp:end func_L23_003099A8 */
