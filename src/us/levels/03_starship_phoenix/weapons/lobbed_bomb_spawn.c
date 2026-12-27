#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L03_0039C408 */
#include "vu0.h"
extern s32 D_001DE3E0_sda;
__asm__(".extern D_001DE3E0_sda, 4");
extern s32 D_001DE3E8_sda;
__asm__(".extern D_001DE3E8_sda, 4");
extern LobbedBombMoby *moby_spawn_us(s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 ballistic_launch_vz(f32 *a, f32 *b, f32 *out, f32 d, f32 e);
extern f32 rand_range_us(f32, f32);
extern void moby_update_bounds_us(void *);

/* Spawns a projectile moby (class 0x1960) from one point towards another: computes the flat
 * direction scaled by speed and a launch z, stores it with random rotations, links an optional
 * parent, and updates bounds. Returns the moby or 0. */
LobbedBombMoby *lobbed_bomb_spawn_us(vu0_v4 *from, vu0_v4 *to, u8 *parent, s32 a3, s32 a4, f32 speed, f32 f) {
    LobbedBombMoby *m = moby_spawn_us(0x1960, 0x80);
    LobbedBombSpawnLobbedBombVars *v;
    vu0_v4 dir;
    if (m != 0) {
        m->unk_30 = 0xFF;
        m->unk_32 = 0x1FF;
        v = m->pvars;
        m->unk_31 = 1;
        m->unk_20 = 1;
        if (parent != 0) {
            m->unk_B8 = parent;
            parent[0xBC] = 0;
            v->unk_24 = 0;
        }
        vec_sub_ba(&dir, to, from);
        dir.z = 0.0f;
        vec_set_length_us(&dir, &dir, speed);
        dir.z = ballistic_launch_vz(&from->x, &to->x, 0, speed, -0.0027222224f);
        m->pos = *from;
        *(vu0_q *)&v->dir = *(vu0_q *)&dir;
        v->unk_10 = D_001DE3E0_sda;
        v->unk_20 = f;
        v->damage_flags = a3;
        v->damage = a4;
        v->unk_14 = D_001DE3E8_sda;
        m->unk_F0 = rand_range_us(-3.1415927f, 3.1415927f);
        m->unk_F4 = rand_range_us(-3.1415927f, 3.1415927f);
        m->unk_F8 = rand_range_us(-3.1415927f, 3.1415927f);
        m->unk_FC = 0;
        m->unk_34 |= 0x10;
        moby_update_bounds_us(m);
    }
    return m;
}
/* localdecomp:end func_L03_0039C408 */
