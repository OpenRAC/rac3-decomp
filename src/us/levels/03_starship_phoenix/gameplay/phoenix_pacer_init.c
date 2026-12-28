#include "common.h"
#include "names/us/levels/level_03.h"
#include "pvars/starship_phoenix.h"
#include "structs/moby.h"

/* localdecomp:start func_L03_003CEE58 */
extern void func_L03_00445E50(struct Moby *, f32, f32, f32, f32);

/* Sets the moby's movement tuning values (speeds, turn rates, angle limits) in its vars, adds flags
 * 0x90, and calls func_L03_00445E50 with four rate constants. */
void phoenix_pacer_init_us(struct Moby *object) {
    struct PhoenixPacerVars *vars = object->pvar;
    s32 flags = vars->walker.flags;

    flags |= 0x90;
    vars->walker.clearance = vars->walker.radius = 0.3f;
    vars->walker.stop_distance = 0.2f;
    vars->walker.step_down = vars->walker.step_up = 0.8f;
    vars->walker.max_slope = DEG_TO_RAD(85.0f);
    vars->walker.turn_limit = DEG_TO_RAD(5.0f);
    vars->walker.gravity = 0.00272222236f;
    vars->walker.flags = flags;
    func_L03_00445E50(object, 0.0444444455f, 0.166666672f, DEG_TO_RAD(0.6f), DEG_TO_RAD(960.0f) * NTSC_FRAME_TIME);
}
/* localdecomp:end func_L03_003CEE58 */
