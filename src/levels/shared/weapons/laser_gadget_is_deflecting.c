#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L04_00377698 */
extern s32 laser_gadget_deflect_emitter[];
extern s32 laser_gadget_deflect_active[];
extern s32 laser_gadget_deflect_frames;

/* Returns 1 when the laser gadget is deflecting the beam of this emitter and has been active for
   at least 7 frames. */
s32 laser_gadget_is_deflecting(s32 emitter) {
    if (emitter != laser_gadget_deflect_emitter[0]) {
        return 0;
    }
    if (laser_gadget_deflect_active[0] != 1) {
        return 0;
    }
    if (laser_gadget_deflect_frames < 7) {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L04_00377698 */

/* localdecomp:start func_L04_003776D8 */
extern s32 laser_gadget_deflect_emitter[];
extern s32 laser_gadget_deflect_hit;

/* Returns what the deflected beam is hitting when the gadget's deflection belongs to this
   emitter, and 0 otherwise. */
s32 laser_gadget_get_hit_moby(s32 emitter) {
    if (emitter != laser_gadget_deflect_emitter[0]) {
        return 0;
    }
    return laser_gadget_deflect_hit;
}
/* localdecomp:end func_L04_003776D8 */

/* localdecomp:start func_L04_003776F8 */
extern s32 laser_gadget_deflect_active[];
extern s32 D_L04_001E1B40[];
extern s32 D_L04_001E1B84[];
extern s32 laser_gadget_deflect_frames;

/* Clears the gadget's deflection state (active flag and active frame count) and sets the word at
   D_L04_001E1B40 to 30. */
void laser_gadget_reset_deflection(void) {
    laser_gadget_deflect_active[0] = 0;
    D_L04_001E1B40[0] = 30;
    D_L04_001E1B84[0] = 0;
    laser_gadget_deflect_frames = 0;
}
/* localdecomp:end func_L04_003776F8 */

/* localdecomp:start func_L04_00377720 */
typedef int u128_00376398 __attribute__((mode(TI)));

extern s32 laser_gadget_deflect_active[];
extern u128_00376398 laser_gadget_deflect_end[];
extern u128_00376398 laser_gadget_position[];

/* Copies out the far point of the deflected beam and returns 1 while deflecting; otherwise
   copies the gadget's own point and returns 0. */
s32 laser_gadget_get_target_point(u128_00376398 *point) {
    if (laser_gadget_deflect_active[0] != 1) {
        *point = laser_gadget_position[0];
        return 0;
    }
    *point = laser_gadget_deflect_end[0];
    return 1;
}
/* localdecomp:end func_L04_00377720 */

/* localdecomp:start func_L04_00377760 */
extern void vec_set_length(void *, void *, f32);
extern s32 laser_gadget_deflect_active[];
extern u128_00376398 laser_gadget_deflect_end[];
extern u128_00376398 laser_gadget_deflect_start[];
extern u128_00376398 laser_gadget_facing[];

/* Writes the unit direction of the deflected beam and returns 1 while deflecting; otherwise
   copies the gadget's facing and returns 0. */
s32 laser_gadget_get_direction(u128_00376398 *direction) {
    if (laser_gadget_deflect_active[0] != 1) {
        *direction = laser_gadget_facing[0];
        return 0;
    }
    vec_sub_ab(direction, laser_gadget_deflect_end, laser_gadget_deflect_start);
    vec_set_length(direction, direction, 1.0f);
    return 1;
}
/* localdecomp:end func_L04_00377760 */
