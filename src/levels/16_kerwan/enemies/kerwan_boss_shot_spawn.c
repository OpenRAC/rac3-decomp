#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"
#include "pvars/kerwan.h"
#include "structs/kerwan_records.h"
#include "structs/moby.h"
#include "vu0.h"


/* localdecomp:start func_L16_003E8580 */
extern float kerwan_boss_shot_scale;
__asm__(".extern D_001DF618, 4");
extern struct Moby *moby_spawn(s32, s32);
extern void moby_follow_parent(struct Moby *, struct KerwanBossShotOwner *);
extern float rand_angle(void);

/* Spawns the boss's shot (class 0x1D29) at a start point, facing as its owner does, and records
   the target, drift and two tuning values; returns it, or 0 if it could not spawn. */
struct Moby *kerwan_boss_shot_spawn(struct KerwanBossShotOwner *owner, char *start, char *target, char *drift, float f12, float f13) {
    struct Moby *shot = moby_spawn(0x1D29, 0x80);
    struct KerwanBossShotVars *pvars;

    if (shot != 0) {
        shot->update_dist = 0xFF;
        shot->draw_dist = 0xFF;
        shot->in_view = 1;
        shot->parent = owner;
        pvars = shot->pvar;
        shot->light = owner->light;
        moby_follow_parent(shot, owner);
        shot->scale = shot->scale * kerwan_boss_shot_scale;
        shot->matrix[0] = owner->unk_C0;
        shot->matrix[1] = owner->unk_D0;
        shot->matrix[2] = owner->unk_E0;
        *(vu0_q *)&shot->position = *(vu0_q *)start;
        pvars->owner = owner;
        pvars->unk_28 = f12;
        pvars->damage = f13;
        pvars->counter = 0;
        *(vu0_q *)&pvars->unk_10 = *(vu0_q *)drift;
        *(vu0_q *)&pvars->unk_00 = *(vu0_q *)target;
        pvars->angle = rand_angle();
    }
    return shot;
}
/* localdecomp:end func_L16_003E8580 */
