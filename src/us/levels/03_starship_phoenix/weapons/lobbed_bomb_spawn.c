#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "structs/weapons_types.h"
#include "structs/moby.h"

/* localdecomp:start func_L03_0039C408 */
#include "vu0.h"
extern s32 D_001DE3E0_sda;
__asm__(".extern D_001DE3E0_sda, 4");
extern s32 D_001DE3E8_sda;
__asm__(".extern D_001DE3E8_sda, 4");
extern struct Moby *moby_spawn_us(s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 ballistic_launch_vz(f32 *a, f32 *b, f32 *out, f32 d, f32 e);
extern f32 rand_range_us(f32, f32);
extern void moby_update_bounds_us(void *);

/* Spawns a projectile moby (class 0x1960) from one point towards another: computes the flat
 * direction scaled by speed and a launch z, stores it with random rotations, links an optional
 * parent, and updates bounds. Returns the moby or 0. */
LobbedBombMoby *lobbed_bomb_spawn_us(vu0_v4 *from, vu0_v4 *to, struct Moby *parent, s32 a3, s32 a4, f32 speed, f32 f) {
    struct Moby *m = moby_spawn_us(0x1960, 0x80);
    LobbedBombSpawnLobbedBombVars *v;
    vu0_v4 dir;
    if (m != 0) {
        m->update_dist = 0xFF;
        m->draw_dist = 0x1FF;
        v = m->pvar;
        m->in_view = 1;
        m->state = 1;
        if (parent != 0) {
            m->parent = parent;
            parent->class_byte = 0;
            v->unk_24 = 0;
        }
        vec_sub_ba(&dir, to, from);
        dir.z = 0.0f;
        vec_set_length_us(&dir, &dir, speed);
        dir.z = ballistic_launch_vz(&from->x, &to->x, 0, speed, -0.0027222224f);
        m->position = *from;
        *(vu0_q *)&v->dir = *(vu0_q *)&dir;
        v->unk_10 = D_001DE3E0_sda;
        v->unk_20 = f;
        v->damage_flags = a3;
        v->damage = a4;
        v->unk_14 = D_001DE3E8_sda;
        m->rotation.x = rand_range_us(-3.1415927f, 3.1415927f);
        m->rotation.y = rand_range_us(-3.1415927f, 3.1415927f);
        m->rotation.z = rand_range_us(-3.1415927f, 3.1415927f);
        *(s32 *)&m->rotation.w = 0;
        m->mode_flags |= 0x10;
        moby_update_bounds_us(m);
    }
    return m;
}
/* localdecomp:end func_L03_0039C408 */
