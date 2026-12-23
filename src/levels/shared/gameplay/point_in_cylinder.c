#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L01_0044BFC8 */
extern u8 *cylinder_table_veldin;
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 vec_length_xy(void *);
/* Returns 1 if the point is inside the level's cylinder volume number idx; a negative index
   gives 0. */
s32 point_in_cylinder(u8 *point, s32 index) {
    vu0_v4 offset;
    vu0_v4 local;
    u8 *cylinder;
    if (index < 0)
        return 0;
    cylinder = cylinder_table_veldin + index * 128;
    vec_sub_ab(&offset, point, cylinder + 48);
    offset.w = 0;
    vec_rotate_by_matrix(&local, &offset, cylinder + 64);
    if (vec_length_xy(&local) < 1.0f && local.z >= -1.0f && local.z <= 1.0f)
        return 1;
    return 0;
}
/* localdecomp:end func_L01_0044BFC8 */

/* localdecomp:start func_L01_0044C078 */
extern u8 *sphere_table_veldin;
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 vec_length(void *);
/* Returns 1 if the point is inside the level's sphere volume number idx; a negative index gives
   0. */
s32 point_in_sphere(u8 *point, s32 index) {
    vu0_v4 offset;
    vu0_v4 local;
    u8 *sphere;
    if (index >= 0) {
        sphere = sphere_table_veldin + index * 128;
        vec_sub_ab(&offset, point, sphere + 48);
        offset.w = 0;
        vec_rotate_by_matrix(&local, &offset, sphere + 64);
        if (vec_length(&local) < 1.0f)
            return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0044C078 */

LINKER_REMNANT("asm/levels", func_L01_0044C0F8);

/* localdecomp:start func_L01_0044C108 */
typedef struct {
    s32 cur;
    u8 pad4[8];
    s32 count;
} LevelChunkState;

extern LevelChunkState level_chunk_current;
extern u8 level_chunk_planes_veldin[][16];
extern s32 point_in_front_of_plane(s32, void *, void *);

/* Returns 1 if the level chunk containing the point is the current one; a point in no chunk box
   counts as chunk 0. */
s32 level_chunk_is_current_at(s32 point)
{
    s32 i;
    s32 chunk = 0;

    for (i = level_chunk_current.count - 1; i >= 0; i--) {
        if (point_in_front_of_plane(point, level_chunk_planes_veldin[i], level_chunk_planes_veldin[i + 2])) {
            chunk = i + 1;
            break;
        }
    }
    return chunk == level_chunk_current.cur;
}
/* localdecomp:end func_L01_0044C108 */

LINKER_REMNANT("asm/levels", func_L01_0044C198);

/* localdecomp:start func_L01_0044C1B8 */
extern f32 angle_add(f32, f32);

/* Adds three angles to the three angles in angles, wrapping each. */
void angles_add(f32 *angles, f32 *deltas) {
    angles[2] = angle_add(angles[2], deltas[2]);
    angles[1] = angle_add(angles[1], deltas[1]);
    angles[0] = angle_add(angles[0], deltas[0]);
}
/* localdecomp:end func_L01_0044C1B8 */

LINKER_REMNANT("asm/levels", func_L01_0044C218);
