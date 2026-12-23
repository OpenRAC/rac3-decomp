#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L02_00428520 */
#include "vu0.h"
extern void vec_rotate_by_matrix(char *, char *, char *);
extern void vec_scale(void *, void *, float);

/* Turns a point in the moby's frame into a world point: rotates (x, y, z) by its matrix, scales
   by its scale (+0x2C) and adds its position. */
void moby_scaled_point_world(char *moby, char *out, float x, float y, float z) {
    *(float *)(out + 4) = y;
    *(float *)(out + 8) = z;
    *(float *)(out + 0) = x;
    vec_rotate_by_matrix(out, out, moby + 0xC0);
    vec_scale(out, out, *(float *)(moby + 0x2C));
    vec_add_ba(out, out, moby + 0x10);
}
/* localdecomp:end func_L02_00428520 */
