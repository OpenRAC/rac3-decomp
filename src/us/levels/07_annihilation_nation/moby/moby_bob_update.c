#include "common.h"
#include "names/us/levels/level_07.h"
#include "structs/moby.h"

typedef struct {
    f32 current;
    f32 delta;
    f32 target;
} MobyBobAngleUs;


/* localdecomp:start func_L07_003E1980 */
extern f32 func_L07_00440EE8(void);
extern f32 func_L07_00440E30(f32, f32);
extern f32 func_L07_0040D7D8(f32, f32);
extern f32 func_L07_0040CCF0(f32);

/* Wobbles a moby's angle value: on first call seeds a random target between 2 and 4 degrees, then
 * each call eases the current value toward the target and applies the change to the moby. */
void moby_bob_update_us(struct Moby *object) {
    MobyBobAngleUs *angle = object->pvar;
    f32 value;
    if (object->state == 0) {
        *(s32 *) &angle->delta = 0;
        angle->current = func_L07_00440EE8();
        angle->target = func_L07_00440E30(DEG_TO_RAD(120.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(240.0f) * NTSC_FRAME_TIME);
        object->state = 1;
    }
    object->position.z = object->position.z - angle->delta;
    value = func_L07_0040D7D8(angle->current, angle->target);
    angle->current = value;
    angle->delta = func_L07_0040CCF0(value) * 0.2f;
    object->position.z = object->position.z + angle->delta;
}
/* localdecomp:end func_L07_003E1980 */
