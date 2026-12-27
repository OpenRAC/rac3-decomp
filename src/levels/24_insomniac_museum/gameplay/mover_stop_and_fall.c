#include "common.h"
#include "names/levels/data_24.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"
#include "structs/insomniac_museum_records.h"
#include "structs/moby.h"

/* localdecomp:start func_L24_003A5360 */
#include "vu0.h"

extern s32 func_L24_0042C1C8(void *, s32, s32, f32, f32);
extern f32 collision_hit_point[];

/* Stops a mover's horizontal motion and lets it drop: snaps the moby to the ground if the probe
   finds it, otherwise applies gravity to the vertical speed. */
void mover_stop_and_fall(struct MoverStopAndRecord *mover, struct Moby *moby) {
    f32 old_vz = mover->unk_00.z;
    mover->unk_00.z = 0;
    mover->unk_20 = 0;
    qzero(mover);
    if (func_L24_0042C1C8(&moby->position, 0, 0, mover->above, mover->below) != 0) {
        moby->position.z = collision_hit_point[2];
    } else {
        mover->unk_00.z = old_vz - mover->unk_1C;
        moby->position.z += mover->unk_00.z;
    }
}
/* localdecomp:end func_L24_003A5360 */

/* localdecomp:start func_L24_003A53E8 */
/* Sets a mover's limits: top speed, acceleration and deceleration, then top turn rate, turn
   acceleration and turn deceleration. */
void mover_set_limits(struct MoverSetLimitsRecord *mover, f32 top_speed, f32 accel, f32 decel, f32 turn_top, f32 turn_accel, f32 turn_decel) {
    mover->top_speed = top_speed;
    mover->accel = accel;
    mover->decel = decel;
    mover->turn_top = turn_top;
    mover->turn_accel = turn_accel;
    mover->turn_decel = turn_decel;
}
/* localdecomp:end func_L24_003A53E8 */

/* localdecomp:start func_L24_003A5408 */
extern void *hero_moby[];
extern s32 moby_damageable(void);

/* Says whether a mover should be pushed away from a touched moby, by filter mode: never for the
   ignored moby; always for no moby or mode 1; mode 0 asks `moby_damageable` (probably whether it
   can be damaged); mode 3 excludes the moby in `hero_moby`. */
s32 mover_collides_with(void *touched, void *ignored, u8 mode) {
    if (ignored != 0 && touched == ignored) {
        return 0;
    }
    if (touched == 0 || mode == 1) {
        return 1;
    }
    if (mode == 0) {
        return moby_damageable() != 0;
    }
    if (mode == 3) {
        return touched != hero_moby[0];
    }
    return 0;
}
/* localdecomp:end func_L24_003A5408 */
