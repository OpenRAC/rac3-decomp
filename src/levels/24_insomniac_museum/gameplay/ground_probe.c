#include "common.h"
#include "names/levels/data_24.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct { s32 pad[6]; s32 f18; s32 f1C; } L24Flags;

/* localdecomp:start func_L24_0042C1C8 */
extern L24Flags collision_result;
extern s32 coll_line(void *a, void *b, s32 c, void *d, s32 e);

/* Probes for ground with a vertical line from a height above the point to a depth below it (not
   below z 0). Returns the line test's result, but 0 if the surface value hit is negative, or,
   when the third argument is set, if a moby was hit. */
s32 ground_probe(void *point, void *skip_moby, s32 reject_mobys, f32 above, f32 below) {
    f32 top[4] __attribute__((aligned(16)));
    f32 bottom[4] __attribute__((aligned(16)));
    s32 hit;
    *(u128_t *)top = *(u128_t *)point;
    top[2] += above;
    *(u128_t *)bottom = *(u128_t *)point;
    bottom[2] -= below;
    if (bottom[2] < 0.0f)
        bottom[2] = 0.0f;
    hit = coll_line(top, bottom, 0x22, skip_moby, 0);
    if (collision_result.f1C <= -1)
        hit = 0;
    if (reject_mobys != 0 && collision_result.f18 != 0)
        hit = 0;
    return hit;
}
/* localdecomp:end func_L24_0042C1C8 */
