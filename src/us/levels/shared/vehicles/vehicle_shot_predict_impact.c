#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/vehicles_types.h"

/* localdecomp:start func_L39_00532F88 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ u8 unk_00[0x28];
    /* 0x28 */ ShotImpactOwner *unk_28;
    /* 0x2C */ u8 frames_to_impact;
    /* 0x2D */ u8 timer;
    /* 0x2E */ u8 unk_2E[2];
    /* 0x30 */ vu0_v4 impact_point;
} ShotImpactPvars;

extern struct Moby *coll_hit_moby_mp_us __attribute__((section(".data")));
extern vu0_v4 coll_hit_point_mp_us;
extern f32 vec_length_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern void player_moby_lists_coll_on(s32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern f32 vec_distance_us(void *, void *);
extern void player_moby_lists_coll_off(void);

/* Predicts where the projectile will hit, every 8 frames: casts a ray about 21 frames ahead,
   skipping up to 4 mobys of classes 0x107C and 0x107E, and stores the hit point and the frames
   left until impact. */
void vehicle_shot_predict_impact_us(struct Moby *m) {
    ShotImpactPvars *v = m->pvar;
    struct Moby *list[4];
    vu0_v4 t;
    struct Moby *o;
    f32 len;
    s32 n = 0;
    s32 i;

    if (v->timer == 0) {
        len = vec_length_us(v);
        vec_set_length_us(&t, v, len * 180.0f * 0.125f);
        vec_add_ab(&t, &t, &m->position);
        player_moby_lists_coll_on(v->unk_28->team);
    again:
        if (coll_line_us(&m->position, &t, 2, 0, 0)) {
            if (n < 4 && (o = coll_hit_moby_mp_us) != 0 && (o->oclass == 0x107C || o->oclass == 0x107E)) {
                list[n++] = o;
                o->collision = 0;
                goto again;
            }
            {
                f32 d = vec_distance_us(&m->position, &coll_hit_point_mp_us);
                v->impact_point = coll_hit_point_mp_us;
                v->frames_to_impact = d / len;
            }
        }
        player_moby_lists_coll_off();
        v->timer = 8;
    } else {
        v->timer--;
    }
    for (i = 0; i < n; i++) {
        list[i]->collision = ((ShotImpactMobyClass *)list[i]->pclass)->collision;
    }
}
/* localdecomp:end func_L39_00532F88 */
