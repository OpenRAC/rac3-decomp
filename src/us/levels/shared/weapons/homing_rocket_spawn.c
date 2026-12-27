#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "vu0.h"
#include "pvars/florana.h"

/* localdecomp:start func_L12_003D3430 */
extern s32 hero_ridden_vehicle_us[];
extern struct Moby *moby_spawn_us(s32, s32);
extern f32 vec_length_xy_us(void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 vec_length_us(void *);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_update_bounds_us(void *);

/* Spawns a class 0x1C17 moby with moby_spawn, sets its owner, position, rotation from the given
 * direction vector and its speed, picks a lifetime of 0x1A4 or 0xA0, starts state 1, updates its
 * bounds and returns it (null on failure). */
struct Moby *homing_rocket_spawn_us(u8 *a0, u8 *a1, u8 *a2, struct FloranaEnemyProjectileVars *a3, f32 f12) {
    struct Moby *m;
    struct HomingRocketVars *d;

    m = moby_spawn_us(0x1C17, 0x80);
    if (m != 0) {
        d = m->pvar;
        m->parent = a0;
        *(u8 * *)&d->target = a1;
        m->update_dist = 0xFF;
        m->draw_dist = 0x40;
        m->in_view = 1;
        m->scale = m->pclass->scale * 0.75f;
        *(vu0_q *)&m->position = *(vu0_q *)a2;
        m->rotation.y = -fast_atan2_us(vec_length_xy_us(a3), a3->from.z);
        m->rotation.z = fast_atan2_us(*(f32 *)a3, a3->from.y);
        mat3_from_euler_vu0_us(m->matrix, &m->rotation);
        *(vu0_q *)&d->unk_00 = *(vu0_q *)a3;
        d->unk_38 = vec_length_us(a3);
        d->damage = f12;
        if (hero_ridden_vehicle_us[0] != 0) {
            d->timer_24 = 0x1A4;
        } else {
            d->timer_24 = 0xA0;
        }
        d->unk_2C = 0;
        d->sound = -1;
        moby_set_state(m, 1, -1);
        moby_update_bounds_us(m);
    }
    return m;
}
/* localdecomp:end func_L12_003D3430 */
