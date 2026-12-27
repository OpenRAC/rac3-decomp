#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "pvars/starship_phoenix.h"

/* localdecomp:start func_L03_0039BCB8 */
extern void func_L03_0042EEF8(u8 *, s32, s32, s32);
extern void func_L03_003F9310(u8 *, u8 *, f32);
extern void func_L03_00443538(u8 *, u8 *, u8 *);
extern void func_L03_0042F238(u8 *, s32, s32);
extern u8 *hero_moby[];

/* Sets the moby to animation 1 if needed and writes three float values into its vars. If the value
 * at 0xE0 exceeds 0.05, it copies a vector scaled to that length. Then calls two helpers and
 * finishes with a call using 3 and -1. */
void phoenix_follower_walk_start_us(u8 *object, struct PhoenixFollowerVars *vars) {
    if (object[0x43] != 1) {
        func_L03_0042EEF8(object, 1, 0, 10);
    }
    vars->accel = 0.0013888889f;
    vars->brake = 0.0027777778f;
    vars->max_speed = 0.050000004f;
    if (0.050000004f < vars->walker_speed) {
        func_L03_003F9310(&vars->unk_68[104], &vars->unk_68[104], 0.050000004f);
        vars->walker_speed = vars->max_speed;
    }
    func_L03_00443538(object, hero_moby[0], vars->goal);
    func_L03_0042F238(object, 3, -1);
}
/* localdecomp:end func_L03_0039BCB8 */
