#include "common.h"
#include "names/us/levels/level_34.h"
#include "pvars/vidcomic_3.h"
#include "structs/moby.h"

#include "vu0.h"

/* localdecomp:start func_L34_0034E7E0 */

/*
 * Saves the moby's position into its state block, zeroes two state fields and sets the moby's yaw
 * to -pi/2.
 */
void vidcomic_flying_bomber_init_us(struct Moby *a0) {
    struct VidcomicFlyingBomberVars *p = a0->pvar;
    p->position = a0->position;
    p->timer = 0;
    p->timeout = 0;
    a0->rotation.z = -1.57079637050628662109375f;
}
/* localdecomp:end func_L34_0034E7E0 */
