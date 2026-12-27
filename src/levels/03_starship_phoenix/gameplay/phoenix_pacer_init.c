#include "common.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "pvars/starship_phoenix.h"
#include "structs/moby.h"

/* localdecomp:start func_L03_003D0E88 */
extern void walker_set_params(struct Moby *a0, f32 a, f32 b, f32 c, f32 d);

/* Sets up the walking character's walker block: its flags, tuning values and its speed and turn
   limits. */
void phoenix_pacer_init(struct Moby *moby) {
    struct PhoenixPacerVars *pvars = moby->pvar;
    s32 flags = pvars->walker.flags;

    flags = flags | 0x90;
    pvars->walker.clearance = pvars->walker.radius = 0.3f;
    pvars->walker.stop_distance = 0.2f;
    pvars->walker.step_down = pvars->walker.step_up = 0.8f;
    pvars->walker.max_slope = 1.48352981f;
    pvars->walker.turn_limit = 0.0872664626f;
    pvars->walker.gravity = 0.00392f;
    pvars->walker.flags = flags;
    walker_set_params(moby, 0.064f, 0.20000002f, 0.01507964546f, 0.335103243f);
}
/* localdecomp:end func_L03_003D0E88 */
