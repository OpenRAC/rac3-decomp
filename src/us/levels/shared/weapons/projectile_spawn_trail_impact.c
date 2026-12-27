#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/weapons_types.h"

/* NTSC-U version of `projectile_spawn_trail_impact`: lifetime 240 frames where PAL has 200. */
/* localdecomp:start func_L01_003039E8 */
extern struct Moby *moby_spawn_us(s32, s32);
extern f32 fast_atan2_us(f32, f32);
extern f32 vec_length_xy_us(void *);
extern s32 particle_spawn_moby_strip(void *, s32, s32, s32, f32, f32);
extern void moby_update_bounds_us(struct Moby *);


/* Spawns a shot (class 0x3A6) at pos with velocity dir, aimed along it, fired by parent and
   carrying damage; it lives 240 frames. Returns the moby, or 0. */
struct Moby *projectile_spawn_trail_impact_us(struct Moby *parent, f32 *dir, vu0_q *pos, f32 scale) {
    struct Moby *p;
    struct ProjectileSpawnTrailImpactVars *s;
    f32 a;

    p = moby_spawn_us(0x3A6, 0x80);
    if (p != 0) {
        p->update_dist = 0xFF;
        p->draw_dist = 0xFF;
        p->in_view = 1;
        p->state = 0;
        s = p->pvar;
        p->light = *(u64 *)&parent->light;
        *(vu0_q *)&p->position = *pos;
        *(vu0_q *)&s->unk_00 = *(vu0_q *)dir;
        s->unk_38 = 0xF0;
        s->parent = parent;
        s->damage = scale;
        p->rotation.z = fast_atan2_us(dir[0], dir[1]);
        a = fast_atan2_us(vec_length_xy_us(dir), dir[2]);
        p->rotation.y = -a;
        s->child = particle_spawn_moby_strip(p, -1, 0xF0208080, 0x60, 0.1f, 0.01f);
        moby_update_bounds_us(p);
        p->mode_flags |= 1;
        p->in_view = 0;
    }
    return p;
}
/* localdecomp:end func_L01_003039E8 */
