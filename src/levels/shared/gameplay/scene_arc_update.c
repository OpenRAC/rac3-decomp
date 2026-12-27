#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_10.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"


/* declared by functions of L10_00407268.c, which this file was cut from */
extern s32 scene_arc_curve_params_zeldrin;

/* localdecomp:start func_L10_00407750 */
extern void moby_point_position(void *, s32, void *);
extern void vec_jitter(void *, f32);
extern void curve_handles_wobble(void *, void *);
__asm__(".extern D_L10_001D6C50, 4");

/* Moves one curve's ends to points 0 (jittered) and 1 of the moby (kept when moby is null),
   resets its colors and re-randomizes its wobble handles. */
void scene_arc_update(struct Moby *moby, struct SceneArcRecord *arc_ptr) {
    struct SceneArcRecord *arc = arc_ptr;
    s32 target;

    if (moby != 0) {
        moby_point_position(moby, 0, arc);
        vec_jitter(arc, 0.1f);
        moby_point_position(moby, 1, arc->unk_10);
    }
    target = scene_arc_curve_params_zeldrin;
    arc->unk_24 = 0x7F7F7F7F;
    arc->unk_20 = 0x7F7F7F7F;
    arc->unk_2C = 0x7F7F2000;
    arc->unk_28 = 0x7F7F2000;
    if (target != 0) {
        curve_handles_wobble(arc, (void *)target);
    }
}
/* localdecomp:end func_L10_00407750 */
