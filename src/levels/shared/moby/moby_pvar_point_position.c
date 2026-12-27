#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L01_00450F00 */
extern void vec_rotate_by_matrix(void *, void *, void *);

/* Gives in vec the world position of the point stored of the moby's pvars. */
void moby_pvar_point_position(struct Moby *moby, vu0_v4 *vec) {
    vec_rotate_by_matrix(vec, (u8 *)moby->pvar + 0x20, moby->matrix);
    vec_add_ba(vec, vec, &moby->position);
}
/* localdecomp:end func_L01_00450F00 */

LINKER_REMNANT("asm/levels", func_L01_00450F50);
