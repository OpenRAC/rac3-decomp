#include "common.h"
#include "names/us/levels/level_30.h"
#include "pvars/vidcomic_unnamed.h"
#include "structs/moby.h"

/* localdecomp:start func_L30_003413C8 */
extern void func_L30_00409890(void *, s32, void *);
extern void func_L30_003E0528(void *, s32, f32);
extern f32 func_L30_003E0978(f32, f32);

/*
 * Updates a moby's effect vars: starts func_L30_00409890 on the +0x250 block if its flag is zero,
 * applies func_L30_003E0528 to the +0x260 block, and advances the float by 0.14544411.
 */
void vidcomic_beam_walker_spin_joint_us(struct Moby *object) {
    struct VidcomicBeamWalkerVars *state = object->pvar;
    if (state->layer.active == 0) {
        func_L30_00409890(object, 0, &state->layer);
    }
    func_L30_003E0528(&state->layer.transform, 2, state->angle);
    state->angle = func_L30_003E0978(state->angle, DEG_TO_RAD(500.0f) * NTSC_FRAME_TIME);
}
/* localdecomp:end func_L30_003413C8 */
