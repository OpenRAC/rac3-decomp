#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"

/* localdecomp:start func_L22_003E7528 */

extern struct Hero D_001A4BE0_003E7528;
extern s32 point_in_shape_group(void *, s32);
extern void fade_to_black_us(s32);
extern void hero_death_done_us(void);
extern void hero_change_state_us(s32, s32);

/* Trigger moby: in state 1 it checks whether the hero is inside up to three regions, then raises a
 * hero value, shows hero_death_done after a fade, or switches the hero state to 0x79. */
void death_volume_update_us(struct Moby *obj)
{
    struct DeathVolumeVars *p = obj->pvar;

    switch (obj->state) {
    case 0:
        obj->state = 1;
        obj->update_dist = 0xFF;
        break;
    case 1:
        if (p->zone_8 >= 0 && point_in_shape_group(&D_001A4BE0_003E7528.pos, p->zone_8) != 0) {
            break;
        }
        if (p->zone_0 >= 0 && point_in_shape_group(&D_001A4BE0_003E7528.pos, p->zone_0) != 0) {
            if (p->unk_10 != 0) {
                D_001A4BE0_003E7528.sink_override = 0.25f;
            } else if (D_001A4BE0_003E7528.body_kind != 0) {
                fade_to_black_us(10);
                hero_death_done_us();
            } else {
                if (D_001A4BE0_003E7528.state != 0x79) {
                    hero_change_state_us(0x79, 1);
                }
            }
        }
        if (p->zone_4 >= 0 && point_in_shape_group(&D_001A4BE0_003E7528.pos, p->zone_4) != 0) {
            fade_to_black_us(10);
            hero_death_done_us();
        }
        break;
    }
}
/* localdecomp:end func_L22_003E7528 */
