#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/hero_types.h"

typedef unsigned long u64l;


void func_L01_004E0160(JointSpringBytes *);
extern struct Hero hero_us;
/* localdecomp:start func_L01_004E1A78 */
extern f32 angle_add_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
extern void particle_spawn_spinning_puff(f32 *, f32 *, f32 *, f32, f32);

/* Counts up a per-hero counter and, once past the limit, emits two particles (one at each side,
 * angle +/- 45 degrees) with random size, then resets the counter to 0 or a random value. */
void hero_water_wake_us(char *self, int arg1)
{
    f32 v[4] __attribute__((aligned(16)));
    f32 w[4] __attribute__((aligned(16)));
    f32 f;
    f32 r;
    f32 g;
    int n;
    int i;

    n = (*(HeroWake *)&(*(struct Hero *)&hero_us)).counter + 1;
    (*(HeroWake *)&(*(struct Hero *)&hero_us)).counter = n;
    if (arg1 < (s16)n) {
        for (i = 0; i < 2; i++) {
            if (i == 0)
                f = angle_add_us(hero_us.rot.z, 0.785398006f);
            else
                f = angle_sub_us(hero_us.rot.z, 0.785398006f);
            v[0] = fast_cos_us(f) * 0.0100000007f;
            v[1] = fast_sin_us(f) * 0.0100000007f;
            w[0] = hero_us.pos.x + v[0] * 18.0f;
            w[1] = hero_us.pos.y + v[1] * 18.0f;
            w[2] = hero_us.water_height;
            v[2] = 0.0f;
            v[0] = v[0] - fast_cos_us(hero_us.rot.z) * 0.0250000022f;
            v[1] = v[1] - fast_sin_us(hero_us.rot.z) * 0.0250000022f;
            r = rand_range_us(0.4f, 0.5f);
            g = i == 0 ? 2.0f : -2.0f;
            particle_spawn_spinning_puff(w, v, &hero_us.water_height, r, g);
            (*(HeroWake *)&(*(struct Hero *)&hero_us)).counter = self == 0 ? 0 : rand_below_us((int)self);
        }
    }
}
/* localdecomp:end func_L01_004E1A78 */
