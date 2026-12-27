#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/death_volume_update.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"


/* localdecomp:start func_L22_003E9550 */
extern struct Hero hero;
extern s32 point_in_shape_group(void *, s32);
extern void fade_to_black(s32);
extern void hero_death_done(void);
extern void hero_change_state(s32, s32);

/* Update function of an invisible trigger that kills the hero. While the hero is not in the
   exempt shape group (pvars[2]), being in group pvars[0] puts him into the death state (or
   finishes the death at once when not playing as Ratchet's normal body), and group pvars[1]
   finishes it at once. A non-zero pvars[4] replaces the group pvars[0] effect with setting a
   hero value to 0.25. */
void death_volume_update(struct Moby *moby)
{
    struct DeathVolumeVars *pvars = moby->pvar;

    switch (moby->state) {
    case 0:
        moby->state = 1;
        moby->update_dist = 0xFF;
        break;
    case 1:
        if (pvars->zone_8 >= 0 && point_in_shape_group(&hero.pos, pvars->zone_8) != 0) {
            break;
        }
        if (pvars->zone_0 >= 0 && point_in_shape_group(&hero.pos, pvars->zone_0) != 0) {
            if (pvars->unk_10 != 0) {
                hero.sink_override = 0.25f;
            } else if (hero.body_kind != 0) {
                fade_to_black(8);
                hero_death_done();
            } else {
                if (hero.state != 0x79) {
                    hero_change_state(0x79, 1);
                }
            }
        }
        if (pvars->zone_4 >= 0 && point_in_shape_group(&hero.pos, pvars->zone_4) != 0) {
            fade_to_black(8);
            hero_death_done();
        }
        break;
    }
}
/* localdecomp:end func_L22_003E9550 */
