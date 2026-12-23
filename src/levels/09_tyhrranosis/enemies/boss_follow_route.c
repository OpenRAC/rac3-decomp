#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "structs/tyhrranosis_path.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L09_003BD360.c, which this file was cut from */
extern u8 *map_path_table[];
extern PathSearchEntry boss_route_legs[];

/* localdecomp:start func_L09_003BD560 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003BD560;
typedef struct { s32 count; s32 pad[3]; V4_003BD560 v[1]; } BossRoutePath;
extern V4_003BD560 hero_position;
extern void boss_plan_route(u8 *, s32, s32, s32, s32);
extern s32 path_nearest_point(void *, void *, u8);
extern f32 vec_distance_xy(void *, void *);
extern s32 map_path_start_by_index(void *, s32, s32, s32);

static __inline__ s32 nearest_003BD560(BossRoutePath *l) {
    V4_003BD560 v = hero_position;
    return path_nearest_point(&v, l, 0);
}

/* Sends the boss along the next leg of its stored route, replanning first if the hero has moved
   so that another path is now the right destination (mode 0: nearest to him, mode 1: farthest).
   Returns 1 only in mode 2 when the route is used up. */
s32 boss_follow_route(u8 *boss, s32 path_ids, s32 path_count, s32 links, s32 mode) {
    s32 *list = (s32 *)path_ids;

    if (mode == 0) {
        BossRoutePath *path;
        s32 i;
        s32 best;
        f32 best_distance;
        f32 distance;
        best_distance = 1e11f;
        best = -1;
        for (i = 0; i < path_count; i++) {
            path = (BossRoutePath *)map_path_table[list[i]];
            distance = vec_distance_xy(&hero_position, &path->v[nearest_003BD560(path)]);
            if (distance < best_distance) {
                best_distance = distance;
                best = i;
            }
        }
        if (boss_route_legs[0].node != best) {
            boss_plan_route(boss, path_ids, path_count, links, mode);
            return 0;
        }
    } else if (mode == 1) {
        BossRoutePath *path;
        s32 i;
        s32 j;
        s32 best;
        f32 best_distance;
        f32 distance;
        f32 farthest;
        best_distance = 0.0f;
        best = -1;
        for (i = 0; i < path_count; i++) {
            path = (BossRoutePath *)map_path_table[list[i]];
            farthest = 0.0f;
            for (j = 0; j < path->count; j++) {
                distance = vec_distance_xy(&hero_position, &path->v[j]);
                if (farthest < distance) {
                    farthest = distance;
                }
            }
            if (best_distance < farthest) {
                best = i;
                best_distance = farthest;
            }
        }
        if (boss_route_legs[0].node != best) {
            boss_plan_route(boss, path_ids, path_count, links, mode);
            return 0;
        }
    }
    {
        PathSearchEntry leg;
        s32 k;

        for (k = 0; k < 10; k++) {
            if (boss_route_legs[k].node == -1) {
                if (k != 0) {
                    PathSearchEntry *prev = &boss_route_legs[k - 1];
                    leg = *prev;
                    boss_route_legs[k - 1].node = -1;
                    break;
                }
                if (mode == 2) {
                    return 1;
                }
                boss_plan_route(boss, path_ids, path_count, links, mode);
                return 0;
            }
        }
        map_path_start_by_index(boss, list[leg.node], leg.exit, leg.entry);
        return 0;
    }
}
/* localdecomp:end func_L09_003BD560 */
