#include "common.h"

/* localdecomp:start func_L05_003DC4D8 */
typedef struct { u8 p0[0x31]; u8 b31; u8 p32[0x36]; void *w68; } M_3D9760;
extern s32 func_0038CAD0(void *);
extern void func_L05_003DC320(M_3D9760 *);

/* Update for a particle emitter: ticks the timer at the start of its pvars and, once it has run
   out and the byte at +0x31 is set (probably when drawn), emits two jets of particles, which
   restarts the timer. */
void func_L05_003DC4D8(M_3D9760 *moby) {
    if (func_0038CAD0(moby->w68) && moby->b31) {
        func_L05_003DC320(moby);
    }
}
/* localdecomp:end func_L05_003DC4D8 */

/* localdecomp:start func_L05_003DC520 */
typedef int u128_t __attribute__((mode(TI)));

extern u8 *func_003C24B0(s32, s32);
extern void func_003C7C38(u8 *);

/* Spawns a moby of the given class in place of another, copying its relative scale, position,
   rotation and the 8 bytes at +0x38. Returns the new moby, or 0. */
u8 *func_L05_003DC520(u8 *source, s32 oclass)
{
    u8 *copy = func_003C24B0(oclass, 128);

    if (copy != 0) {
        *(u16 *)(copy + 50) = 255;
        copy[49] = 1;
        *(f32 *)(copy + 44) *= *(f32 *)(source + 44) / *(f32 *)(*(u8 **)(source + 36) + 36);
        *(u128_t *)(copy + 16) = *(u128_t *)(source + 16);
        *(u128_t *)(copy + 240) = *(u128_t *)(source + 240);
        *(long *)(copy + 56) = *(long *)(source + 56);
        *(u16 *)(copy + 52) = 0;
        func_003C7C38(copy);
        return copy;
    }
    return 0;
}
/* localdecomp:end func_L05_003DC520 */
