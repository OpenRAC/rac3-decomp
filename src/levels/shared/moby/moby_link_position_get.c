#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct { s32 w0; s32 w4; } MobyLinkVars;

/* localdecomp:start func_L40_00414200 */
extern u8 *moby_array;
extern u8 *level_cuboids_l40[];

/* moby_link_position_get: gets the position a linked moby points at: the point-table row w0 (`level_cuboids_l40`, 128 bytes a row, +0x30) when w4 is -1, else the position of the moby with that index (w4); its z is raised to at least the moby's own z.
 * @param moby the linking moby
 * @param position out: where it points */
void moby_link_position_get(u8 *moby, u128_t *position) {
    MobyLinkVars *link_vars = *(MobyLinkVars **)(moby + 0x68);
    if (link_vars->w4 == -1) {
        *position = *(u128_t *)(level_cuboids_l40[0] + link_vars->w0 * 128 + 0x30);
    } else {
        *position = *(u128_t *)(moby_array + link_vars->w4 * 256 + 0x10);
    }
    if (((f32 *)position)[2] < *(f32 *)(moby + 0x18)) {
        ((f32 *)position)[2] = *(f32 *)(moby + 0x18);
    }
}
/* localdecomp:end func_L40_00414200 */
