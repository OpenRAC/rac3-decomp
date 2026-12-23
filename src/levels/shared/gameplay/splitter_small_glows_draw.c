#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef struct {
    u8 p0[0x30];
    u8 v30[0x0E];
    u8 b3E;
    u8 p3F[0x5E - 0x3F];
    u8 b5E;
    u8 b5F;
    u8 p60[0x160 - 0x60];
    u8 v160[0x304 - 0x160];
    s32 i304;
    f32 f308;
} S_Vars3A1638;
typedef struct {
    u8 p0[0x20]; u8 state;
    u8 p21[0x68 - 0x21]; S_Vars3A1638 *vars;
} S_Moby3A1638;
typedef struct {
    u8 pad0[16];
    u8 pos[33];
    u8 b49;
    u8 pad32[61];
    u8 b111;
    u8 pad70[38];
    u16 h150;
} Moby_3A1DD8;

/* localdecomp:start func_L08_003A16C8 */
extern void splitter_small_glows_draw(s32);
__asm__(".extern D_L05_001DD7E0, 8");
extern u8 triple_beam_facing_glow_offset[8];
__asm__(".extern D_L05_001DD7F0, 4");
extern f32 triple_beam_facing_glow_min_dot;
__asm__(".extern D_L05_001DD7D0, 4");
extern s32 triple_beam_facing_glow_color;
__asm__(".extern D_L05_001DD7D8, 4");
extern f32 D_L05_001DD7D8;
__asm__(".extern D_L05_001DD7D4, 4");
extern f32 D_L05_001DD7D4;
extern void moby_joint_matrix(void *, s32, void *);
extern void vec4_transform(void *, void *, void *);
extern void fx_billboard_draw(void *, s32, f32, f32);
__asm__(".extern D_L08_001DE228, 8");
extern s32 splitter_small_glow_points[2];
__asm__(".extern D_L08_001DE200, 8");
extern u8 splitter_small_glow_offsets[8];
__asm__(".extern D_L08_001DE220, 8");
extern s32 splitter_small_glow_colors[2];
__asm__(".extern D_L08_001DE1F0, 8");
extern f32 splitter_small_glow_scales[2];
__asm__(".extern D_L08_001DE1E8, 8");
extern f32 splitter_small_glow_pull_distances[2];
extern void moby_point_position(u8 *a0, s32 a1, u8 *a2);

/* For two of the moby's points, offsets the point in the joint's frame and passes it to
   `fx_billboard_draw` with that point's settings. */
void splitter_small_glows_draw(s32 moby)
{
    s32 i;
    vu0_v4 point;
    u8 joint_matrix[0x40];
    vu0_v4 offset;
    for (i = 0; i < 2; i++) {
        moby_point_position((u8 *)moby, splitter_small_glow_points[i], (u8 *)&point);
        moby_joint_matrix((void *)moby, splitter_small_glow_points[i], joint_matrix);
        vec4_transform(&offset, splitter_small_glow_offsets + i * 0x10, joint_matrix);
        vec_add_ab(&point, &point, &offset);
        fx_billboard_draw(&point, splitter_small_glow_colors[i], splitter_small_glow_scales[i], splitter_small_glow_pull_distances[i]);
    }
}
/* localdecomp:end func_L08_003A16C8 */
