#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00533600 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00533600;
typedef struct { u8 p0[0x10]; s32 x10; } ShotImpactMobyClass;
typedef struct {
    u8 p0[0x24]; ShotImpactMobyClass *x24;
    u8 p28[0x98 - 0x28]; s32 x98;
    u8 p9C[0xAA - 0x9C]; s16 hAA;
} ShotImpactSkippedMoby;
typedef struct { u8 p0[0x2548]; s32 x2548; } ShotImpactOwner;
typedef struct {
    u8 p0[0x28]; ShotImpactOwner *p28;
    u8 frames_to_impact; u8 recheck_timer; u8 p2E[2];
    V4_00533600 impact_point;
} ShotImpactPvars;
typedef struct { u8 p0[0x10]; V4_00533600 pos; u8 p20[0x68 - 0x20]; ShotImpactPvars *vars; } ShotImpactMoby;

extern ShotImpactSkippedMoby *coll_hit_moby __attribute__((section(".data")));
extern V4_00533600 coll_hit_point_mp;
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern void player_moby_lists_coll_on(s32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 vec_distance(void *, void *);
extern void player_moby_lists_coll_off(void);

/* Predicts where the projectile will hit, every 8 frames: casts a ray about 21 frames ahead,
   skipping up to 4 mobys of classes 0x107C and 0x107E, and stores the hit point and the frames
   left until impact. */
void vehicle_shot_predict_impact(ShotImpactMoby *moby) {
    ShotImpactPvars *pvars = moby->vars;
    ShotImpactSkippedMoby *skipped[4];
    V4_00533600 ray_end;
    ShotImpactSkippedMoby *hit_moby;
    f32 speed;
    s32 skipped_count = 0;
    s32 i;

    if (pvars->recheck_timer == 0) {
        speed = vec_length(pvars);
        vec_set_length(&ray_end, pvars, speed * 150.0f / 7.0f);
        vec_add_ab(&ray_end, &ray_end, &moby->pos);
        player_moby_lists_coll_on(pvars->p28->x2548);
    again:
        if (coll_line(&moby->pos, &ray_end, 2, 0, 0)) {
            if (skipped_count < 4 && (hit_moby = coll_hit_moby) != 0 && (hit_moby->hAA == 0x107C || hit_moby->hAA == 0x107E)) {
                skipped[skipped_count++] = hit_moby;
                hit_moby->x98 = 0;
                goto again;
            }
            {
                f32 distance = vec_distance(&moby->pos, &coll_hit_point_mp);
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
        skipped[i]->x98 = skipped[i]->x24->x10;
    }
}
/* localdecomp:end func_L39_00533600 */
