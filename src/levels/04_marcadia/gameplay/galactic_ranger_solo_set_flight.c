#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "pvars/marcadia.h"
#include "structs/marcadia_records.h"
#include "structs/moby.h"
#include "vu0.h"

typedef struct {
    /* 0x000 */ u8 pad_00[0x2D0];
    /* 0x2D0 */ vu0_q unk_2D0;
} GalacticRangerSoloSetHomeVars;


/* localdecomp:start func_L04_003CFC98 */
void moby_set_state(s32, s32, s32);
void galactic_ranger_solo_set_sequence(void *, s32, s32, s32);

/* Orders the ranger into state 13, which waits for its timer before taking off; clears that
   timer and restarts its standing animation. */
void galactic_ranger_solo_order_takeoff(struct Moby *moby) {
    ((struct GalacticRangerSoloOrderTakeoffVars *)moby->pvar)->unk_2F4 = 0;
    moby_set_state((s32) moby, 0xD, 3);
    galactic_ranger_solo_set_sequence(moby, 1, 0, 1);
    galactic_ranger_solo_set_sequence(moby, 0, 0, 1);
}
/* localdecomp:end func_L04_003CFC98 */

/* localdecomp:start func_L04_003CFCF8 */
s32 rand_int(s32, s32);
f32 rand_range(f32, f32);
f32 angle_add(f32, f32);

/* Sets up a flight: a short random delay, the heading (arg1, jittered by half a degree), the
   starting circle angle (arg1 + arg2), a random radius of 4 to 6 units and the distance along
   the heading (arg3) past which the ranger may leave. */
void galactic_ranger_solo_set_flight(struct Moby *moby, f32 heading, f32 circle_offset, f32 leave_distance) {
    struct GalacticRangerSoloVars *pvars = moby->pvar;

    pvars->timer_2F4 = rand_int(1, 6);
    pvars->leave_distance = leave_distance;
    pvars->yaw = angle_add(heading, rand_range(-0.008726646192371845f, 0.008726646192371845f));
    pvars->angle = angle_add(heading, circle_offset);
    pvars->unk_31C = rand_range(4.0f, 6.0f);
}
/* localdecomp:end func_L04_003CFCF8 */

/* localdecomp:start func_L04_003CFDA8 */

/* Sets the ranger's home position (pvar +0x2D0). */
void galactic_ranger_solo_set_home(struct Moby *moby, u8 *position) {
    ((GalacticRangerSoloSetHomeVars *)moby->pvar)->unk_2D0 = *(vu0_q *)position;
}
/* localdecomp:end func_L04_003CFDA8 */

/* localdecomp:start func_L04_003CFDB8 */
/* Copies the ranger's target-search settings and home position from a source moby, then restarts
   its standing animation. A positive second range replaces the first. */
void galactic_ranger_solo_copy_settings(struct Moby *moby, struct Moby *source) {
    struct GalacticRangerSoloVars *pvars = moby->pvar;
    struct GalacticRangerSoloRecord *settings = source->pvar;
    pvars->zone_2E0 = settings->unk_00;
    if (settings->unk_04 > 0.0f) {
        pvars->scale_2E4 = settings->unk_04;
    }
    pvars->zone_2E8 = settings->unk_08;
    if (settings->unk_0C > 0.0f) {
        pvars->scale_2E4 = settings->unk_0C;
    }
    pvars->position = source->position;
    galactic_ranger_solo_set_sequence(moby, 0, 0, 1);
}
/* localdecomp:end func_L04_003CFDB8 */

/* localdecomp:start func_L04_003CFE28 */
/* Returns 0.75. */
f32 galactic_ranger_solo_class_value_get(void) {
    return 0.75f;
}
/* localdecomp:end func_L04_003CFE28 */
