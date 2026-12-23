#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L01_00450F00 */
extern void vec_rotate_by_matrix(void *, void *, void *);

/* Gives in vec the world position of the point stored at +0x20 of the moby's pvars. */
void moby_pvar_point_position(u8 *moby, vu0_v4 *vec) {
    vec_rotate_by_matrix(vec, *(u8 **)(moby + 0x68) + 0x20, moby + 0xC0);
    vec_add_ba(vec, vec, moby + 0x10);
}
/* localdecomp:end func_L01_00450F00 */

LINKER_REMNANT("asm/levels", func_L01_00450F50);
