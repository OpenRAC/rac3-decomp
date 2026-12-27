#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "structs/moby.h"

/* localdecomp:start func_L20_003F43D0 */
#include "vu0.h"

extern s32 final_boss_coll_hit_normal[];
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);

typedef struct {
    u8 pad0[0xC];
    f32 ground_z;
    vu0_v4 pts[8];
    u8 pad90[8];
    f32 unk_98;
} EruptionPatchInitVars;

/* Prepares the eruption patch: the first time the ground is found below, it stores the ground
   normal and height, then picks eight random points around the moby at that height, three within
   half the radius and five between half and full radius. */
void eruption_patch_init(struct Moby *moby)
{
    EruptionPatchInitVars *pvars;
    vu0_v4 offset;
    s32 i;
    f32 half_radius;
    f32 ground_z;
    f32 distance;
    f32 angle;

    pvars = moby->pvar;
    ground_z = raycast_down_height_front(&moby->position, 0, 0, 3.0f);
    if (pvars->ground_z == 0.0f && ground_z != 0.0f) {
        vec_set_length(pvars, final_boss_coll_hit_normal, 1.0f);
        pvars->ground_z = ground_z;
    }
    half_radius = pvars->unk_98 * 0.5f;
    for (i = 0; i < 8; i++) {
        qzero(&offset);
        if (i < 3)
            distance = rand_range(0.0f, half_radius);
        else
            distance = rand_range(half_radius, pvars->unk_98);
        angle = rand_angle();
        offset.x = fast_cos(angle) * distance;
        offset.y = fast_sin(angle) * distance;
        vec_add_ba(&pvars->pts[i], &offset, &moby->position);
        pvars->pts[i].w = distance;
        pvars->pts[i].z = ground_z;
    }
}
/* localdecomp:end func_L20_003F43D0 */
