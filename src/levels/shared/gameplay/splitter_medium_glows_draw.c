#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L08_0039F4E8 */
#include "vu0.h"
extern void moby_point_position(u8 *a0, s32 a1, u8 *a2);
extern void moby_joint_matrix(void *, s32, void *);
extern void vec4_transform(void *, void *, void *);
extern void fx_billboard_draw(void *, s32, f32, f32);
__asm__(".extern D_L08_001DE168, 8");
extern s32 splitter_medium_glow_points[2];
__asm__(".extern D_L08_001DE140, 8");
extern u8 splitter_medium_glow_offsets[8];
__asm__(".extern D_L08_001DE160, 8");
extern s32 splitter_medium_glow_colors[2];
__asm__(".extern D_L08_001DE130, 8");
extern f32 splitter_medium_glow_scales[2];
__asm__(".extern D_L08_001DE128, 8");
extern f32 splitter_medium_glow_pull_distances[2];

/* For two of the moby's points, offsets the point in the joint's frame and passes it to
   `fx_billboard_draw` with that point's settings. */
void splitter_medium_glows_draw(s32 moby)
{
    s32 i;
    vu0_v4 point;
    u8 joint_matrix[0x40];
    vu0_v4 offset;

    for (i = 0; i < 2; i++) {
        moby_point_position((u8 *)moby, splitter_medium_glow_points[i], (u8 *)&point);
        moby_joint_matrix((void *)moby, splitter_medium_glow_points[i], joint_matrix);
        vec4_transform(&offset, splitter_medium_glow_offsets + i * 0x10, joint_matrix);
        vec_add_ab(&point, &point, &offset);
        fx_billboard_draw(&point, splitter_medium_glow_colors[i], splitter_medium_glow_scales[i], splitter_medium_glow_pull_distances[i]);
    }
}
/* localdecomp:end func_L08_0039F4E8 */
