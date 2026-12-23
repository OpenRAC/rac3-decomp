#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
} VidcomicArcPath;
typedef struct {
    u8 pad[0x68];
    VidcomicArcPath *w68;
} VidcomicArcPathMoby;

/* localdecomp:start func_L31_00349270 */
extern u8 *vidcomic_cuboid_array;
extern void cuboid_xz_bounds(u8 *, f32 *, f32 *, f32 *, f32 *);
extern f32 fast_cos(f32);
extern f32 rand_range(f32, f32);
extern f32 lerp(f32, f32, f32);

/* Returns the x the enemy should patrol to next: a random point between it and the left or right
   side of its cuboid, chosen by which way it faces (its own x if it has no cuboid). */
f32 vidcomic_enemy_patrol_x(u8 *moby) {
    s32 cuboid = *(s32 *)(*(u8 **)(moby + 0x68) + 0xC0);
    f32 bounds[4];
    f32 edge_x;
    f32 t;

    if (cuboid == -1) {
        return *(f32 *)(moby + 0x10);
    }
    cuboid_xz_bounds(vidcomic_cuboid_array + cuboid * 0x80, &bounds[0], &bounds[1], &bounds[2], &bounds[3]);
    if (fast_cos(*(f32 *)(moby + 0xF8)) < 0.0f) {
        edge_x = bounds[0];
        t = rand_range(0.2f, 0.4f);
        return lerp(edge_x, *(f32 *)(moby + 0x10), t);
    } else {
        edge_x = bounds[1];
        t = rand_range(0.6f, 0.8f);
        return lerp(*(f32 *)(moby + 0x10), edge_x, t);
    }
}
/* localdecomp:end func_L31_00349270 */
