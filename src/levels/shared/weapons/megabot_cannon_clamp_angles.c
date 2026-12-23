#include "names/levels/shared.h"
#include "vu0.h"
#include "common.h"

/* declared by functions of L06_003506E0.c, which this file was cut from */
extern void megabot_place_turret(void *arg0, u8 *arg1);

/* localdecomp:start func_L06_00350D60 */
/* Clamps a cannon's three aim angles: zeroes the first, limits the second to 60 degrees either
   way, and limits the third to -45..28 degrees for side 0 (mirrored for side 1). */
void megabot_cannon_clamp_angles(s32 moby, s32 pvars, s32 side, f32 *angles) {
    f32 angle;
    f32 limit;
    *(s32 *)angles = 0;
    angle = angles[1];
    if (1.0471976f < angle) {
        angles[1] = 1.0471976f;
    } else if (angle < -1.0471976f) {
        angles[1] = -1.0471976f;
    }
    angle = angles[2];
    if (side == 0) {
        if (0.4886922f < angle) {
            angles[2] = 0.4886922f;
        } else if (angle < -0.7853982f) {
            angles[2] = -0.7853982f;
        }
    } else {
        if (0.7853982f < angle) {
            angles[2] = 0.7853982f;
        } else if (angle < -0.4886922f) {
            angles[2] = -0.4886922f;
        }
    }
}
/* localdecomp:end func_L06_00350D60 */
