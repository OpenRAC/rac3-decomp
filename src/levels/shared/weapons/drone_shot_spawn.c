#include "common.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "vu0.h"


/* localdecomp:start func_L19_003B8260 */
extern struct Moby *moby_spawn(s32, s32);
extern s32 frame_counter;
__asm__(".extern D_L19_001DF240, 16");

/* Spawns an enemy shot (class 0x1AEA) at pos with a velocity, a target, an owner and a homing
   kind, expiring 100 frames from now. The fifth argument is ignored. Returns the moby, or 0. */
struct Moby *drone_shot_spawn(s32 owner, void *pos, void *velocity, s32 target, s32 t0, s32 kind) {
    struct Moby *shot = moby_spawn(0x1AEA, 0x80);
    struct DroneShotVars *pvars;

    if (shot != 0) {
        shot->state = 0;
        shot->update_dist = 0xFF;
        pvars = shot->pvar;
        *(vu0_q *)&shot->position = *(vu0_q *)pos;
        *(vu0_q *)&pvars->unk_00 = *(vu0_q *)pos;
        *(vu0_q *)&pvars->unk_10 = *(vu0_q *)velocity;
        pvars->kind = kind;
        pvars->target = target;
        pvars->unk_24 = frame_counter + 0x64;
        pvars->owner = owner;
    }
    return shot;
}
/* localdecomp:end func_L19_003B8260 */
