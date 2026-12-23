#include "common.h"
#include "names/us/levels/level_07.h"

typedef struct {
    f32 current;
    f32 delta;
    f32 target;
} MobyBobAngleUs;

typedef struct {
    u8 pad0[0x18];
    f32 value;
    u8 pad1[4];
    u8 initialized;
    u8 pad2[0x47];
    MobyBobAngleUs *angle;
} MobyBobMobyUs;

/* localdecomp:start func_L07_003E1980 */
extern f32 func_L07_00440EE8(void);
extern f32 func_L07_00440E30(f32, f32);
extern f32 func_L07_0040D7D8(f32, f32);
extern f32 func_L07_0040CCF0(f32);

/* Wobbles a moby's angle value: on first call seeds a random target between 2 and 4 degrees, then
 * each call eases the current value toward the target and applies the change to the moby. */
void moby_bob_update_us(MobyBobMobyUs *object) {
    MobyBobAngleUs *angle = object->angle;
    f32 value;
    if (object->initialized == 0) {
        ((s32 *)angle)[1] = 0;
        angle->current = func_L07_00440EE8();
        angle->target = func_L07_00440E30(0.0349065885f, 0.069813177f);
        object->initialized = 1;
    }
    object->value = object->value - angle->delta;
    value = func_L07_0040D7D8(angle->current, angle->target);
    angle->current = value;
    angle->delta = func_L07_0040CCF0(value) * 0.2f;
    object->value = object->value + angle->delta;
}
/* localdecomp:end func_L07_003E1980 */
