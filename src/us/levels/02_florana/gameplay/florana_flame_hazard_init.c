#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "pvars/florana.h"
#include "structs/moby.h"

/* localdecomp:start func_L02_003A0540 */
extern f32 rand_range_us(f32, f32);

/* On first call (byte 0x20 is 0) fills the moby's vars with a random angular speed from rand_range,
 * a 0x78 life, scale and timers, marks it started and sets flags 0x808. */
void florana_flame_hazard_init_us(struct Moby *self) {
    struct FloranaFlameHazardVars *s;

    if (self->state == 0) {
        s = self->pvar;
        s->spin_speed = rand_range_us(DEG_TO_RAD(90.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
        s->remove_timer = 0x78;
        s->radius = 0.65f;
        s->collision_delay = 0x3C;
        s->gravity = 0.0027222224f;
        s->bounces_left = 7;
        self->state = 1;
        self->mode_flags |= 0x808;
    }
}
/* localdecomp:end func_L02_003A0540 */
