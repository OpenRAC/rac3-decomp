#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/moby/moby_relative_yaw.h"
#include "vu0.h"

/* localdecomp:start func_L01_00451700 */
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4;
extern void vec_to_moby_space(s32, Vec4 *, Vec4 *, s32);
extern f32 fast_atan2(f32, f32);
/* Returns the yaw of a direction as seen in the moby's frame. */
f32 moby_relative_yaw(s32 moby, Vec4 *direction, s32 player) {
    Vec4 local;
    local = *direction;
    vec_to_moby_space(moby, &local, &local, player);
    return fast_atan2(local.v[0], local.v[1]);
}
/* localdecomp:end func_L01_00451700 */

/* localdecomp:start func_L01_00451738 */
/* `moby_relative_yaw_abs`: from the staged near miss. Retail's abs.s comes after the ld $ra, where
   __builtin_fabsf put it before; include/vu0.h's fabs_asm, the game's fabs, is scheduled as
   retail's. */
extern f32 moby_relative_yaw_00451738(s32, void *, s32);

/* Returns the size of the yaw between the moby's facing and a direction, ignoring the side. */
f32 moby_relative_yaw_abs(s32 moby, Vec4 *direction, s32 player) {
    Vec4 local;
    f32 yaw;

    local = *direction;
    yaw = moby_relative_yaw_00451738(moby, &local, player);
    return fabs_asm(yaw);
}
/* localdecomp:end func_L01_00451738 */

LINKER_REMNANT("asm/levels", func_L01_00451760);

/* localdecomp:start func_L01_00451768 */
extern u8 *height_map_cells;
extern f32 height_map_origin;
extern f32 height_map_cell_size;
extern s32 height_map_chunk;
extern s32 level_chunk_current[];

/* Returns the height stored in the level's 256 by 256 height map under a point: 0 when there is
   no map, 1023 outside it, in an empty cell or when the map is not current. */
f32 height_map_at(Vec4 *point) {
    Vec4 t;
    Vec4 cell_pos;
    u8 *map;
    s32 cell;

    t = *point;
    map = height_map_cells;
    if (map == 0) {
        return 0.0f;
    }
    vec_sub_ab(&cell_pos, &t, &height_map_origin);
    cell_pos.v[0] = cell_pos.v[0] / height_map_cell_size;
    cell_pos.v[1] = cell_pos.v[1] / (&height_map_cell_size)[1];
    if (cell_pos.v[0] < 0.0f || cell_pos.v[0] > 256.0f || cell_pos.v[1] < 0.0f || cell_pos.v[1] > 256.0f
        || height_map_chunk != level_chunk_current[0]) {
        return 1023.0f;
    }
    cell = map[((s32)cell_pos.v[1] << 8) + (s32)cell_pos.v[0]];
    if (cell == 0xFF) {
        return 1023.0f;
    }
    return (f32)cell * (&height_map_cell_size)[2] + (&height_map_origin)[2];
}
/* localdecomp:end func_L01_00451768 */
