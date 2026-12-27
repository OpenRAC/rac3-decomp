#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/enemy.h"

/*
 * NTSC-U version of `weapon_arc_start` in src/levels/shared/render/lock_on_draw_sprites_pal.c.
 * Constants changed from PAL to NTSC-U: 12 -> 15.
 */
#include "vu0.h"
#include "structs/moby.h"
extern u8 arc_weapon_muzzle_position_us;
extern void weapon_arc_start_us(void *, struct Moby *, s32);

/* localdecomp:start func_L01_0033D248 */
#include "vu0.h"

typedef struct {
    f32 a[4];
    f32 b[4];
    vu0_v4 start;
    vu0_v4 pos;
    f32 ang0[3];
    f32 tgt0[3];
    f32 scale0[3];
    f32 ang1[3];
    f32 tgt1[3];
    f32 scale1[3];
    s32 life;
    void *key;
    void *parent;
    s32 timer;
    s32 duration;
    s32 started;
} WeaponArc;

extern WeaponArc D_L01_00278C40_0033D248[];
extern f32 rand_range_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 *moby_damage_record_us(void *);
extern void moby_gravity_up(void *, void *, s32);
extern void vec_scale_us(void *, void *, f32);

/* Starts an energy arc in the first of three free slots, from the weapon (key) to the target
   (parent), reaching it after the given number of frames. Orbit angles, spin speeds and radii are
   random; the end point is the target's position, raised when it has a damage record. */
void weapon_arc_start_us(void *key, struct Moby *parent, s32 time) {
    s32 i;
    vu0_v4 v;
    WeaponArc *list = D_L01_00278C40_0033D248;

    for (i = 0; i < 3; i++) {
        WeaponArc *e = &list[i];
        struct DamageRecord *m;
        vu0_v4 *zero = (vu0_v4 *)&arc_weapon_muzzle_position_us;

        if (e->key != 0) {
            continue;
        }
        e->key = key;
        e->start = *zero;
        e->ang0[0] = rand_range_us(-3.1415927f, 3.1415927f);
        e->ang0[1] = rand_range_us(-3.1415927f, 3.1415927f);
        e->ang0[2] = rand_range_us(-3.1415927f, 3.1415927f);
        e->ang1[0] = rand_range_us(-3.1415927f, 3.1415927f);
        e->ang1[1] = rand_range_us(-3.1415927f, 3.1415927f);
        e->ang1[2] = rand_range_us(-3.1415927f, 3.1415927f);
        e->tgt0[0] = rand_range_signed_us(0.001f, 0.005f);
        e->tgt0[1] = rand_range_signed_us(0.001f, 0.005f);
        e->tgt0[2] = rand_range_signed_us(0.001f, 0.005f);
        e->tgt1[0] = rand_range_signed_us(0.001f, 0.005f);
        e->tgt1[1] = rand_range_signed_us(0.001f, 0.005f);
        e->tgt1[2] = rand_range_signed_us(0.001f, 0.005f);
        e->scale0[0] = rand_range_us(3.25f, 4.75f) * 0.5f;
        e->scale0[1] = rand_range_us(3.25f, 4.75f) * 0.5f;
        e->scale0[2] = rand_range_us(3.25f, 4.75f) * 0.5f;
        e->scale1[0] = rand_range_us(3.25f, 4.75f) * 0.5f;
        e->scale1[1] = rand_range_us(3.25f, 4.75f) * 0.5f;
        e->scale1[2] = rand_range_us(3.25f, 4.75f) * 0.5f;
        e->timer = time;
        qzero(e->a);
        e->duration = time;
        qzero(e->b);
        e->life = 0xF;
        e->parent = parent;
        e->started = 0;
        m = moby_damage_record_us(parent);
        if (m != 0) {
            moby_gravity_up(parent, &v, 1);
            vec_scale_us(&v, &v, m->aim_height);
            __asm__("lqc2 $vf2, %2\n\tlqc2 $vf1, %1\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                    : "=m"(e->pos) : "m"(v), "m"(parent->position) : "vf1", "vf2");
        } else {
            e->pos = parent->position;
        }
        return;
    }
}
/* localdecomp:end func_L01_0033D248 */
