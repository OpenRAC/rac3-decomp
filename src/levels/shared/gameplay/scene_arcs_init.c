#include "common.h"
#include "names/levels/level_10.h"
#include "names/levels/shared.h"

typedef struct { u8 pad[0x34]; s32 frame; } S_Game;
typedef struct { u8 pad[0xB0]; } S_Rec;

/* localdecomp:start func_L10_00407668 */
extern s32 scene_arc_curve_params_zeldrin;
extern u8 scene_arc_curves_zeldrin[];
extern void fx_curve_wobble_init(u8 *, s32);
/* When the target at `scene_arc_curve_params_zeldrin` is set and moby is not null, initializes three wobbling
   curves of 176 bytes each with fixed colors. */
void scene_arcs_init(s32 moby) {
    s32 i;
    u8 *arc;
    if (scene_arc_curve_params_zeldrin != 0 && moby != 0) {
        for (i = 0; i < 3; i++) {
            arc = scene_arc_curves_zeldrin + i * 176;
            *(u32 *)(arc + 32) = 0x7F7F7F7F;
            *(u32 *)(arc + 36) = 0x7F7F7F7F;
            *(u32 *)(arc + 40) = 0x7F7F2000;
            *(u32 *)(arc + 44) = 0x7F7F2000;
            fx_curve_wobble_init(arc, scene_arc_curve_params_zeldrin);
        }
    }
}
/* localdecomp:end func_L10_00407668 */

/* localdecomp:start func_L10_004076F8 */
extern s32 scene_arc_curve_params_zeldrin;
extern u8 scene_arc_curves_zeldrin[];
typedef struct {
    u8 data[176];
} WobbleCurveSlot;

extern void jagged_curve_draw(WobbleCurveSlot *, void *);

/* Draws the three wobbling curves when the target at `scene_arc_curve_params_zeldrin` is set. */
void scene_arcs_draw(void) {
    s32 i;
    for (i = 0; i < 3; i++) {
        if ((*(void * *)&scene_arc_curve_params_zeldrin) != 0) {
            jagged_curve_draw(&((WobbleCurveSlot *)&scene_arc_curves_zeldrin)[i], (*(void * *)&scene_arc_curve_params_zeldrin));
        }
    }
}
/* localdecomp:end func_L10_004076F8 */
