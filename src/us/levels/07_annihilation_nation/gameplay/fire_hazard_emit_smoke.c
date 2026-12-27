#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/* NTSC-U timing counterpart of `fire_hazard_emit_smoke`. */
/* localdecomp:start func_L07_003A5720 */
extern f32 D_L07_001DEF50;
extern void random_vector_xy(void *, f32);
extern f32 rand_range_us(f32, f32);
extern void particle_spawn_darkening_smoke_us(void *, void *, s32, f32);

/* Puffs smoke, at random, from each of the hazard's nine points. */
void fire_hazard_emit_smoke_us(struct Moby *moby) {
    u8 *p = moby->pvar + 0xA0;
    f32 v[4];
    f32 t = 0.95f;
    s32 i;

    for (i = 8; i >= 0; i--) {
        if (D_L07_001DEF50 < t) {
            random_vector_xy(v, 0.0025000002f);
            v[2] = rand_range_us(0.004166667f, 0.016666668f);
            particle_spawn_darkening_smoke_us(p, v, 0x44, rand_range_us(0.05f, 0.1f));
        }
        p += 0x10;
    }
}
/* localdecomp:end func_L07_003A5720 */
