#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "structs/effects_types.h"


/* localdecomp:start func_L23_00403FB8 */
extern s32 cutscene_scene_frame_holostar_us[];
extern u8 cutscene_joint_trail_points_holostar_us[];
extern void moby_joint_matrix_us(void *, s32, Mtx4 *);
extern void fx_arc_glow(u8 *a0, u8 *a1, s32 a2, s32 a3, f32 f12, f32 f13);

/* While a global counter is in the range 170 to 299, draws an arc glow with fx_arc_glow at each of
 * nine joints of the moby. */
void cutscene_joint_trails_draw_us(void *a0) {
    Mtx4 m;
    Vec4 v;
    s32 i;

    if ((u32)(cutscene_scene_frame_holostar_us[0] - 170) < 130) {
        for (i = 0; i < 9; i++) {
            moby_joint_matrix_us(a0, i, &m);
            v = m.m[3];
            fx_arc_glow((u8 *)&v, cutscene_joint_trail_points_holostar_us + i * 0x60, 0x10050525, 6, 0.0f, 0.05f);
        }
    }
}
/* localdecomp:end func_L23_00403FB8 */
