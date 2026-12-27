#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "pvars/starship_phoenix.h"

/* localdecomp:start func_L03_0039BD78 */
extern void func_L03_0042EEF8(u8 *, s32, s32, s32);
extern void func_L03_00443538(u8 *, u8 *, u8 *);
extern void func_L03_0042F238(u8 *, s32, s32);
extern u8 *hero_moby[];

/* Switches the object to state 2 if needed, sets three float parameters in its vars, calls
 * func_L03_00443538 with the first table entry, then func_L03_0042F238 with 2 and -1. */
void phoenix_follower_run_start_us(u8 *object, struct PhoenixFollowerVars *vars) {
    if (object[0x43] != 2) {
        func_L03_0042EEF8(object, 2, 0, 10);
    }
    vars->max_speed = 0.20000002f;
    vars->accel = 0.0033333334f;
    vars->brake = 0.004166667f;
    func_L03_00443538(object, hero_moby[0], vars->goal);
    func_L03_0042F238(object, 2, -1);
}
/* localdecomp:end func_L03_0039BD78 */
