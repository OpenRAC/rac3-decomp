#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_10.h"
#include "names/levels/shared.h"

typedef struct { u8 pad[0x34]; s32 frame; } S_Game;
typedef struct { u8 pad[0xB0]; } S_Rec;

/* declared by functions of L10_00407268.c, which this file was cut from */
extern s32 scene_arc_curve_params_zeldrin;

/* localdecomp:start func_L10_00407750 */
extern void moby_point_position(void *, s32, void *);
extern void vec_jitter(void *, f32);
extern void curve_handles_wobble(void *, void *);
extern s32 scene_arc_curve_params_zeldrin;
__asm__(".extern D_L10_001D6C50, 4");

/* Moves one curve's ends to points 0 (jittered) and 1 of the moby (kept when moby is null),
   resets its colors and re-randomizes its wobble handles. */
void scene_arc_update(void *moby, void *arc_ptr) {
    u8 *arc = (u8 *)arc_ptr;
    s32 target;

    if (moby != 0) {
        moby_point_position(moby, 0, arc);
        vec_jitter(arc, 0.1f);
        moby_point_position(moby, 1, arc + 0x10);
    }
    target = scene_arc_curve_params_zeldrin;
    *(s32 *)(arc + 0x24) = 0x7F7F7F7F;
    *(s32 *)(arc + 0x20) = 0x7F7F7F7F;
    *(s32 *)(arc + 0x2C) = 0x7F7F2000;
    *(s32 *)(arc + 0x28) = 0x7F7F2000;
    if (target != 0) {
        curve_handles_wobble(arc, (void *)target);
    }
}
/* localdecomp:end func_L10_00407750 */
