#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `challenge_opening_sparks` in
 * src/levels/03_starship_phoenix/gameplay/challenge_enemy_think.c. Constants changed from PAL to
 * NTSC-U: 0.4 -> 0.333333; 17 -> 20.
 */
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L03_003307E8 */
#include "vu0.h"
extern s32 rand_below_us(s32);
extern f32 rand_range_us(f32, f32);
extern f32 rand_angle_us(void);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern void particle_spawn_moving_ray(void *, void *, s32, f32, f32, f32, f32, s32, s32, s32, s32);

/* 0 or 1 at random */
static __inline__ s32 coin_00330EC8(void) {
    return rand_below_us(2);
}

/* 1 or -1: the sign sg, or a random one when sg is -1 */
static __inline__ s32 rsign_00330EC8(s32 sg) {
    s32 s;

    if (sg == -1 ? coin_00330EC8() : sg) {
        s = 1;
    } else {
        s = -1;
    }
    return s;
}

/* the axis ax, or a random one (x or y) when ax is -1 */
static __inline__ s32 pick_00330EC8(s32 ax) {
    s32 k;

    if (ax == -1) {
        k = coin_00330EC8();
    } else {
        k = ax;
    }
    return k;
}

/* a random length between lo and hi, with sign s */
static __inline__ f32 rand_len_00330EC8(f32 lo, f32 hi, s32 s) {
    f32 d = rand_range_us(lo, hi);

    return d * (f32)s;
}

/* Throws random sparks along the sections that have just opened: four per door section and eight
   for the ring, fewer in height as the effect ends. */
void challenge_opening_sparks_us(void *console) {
    struct Moby *a = console;
    ChallengeSparkVars *p = a->pvar;
    vu0_v4 v;
    f32 t;
    f32 y;
    f32 lo;
    f32 hi;
    s32 i;
    s32 j;
    s32 n;
    s32 ax;
    s32 sg;

#ifdef VERSION_KR
    y = 2.0f - p->unk_F8;
    y = y < 1.0f ? y : 1.0f;
#else
    t = 2.0f - p->unk_F8;
    if (1.0f < t) {
        y = 1.0f;
    } else {
        y = t;
    }
#endif
    for (i = 0; i < 5; i++) {
        n = 4;
        if (!((p->unk_F7 >> i) & 1)) continue;
        if (i == 4) {
            n = 8;
            lo = 0.0f;
            hi = 10.5f;
            ax = -1;
            sg = -1;
        } else {
            lo = 10.5f;
            hi = 22.83f;
            ax = i % 2;
            sg = 1 - i / 2;
        }
        for (j = 0; j < n; j++) {
            f32 *q;

            {
                s32 k = pick_00330EC8(ax);
                s32 s = rsign_00330EC8(sg);

                qzero(&v);
                q = &(&v.x)[k];
                *q = rand_len_00330EC8(lo, hi, s);
            }
            {
                vu0_v4 w;

                vec_add_ab(&w, &a->position, &v);
                {
                    vu0_v4 u;

                    {
                        f32 r = rand_angle_us();

                        dir_from_angles_us(&u, 0.333333343f, r, rand_range_us(1.0f, y) * 1.5707964f);
                    }
                    particle_spawn_moving_ray(&w, &u, 0x14, 0.08f, 2.0f, 1.5f, 1.0f, 0x80FF2020, 0x80404040, 10, 0);
                }
            }
        }
    }
}
/* localdecomp:end func_L03_003307E8 */
