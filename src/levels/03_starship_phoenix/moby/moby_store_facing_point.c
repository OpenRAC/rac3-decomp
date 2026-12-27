#include "common.h"
#include "names/levels/level_03.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L03_003B1198 */
typedef struct {
    /* 0x00 */ char pad[0x10];
    /* 0x10 */ vu0_q v;
} FacingPointPvars;
/* Copies the vector 'b' into the moby's pvars. */
void moby_store_facing_point(struct Moby *moby, vu0_q *point) {
    ((FacingPointPvars *)moby->pvar)->v = *point;
}
/* localdecomp:end func_L03_003B1198 */
