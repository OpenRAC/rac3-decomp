#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"


/* localdecomp:start func_L30_003B92B0 */
extern s32 vidcomic_projectile_life;
extern struct Moby *moby_spawn(s32, s32);
/* Spawns the projectile moby (class 0x1F01) at a position with a velocity and a life of
   `vidcomic_projectile_life` frames. Returns it, or 0. */
struct Moby *vidcomic_projectile_spawn(vu0_q *position, vu0_q *velocity) {
    struct Moby *moby = moby_spawn(7937, 128);
    if (moby != 0) {
        struct VidcomicProjectileVars *pvars = moby->pvar;
        moby->update_dist = 255;
        *(vu0_q *)&pvars->joint = *velocity;
        *(vu0_q *)&moby->position = *position;
        pvars->unk_10 = vidcomic_projectile_life;
    }
    return moby;
}
/* localdecomp:end func_L30_003B92B0 */
