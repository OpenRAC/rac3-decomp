#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "structs/moby.h"


/* localdecomp:start func_L31_00349270 */
extern u8 *vidcomic_cuboid_array;
extern void cuboid_xz_bounds(u8 *, f32 *, f32 *, f32 *, f32 *);
extern f32 fast_cos(f32);
extern f32 rand_range(f32, f32);
extern f32 lerp(f32, f32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0xC0];
    /* 0xC0 */ s32 cuboid;
} VidcomicEnemyPatrolXVarsView;


/* Returns the x the enemy should patrol to next: a random point between it and the left or right
   side of its cuboid, chosen by which way it faces (its own x if it has no cuboid). */
f32 vidcomic_enemy_patrol_x(struct Moby *moby) {
    s32 cuboid = ((VidcomicEnemyPatrolXVarsView *)moby->pvar)->cuboid;
    f32 bounds[4];
    f32 edge_x;
    f32 t;

    if (cuboid == -1) {
        return moby->position.x;
    }
    cuboid_xz_bounds(vidcomic_cuboid_array + cuboid * 0x80, &bounds[0], &bounds[1], &bounds[2], &bounds[3]);
    if (fast_cos(moby->rotation.z) < 0.0f) {
        edge_x = bounds[0];
        t = rand_range(0.2f, 0.4f);
        return lerp(edge_x, moby->position.x, t);
    } else {
        edge_x = bounds[1];
        t = rand_range(0.6f, 0.8f);
        return lerp(moby->position.x, edge_x, t);
    }
}
/* localdecomp:end func_L31_00349270 */
