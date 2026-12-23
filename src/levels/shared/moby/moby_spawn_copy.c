#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L05_003DC4D8 */
typedef struct { u8 p0[0x31]; u8 b31; u8 p32[0x36]; void *w68; } JetEmitterMoby;
extern s32 timer_tick(void *);
extern void jet_emitter_spray(JetEmitterMoby *);

/* Update for a particle emitter: ticks the timer at the start of its pvars and, once it has run
   out and the byte at +0x31 is set (probably when drawn), emits two jets of particles, which
   restarts the timer. */
void jet_emitter_update(JetEmitterMoby *moby) {
    if (timer_tick(moby->w68) && moby->b31) {
        jet_emitter_spray(moby);
    }
}
/* localdecomp:end func_L05_003DC4D8 */

/* localdecomp:start func_L05_003DC520 */
typedef int u128_t __attribute__((mode(TI)));

extern u8 *moby_spawn(s32, s32);
extern void moby_update_bounds(u8 *);

/* Spawns a moby of the given class in place of another, copying its relative scale, position,
   rotation and the 8 bytes at +0x38. Returns the new moby, or 0. */
u8 *moby_spawn_copy(u8 *source, s32 oclass)
{
    u8 *copy = moby_spawn(oclass, 128);

    if (copy != 0) {
        *(u16 *)(copy + 50) = 255;
        copy[49] = 1;
        *(f32 *)(copy + 44) *= *(f32 *)(source + 44) / *(f32 *)(*(u8 **)(source + 36) + 36);
        *(u128_t *)(copy + 16) = *(u128_t *)(source + 16);
        *(u128_t *)(copy + 240) = *(u128_t *)(source + 240);
        *(long *)(copy + 56) = *(long *)(source + 56);
        *(u16 *)(copy + 52) = 0;
        moby_update_bounds(copy);
        return copy;
    }
    return 0;
}
/* localdecomp:end func_L05_003DC520 */
