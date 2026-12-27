#include "common.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

typedef struct {
    /* 0x00 */ f32 x, y, z, w;
} __attribute__((aligned(16))) V_3A7DE8;

/* localdecomp:start func_L30_003A98C8 */
extern s32 hero_moby[];
extern f32 crawler_coll_hit_point[];
extern s32 coll_line(V_3A7DE8 *, V_3A7DE8 *, s32, s32, s32);
/* Returns the z of the ground hit by a ray cast h units down from p, or p's own z when nothing
   is hit. */
f32 ground_l30_height_below(V_3A7DE8 *position, f32 depth) {
    V_3A7DE8 end;
    f32 z;
    end = *position;
    end.z = end.z - depth;
    z = position->z;
    if (coll_line(position, &end, 0, hero_moby[0], 0)) {
        z = crawler_coll_hit_point[2];
    }
    return z;
}
/* localdecomp:end func_L30_003A98C8 */

/* localdecomp:start func_L30_003A9928 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x12];
    s16 count;
    u8 pad14[0xC];
    s32 *list;
} VidcomicShapeGroup;
extern u8 *shape_group_table;
__asm__(".extern D_L30_001DF800, 4");
extern u8 *cuboid_table;
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 vec_length(void *);

/* Returns how deep a point is inside the cuboids of a shape group, from 0 (outside them all) to
   1 (at a center), using the larger of the local x and z offsets. */
f32 shape_group_depth_xz(s32 group_index, vu0_v4 *point) {
    VidcomicShapeGroup *group;
    u8 *cuboid;
    vu0_v4 offset;
    vu0_v4 local;
    f32 depth = 0.0f;
    f32 length;
    f32 value;
    s32 i;

    if (group_index != -1) {
        group = (VidcomicShapeGroup *)(shape_group_table + (group_index * 0x30 + 0x20));
        if (group != 0) {
            for (i = 0; i < group->count; i++) {
                if (group->list[i] != -1) {
                    cuboid = cuboid_table + (group->list[i] << 7);
                    if (cuboid != 0) {
                        vec_sub_ba(&offset, point, cuboid + 0x30);
                        vec_rotate_by_matrix(&local, &offset, cuboid + 0x40);
                        if (fabs_asm(local.x) > fabs_asm(local.z)) {
                            length = vec_length(&local);
                            value = length / sqrt_asm((local.z / local.x) * (local.z / local.x) + 1.0f);
                        } else if (fabs_asm(local.x) < fabs_asm(local.z)) {
                            length = vec_length(&local);
                            value = length / sqrt_asm((local.x / local.z) * (local.x / local.z) + 1.0f);
                        } else {
                            length = vec_length(&local);
                            value = length / sqrt_asm(2.0f);
                        }
                        value = 1.0f - value;
                        if (value < depth) {
                            value = depth;
                        }
                        depth = value;
                    }
                }
            }
        }
    }
    return depth;
}
/* localdecomp:end func_L30_003A9928 */

/* localdecomp:start func_L30_003A9B00 */
/* Returns target + span * (0.5 - fraction): the camera coordinate that puts the target at that
   fraction across a view of the given width. */
f32 vidcomic_camera_frame_axis(f32 target, f32 fraction, f32 span) {
    return span * -0.5f + span * (1.0f - fraction) + target;
}
/* localdecomp:end func_L30_003A9B00 */
