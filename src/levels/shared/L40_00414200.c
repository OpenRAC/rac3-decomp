#include "common.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct { s32 w0; s32 w4; } S_414200;

/* localdecomp:start func_L40_00414200 */
extern u8 *D_L40_0024845C;
extern u8 *D_L40_00248500[];

/* moby_link_position_get: gets the position a linked moby points at: the point-table row w0 (D_L40_00248500, 128 bytes a row, +0x30) when w4 is -1, else the position of the moby with that index (w4); its z is raised to at least the moby's own z.
 * @param moby the linking moby
 * @param position out: where it points */
void func_L40_00414200(u8 *moby, u128_t *position) {
    S_414200 *link_vars = *(S_414200 **)(moby + 0x68);
    if (link_vars->w4 == -1) {
        *position = *(u128_t *)(D_L40_00248500[0] + link_vars->w0 * 128 + 0x30);
    } else {
        *position = *(u128_t *)(D_L40_0024845C + link_vars->w4 * 256 + 0x10);
    }
    if (((f32 *)position)[2] < *(f32 *)(moby + 0x18)) {
        ((f32 *)position)[2] = *(f32 *)(moby + 0x18);
    }
}
/* localdecomp:end func_L40_00414200 */
