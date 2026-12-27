#include "common.h"
#include "names/levels/level_10.h"
#include "names/levels/shared.h"
#include "structs/shared_gameplay_records.h"


/* localdecomp:start func_L10_00407668 */
extern s32 scene_arc_curve_params_zeldrin;
extern u8 scene_arc_curves_zeldrin[];
extern void fx_curve_wobble_init(struct SceneArcsArc *, s32);
/* When the target at `scene_arc_curve_params_zeldrin` is set and moby is not null, initializes three wobbling
   curves of 176 bytes each with fixed colors. */
void scene_arcs_init(s32 moby) {
    s32 i;
    struct SceneArcsArc *arc;
    if (scene_arc_curve_params_zeldrin != 0 && moby != 0) {
        for (i = 0; i < 3; i++) {
            arc = scene_arc_curves_zeldrin + i * 176;
            arc->unk_20 = 0x7F7F7F7F;
            arc->unk_24 = 0x7F7F7F7F;
            arc->unk_28 = 0x7F7F2000;
            arc->unk_2C = 0x7F7F2000;
            fx_curve_wobble_init(arc, scene_arc_curve_params_zeldrin);
        }
    }
}
/* localdecomp:end func_L10_00407668 */

/* localdecomp:start func_L10_004076F8 */
typedef struct {
    u8 data[176];
} WobbleCurveSlot;

extern void jagged_curve_draw(WobbleCurveSlot *, void *);

/* Draws the three wobbling curves when the target at `scene_arc_curve_params_zeldrin` is set. */
void scene_arcs_draw(void) {
    s32 i;
    for (i = 0; i < 3; i++) {
        if ((scene_arc_curve_params_zeldrin) != 0) {
            jagged_curve_draw(&((WobbleCurveSlot *)&scene_arc_curves_zeldrin)[i], (*(void * *)&scene_arc_curve_params_zeldrin));
        }
    }
}
/* localdecomp:end func_L10_004076F8 */
