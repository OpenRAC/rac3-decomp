#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_00451700 */
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4;
extern void func_003C5060(s32, Vec4 *, Vec4 *, s32);
extern f32 func_0038D160(f32, f32);
/* Returns the yaw of a direction as seen in the moby's frame. */
f32 func_L01_00451700(s32 moby, Vec4 *direction, s32 player) {
    Vec4 local;
    local = *direction;
    func_003C5060(moby, &local, &local, player);
    return func_0038D160(local.v[0], local.v[1]);
}
/* localdecomp:end func_L01_00451700 */

/* localdecomp:start func_L01_00451738 */
/* func_L01_00451738: from the staged near miss. Retail's abs.s comes after the ld $ra, where
   __builtin_fabsf put it before; include/vu0.h's fabs_asm, the game's fabs, is scheduled as
   retail's. */
extern f32 func_L01_00451700_00451738(s32, void *, s32);

/* Returns the size of the yaw between the moby's facing and a direction, ignoring the side. */
f32 func_L01_00451738(s32 moby, Vec4 *direction, s32 player) {
    Vec4 local;
    f32 yaw;

    local = *direction;
    yaw = func_L01_00451700_00451738(moby, &local, player);
    return fabs_asm(yaw);
}
/* localdecomp:end func_L01_00451738 */

LINKER_REMNANT("asm/levels", func_L01_00451760);

/* localdecomp:start func_L01_00451768 */
extern u8 *D_L01_001DFF00;
extern f32 D_L01_001DFEC0;
extern f32 D_L01_001DFEF0;
extern s32 D_L01_001D6D00;
extern s32 D_L01_001F3F40[];

/* Returns the height stored in the level's 256 by 256 height map under a point: 0 when there is
   no map, 1023 outside it, in an empty cell or when the map is not current. */
f32 func_L01_00451768(Vec4 *point) {
    Vec4 t;
    Vec4 cell_pos;
    u8 *map;
    s32 cell;

    t = *point;
    map = D_L01_001DFF00;
    if (map == 0) {
        return 0.0f;
    }
    vec_sub_ab(&cell_pos, &t, &D_L01_001DFEC0);
    cell_pos.v[0] = cell_pos.v[0] / D_L01_001DFEF0;
    cell_pos.v[1] = cell_pos.v[1] / (&D_L01_001DFEF0)[1];
    if (cell_pos.v[0] < 0.0f || cell_pos.v[0] > 256.0f || cell_pos.v[1] < 0.0f || cell_pos.v[1] > 256.0f
        || D_L01_001D6D00 != D_L01_001F3F40[0]) {
        return 1023.0f;
    }
    cell = map[((s32)cell_pos.v[1] << 8) + (s32)cell_pos.v[0]];
    if (cell == 0xFF) {
        return 1023.0f;
    }
    return (f32)cell * (&D_L01_001DFEF0)[2] + (&D_L01_001DFEC0)[2];
}
/* localdecomp:end func_L01_00451768 */
