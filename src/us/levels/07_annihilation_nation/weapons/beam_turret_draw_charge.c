#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "vu0.h"
#include "structs/moby.h"

#include "pvars/annihilation_nation.h"
/* localdecomp:start func_L07_003AEDE0 */
extern void moby_point_position_us(void *, s32, void *);
extern f32 rand_angle_us(void);
extern void fx_billboard_us(void *, s32, s32, s32, f32, f32, f32);

/* Draws two fx_billboard glows at the moby's point 1, with sizes shrinking as the countdown at
 * vars+0xA0 runs from 60 to 0 and a random rotation. */
void beam_turret_draw_charge_us(struct Moby *obj) {
    vu0_v4 pos;
    f32 s1;
    f32 s2;

    s1 = (1.0f - (f32)((struct BeamTurretVars *)obj->pvar)->timer / 60.0f) * 3.0f;
    moby_point_position_us(obj, 1, &pos);
    fx_billboard_us(&pos, 0x31, 0x60208040, 1, s1, 0.5f, rand_angle_us());
    s2 = s1 * 0.4f;
    fx_billboard_us(&pos, 0x31, 0x7F208040, 1, s2, 0.5f, rand_angle_us());
}
/* localdecomp:end func_L07_003AEDE0 */
