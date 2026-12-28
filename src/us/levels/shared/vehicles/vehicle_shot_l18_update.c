#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_18.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/globals_vehicles.h"
#include "structs/vehicles_types.h"
#include "structs/moby.h"

/* localdecomp:start func_L18_00322C10 */
extern struct Hero hero_us;
extern struct CollisionResult collision_result_l18_us;
extern struct Moby *moby_spawn_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern void moby_update_bounds_us(void *);
extern s32 moby_play_sound_us(s32, s32, void *);
extern s32 vehicle_shot_l18_coll_line(s32, void *, void *, s32, void *, s32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern void vec_reflect(void *, void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vehicle_shot_l18_explode(u8 *, void *, void *, f32, f32);
extern void moby_remove_us(void *);

/* Spawns the spiral shot (class 0x15A5) at position at, aimed at to, with random spin rates and
   phases. If something already stands between the hero and the muzzle it explodes at once and 0
   is returned; otherwise returns the moby. */
VehicleShotMoby *vehicle_shot_l18_spawn_us(u8 *owner, vu0_v4 *at, vu0_v4 *to, s32 a3, s32 t0, f32 f12, f32 f13, f32 f14, f32 f15) {
    struct Moby *m;
    VehicleShotVars *p;
    vu0_v4 v;
    vu0_v4 dir;
    vu0_v4 vel;
    struct CollisionResult *t;

    m = moby_spawn_us(0x15A5, 0x80);
    if (m == 0) {
        return 0;
    }
    m->update_dist = 0xFF;
    m->rotation.z = f12;
    m->rotation.y = f13;
    m->draw_dist = 0xFF;
    m->in_view = 1;
    m->state = 0;
    m->scale = ((VehicleShotClass *)m->pclass)->unk_24 * 0.25f;
    p = m->pvar;
    p->owner = owner;
    p->extra_word2 = t0;
    m->position = *at;
    p->unk_20 = *at;
    p->unk_10 = *to;
    p->unk_50 = rand_range_us(-0.0064466665f, 0.0064466665f);
    p->unk_54 = rand_range_us(-(4.0902f / 255.0f), (4.0902f / 255.0f));
    p->length = f14;
    p->unk_5C = f15;
    p->unk_3C = 0;
    p->unk_40 = 0;
    p->unk_44 = 0;
    p->unk_48 = rand_range_us(-0.785398f, 0.785398f);
    p->unk_4C = rand_range_us(-0.785398f, 0.785398f);
    p->extra_word = a3;
    p->unk_34 = 0xFA;
    moby_update_bounds_us(m);
    moby_play_sound_us(0, 0, m);
    v = ((struct Moby *)hero_us.body_moby)->position;
    v.z = at->z;
    if (vehicle_shot_l18_coll_line(-1, &v, at, 0, p->owner, 0) != 0) {
        t = &collision_result_l18_us;
        if (t->hit == 0 || (t->hit != hero_us.body_moby && (struct Moby *)t->hit != (struct Moby *)p->owner)) {
            m->position = t->pos;
            dir_from_angles_us(&dir, p->length, m->rotation.z, -m->rotation.y);
            vec_reflect(&vel, &dir, &t->nrm);
            vec_set_length_us(&vel, &vel, 0.033333335f);
            vehicle_shot_l18_explode((u8 *)m, &vel, 0, 0.0f, 0.0f);
            moby_remove_us(m);
            return 0;
        }
    }
    return m;
}
/* localdecomp:end func_L18_00322C10 */
