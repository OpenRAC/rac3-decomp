#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L02_00428520 */
#include "vu0.h"
extern void vec_rotate_by_matrix(char *, char *, char *);
extern void vec_scale(void *, void *, float);

/*
 * Turns a point in the moby's frame into a world point: rotates (x, y, z) by its matrix, scales by
 * its scale and adds its position.
 */
void moby_scaled_point_world(struct Moby *moby, struct Moby *out, float x, float y, float z) {
    out->bsphere.y = y;
    out->bsphere.z = z;
    out->bsphere.x = x;
    vec_rotate_by_matrix(out, out, moby->matrix);
    vec_scale(out, out, moby->scale);
    vec_add_ba(out, out, &moby->position);
}
/* localdecomp:end func_L02_00428520 */
