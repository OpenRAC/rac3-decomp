#include "common.h"
#include "names/us/levels/level_21.h"
#include "names/us/levels/shared.h"
#include "pvars/obani_draco.h"
#include "structs/moby.h"

/* localdecomp:start func_L21_0031B9B0 */
extern u8 hero_position_us[];
extern s32 func_L21_00419790(void *, s32, s32);
extern s32 func_L21_0042BFA8(void *, s32);
extern void func_L21_003F24E0(s32, s32);

/* Moby update: on first run sets its state byte and opacity. Checks two of the hero's items with a
 * helper, and if a third check passes, calls func_L21_003F24E0 with 0xCD8 and 0x1C20. */
void obani_help_zone_trigger_update_us(struct Moby *object) {
    struct ObaniHelpZoneTriggerVars *vars = object->pvar;
    if (object->state == 0) {
        object->state = 1;
        object->update_dist = 0xFF;
    }
    if (func_L21_00419790(hero_position_us, vars->cuboid_index, 0) == 0) {
        func_L21_00419790(hero_position_us, vars->cuboid_index2, 0);
    }
    if (func_L21_0042BFA8(hero_position_us, vars->zone) != 0) {
        func_L21_003F24E0(0xCD8, 0x1C20);
    }
}
/* localdecomp:end func_L21_0031B9B0 */
