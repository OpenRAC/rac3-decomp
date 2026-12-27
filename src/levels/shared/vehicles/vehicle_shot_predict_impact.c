#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/vehicles_types.h"

/* localdecomp:start func_L39_00533600 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ u8 unk_00[0x28];
    /* 0x28 */ ShotImpactOwner *unk_28;
    /* 0x2C */ u8 frames_to_impact;
    /* 0x2D */ u8 recheck_timer;
    /* 0x2E */ u8 unk_2E[2];
    /* 0x30 */ vu0_v4 impact_point;
} ShotImpactPvars;

extern struct Moby *coll_hit_moby __attribute__((section(".data")));
extern vu0_v4 coll_hit_point_mp;
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern void player_moby_lists_coll_on(s32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 vec_distance(void *, void *);
extern void player_moby_lists_coll_off(void);

/* Predicts where the projectile will hit, every 8 frames: casts a ray about 21 frames ahead,
   skipping up to 4 mobys of classes 0x107C and 0x107E, and stores the hit point and the frames
   left until impact. */
void vehicle_shot_predict_impact(struct Moby *moby) {
    ShotImpactPvars *pvars = moby->pvar;
    struct Moby *skipped[4];
    vu0_v4 ray_end;
    struct Moby *hit_moby;
    f32 speed;
    s32 skipped_count = 0;
    s32 i;

    if (pvars->recheck_timer == 0) {
        speed = vec_length(pvars);
        vec_set_length(&ray_end, pvars, speed * 150.0f / 7.0f);
        vec_add_ab(&ray_end, &ray_end, &moby->position);
        player_moby_lists_coll_on(pvars->unk_28->team);
    again:
        if (coll_line(&moby->position, &ray_end, 2, 0, 0)) {
            if (skipped_count < 4 && (hit_moby = coll_hit_moby) != 0 && (hit_moby->oclass == 0x107C || hit_moby->oclass == 0x107E)) {
                skipped[skipped_count++] = hit_moby;
                hit_moby->collision = 0;
                goto again;
            }
            {
                f32 distance = vec_distance(&moby->position, &coll_hit_point_mp);
                pvars->impact_point = coll_hit_point_mp;
                pvars->frames_to_impact = distance / speed;
            }
        }
        player_moby_lists_coll_off();
        pvars->recheck_timer = 7;
    } else {
        pvars->recheck_timer--;
    }
    for (i = 0; i < skipped_count; i++) {
        skipped[i]->collision = ((ShotImpactMobyClass *)skipped[i]->pclass)->collision;
    }
}
/* localdecomp:end func_L39_00533600 */
