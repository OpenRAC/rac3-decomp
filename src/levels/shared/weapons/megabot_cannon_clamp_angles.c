#include "names/levels/shared.h"
#include "vu0.h"
#include "common.h"
#include "structs/shared_weapons_records.h"

/* declared by functions of L06_003506E0.c, which this file was cut from */

/* localdecomp:start func_L06_00350D60 */
/* Clamps a cannon's three aim angles: zeroes the first, limits the second to 60 degrees either
   way, and limits the third to -45..28 degrees for side 0 (mirrored for side 1). */
void megabot_cannon_clamp_angles(s32 moby, s32 pvars, s32 side, struct MegabotCannonClampRecord *angles) {
    f32 angle;
    f32 limit;
    angles->unk_00 = 0;
    angle = angles->angle;
    if (1.0471976f < angle) {
        angles->angle = 1.0471976f;
    } else if (angle < -1.0471976f) {
        angles->angle = -1.0471976f;
    }
    angle = angles->angle2;
    if (side == 0) {
        if (0.4886922f < angle) {
            angles->angle2 = 0.4886922f;
        } else if (angle < -0.7853982f) {
            angles->angle2 = -0.7853982f;
        }
    } else {
        if (0.7853982f < angle) {
            angles->angle2 = 0.7853982f;
        } else if (angle < -0.4886922f) {
            angles->angle2 = -0.4886922f;
        }
    }
}
/* localdecomp:end func_L06_00350D60 */
