#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/network_types.h"
#include "structs/mp_hero.h"
#include "structs/moby.h"

/* localdecomp:start func_L39_0051D720 */
#include "vu0.h"
extern struct Moby *moby_spawn_us(s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 coll_line_us(vu0_v4 *, vu0_v4 *, s32, s32, s32);
extern s16 rand_int_mp_us(s32, s32);
extern void mp_morph_list_add(struct Moby *);
extern void moby_update_bounds_us(struct Moby *);
extern vu0_v4 coll_hit_point_mp_us[];
extern s32 net_time_us[];

/* Spawns a moby of class 0x1080 near the parent a0, copying its position and rotation, nudging it
 * by a1's vectors and a line check, setting random timers and a time-based speed from a2, and
 * returns it. */
struct Moby *mp_morph_creature_spawn_us(struct Moby *a0, struct MpHero *a1, s32 a2) {
    struct Moby *o = moby_spawn_us(0x1080, 0xA0);
    MorphCreatureSpawnVars *p;
    vu0_v4 tmp;
    f32 t;

    if (o != 0) {
        o->update_dist = 0x7F;
        o->draw_dist = 0x7F;
        o->in_view = 1;
        p = o->pvar;
        o->position = a0->position;
        o->rotation = a0->rotation;
        o->rotation.x = 0.0f;
        o->rotation.y = 0.0f;
        if (a1->magnet_mode != 0) {
            vec_set_length_us(&o->position, &a1->matrix_z, 1.5f);
            vec_add_ab(&o->position, &o->position, &a1->position);
        }
        tmp = o->position;
        tmp.z += 1.0f;
        if (coll_line_us(&tmp, &o->position, 2, 0, 0)) {
            vec_set_length_us(&tmp, &coll_hit_point_mp_us[2], 0.005f);
            vec_add_ab(&o->position, &coll_hit_point_mp_us[0], &tmp);
        }
        o->state = 0;
        p->unk_76 = 0;
        p->unk_74 = rand_int_mp_us(120, 300);
        p->unk_90 = 600;
        p->unk_94 = 30;
        p->unk_7C = 0;
        p->unk_98 = 0;
        p->player_index = a1->player_index;
        o->state = 3;
        mp_morph_list_add(o);
        o->collision = o->pclass->collision;
        p->unk_88 = 1.0f;
        t = (f32)(a2 - net_time_us[0]) / 1000.0f;
        if (t < 0.0f) {
            t = 0.017f;
        }
        p->unk_80 = t * 60.0f;
        moby_update_bounds_us(o);
    }
    return o;
}
/* localdecomp:end func_L39_0051D720 */
