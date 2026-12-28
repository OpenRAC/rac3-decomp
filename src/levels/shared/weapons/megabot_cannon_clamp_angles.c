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
    if (DEG_TO_RAD(60.0f) < angle) {
        angles->angle = DEG_TO_RAD(60.0f);
    } else if (angle < -DEG_TO_RAD(60.0f)) {
        angles->angle = -DEG_TO_RAD(60.0f);
    }
    angle = angles->angle2;
    if (side == 0) {
        if (DEG_TO_RAD(28.0f) < angle) {
            angles->angle2 = DEG_TO_RAD(28.0f);
        } else if (angle < -DEG_TO_RAD(45.0f)) {
            angles->angle2 = -DEG_TO_RAD(45.0f);
        }
    } else {
        if (DEG_TO_RAD(45.0f) < angle) {
            angles->angle2 = DEG_TO_RAD(45.0f);
        } else if (angle < -DEG_TO_RAD(28.0f)) {
            angles->angle2 = -DEG_TO_RAD(28.0f);
        }
    }
}
/* localdecomp:end func_L06_00350D60 */
