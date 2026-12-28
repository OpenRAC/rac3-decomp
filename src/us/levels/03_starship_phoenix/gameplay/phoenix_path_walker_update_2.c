#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "pvars/starship_phoenix.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `phoenix_path_walker_init` in
 * src/levels/03_starship_phoenix/gameplay/phoenix_path_walker_update.c. Constants changed from PAL
 * to NTSC-U: 0.00392 -> 0.00272222; 0.0512 -> 0.0355556; 0.16 -> 0.133333; 0.0150796 -> 0.010472;
 * 0.335103 -> 0.279253.
 */
extern void phoenix_path_walker_init_us(struct Moby *);

/* localdecomp:start func_L03_003CDB60 */
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void level_spline_length_get(void *);

/*
 * Initialises a moby setup: sets flag bits and a block of float tuning values in its record, calls
 * walker_set_params with turn and speed limits, and sets a field to 1 and calls
 * `level_spline_length_get` on two sub-objects.
 */
void phoenix_path_walker_init_us(struct Moby *a0) {
    struct PhoenixPathWalkerVars *obj = a0->pvar;
    void **p;
    s32 i;

    obj->walker.flags |= 0x90;
    obj->walker.radius = 0.3f;
    obj->walker.step_up = 0.8f;
    obj->walker.clearance = 0.3f;
    obj->walker.stop_distance = 0.2f;
    obj->walker.step_down = 0.8f;
    obj->walker.max_slope = DEG_TO_RAD(85.0f);
    obj->walker.turn_limit = DEG_TO_RAD(5.0f);
    obj->walker.gravity = 0.00272222236f;
    walker_set_params(a0, 0.0355555564f, 0.13333334f, DEG_TO_RAD(0.6f), DEG_TO_RAD(960.0f) * NTSC_FRAME_TIME);
    obj->direction = 1;
    p = (void **)&obj->spline_index;
    i = 1;
    do {
        i--;
        level_spline_length_get(*p);
        p++;
    } while (i >= 0);
}
/* localdecomp:end func_L03_003CDB60 */
