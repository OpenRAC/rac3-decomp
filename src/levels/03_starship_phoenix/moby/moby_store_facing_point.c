#include "common.h"
#include "names/levels/level_03.h"

/* localdecomp:start func_L03_003B1198 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct { char pad[0x10]; u128_t v; } FacingPointPvars;
typedef struct { char pad[0x68]; FacingPointPvars *p; } FacingPointMoby;
/* Copies the vector 'b' into the moby's pvars at +0x10. */
void moby_store_facing_point(FacingPointMoby *moby, u128_t *point) {
    moby->p->v = *point;
}
/* localdecomp:end func_L03_003B1198 */
