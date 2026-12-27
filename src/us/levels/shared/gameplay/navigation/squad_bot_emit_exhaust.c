#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L40_003ED570 */
extern s32 D_001DB6A8_sda;
__asm__(".extern D_001DB6A8_sda, 4");
extern u8 D_001DB6B0_sda[8];
__asm__(".extern D_001DB6B0_sda, 8");
extern f32 rand_range_mp_us(f32, f32);
extern void moby_point_position_us(void *, s32, void *);
extern s32 rand_below_mp_us(s32);
extern void particle_spawn_jet_mp_us(void *, void *, void *, void *, s32);

/* While the moby is active, spawns a particle at one of its points (moby_point_position) with a
 * small downward velocity, using one of three pattern entries chosen at random. */
void squad_bot_emit_exhaust_us(struct Moby *a0) {
    f32 v0[4] __attribute__((aligned(16)));
    f32 v10[4] __attribute__((aligned(16)));
    f32 v20[4] __attribute__((aligned(16)));

    if (a0->in_view != 0) {
        *(vu0_q *)v20 = 0;
        v20[2] = -(rand_range_mp_us(1.0f, 2.0f) * 0.0166666675f);
        *(vu0_q *)v10 = *(vu0_q *)v20;
        moby_point_position_us(a0, D_001DB6A8_sda, v0);
        particle_spawn_jet_mp_us(a0, v0, v10, D_001DB6B0_sda + (rand_below_mp_us(3) << 4), 1);
    }
}
/* localdecomp:end func_L40_003ED570 */
