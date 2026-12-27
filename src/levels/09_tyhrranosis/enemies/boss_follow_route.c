#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "structs/tyhrranosis_path.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"


/* declared by functions of L09_003BD360.c, which this file was cut from */
extern u8 *map_path_table[];
extern struct BossRouteLegs boss_route_legs[];

/* localdecomp:start func_L09_003BD560 */
typedef struct {
    /* 0x00 */ s32 count;
    /* 0x04 */ s32 pad[3];
    /* 0x10 */ vu0_v4 v[1];
} BossRoutePath;
extern vu0_v4 hero_position;
extern void boss_plan_route(u8 *, s32, s32, s32, s32);
extern s32 path_nearest_point(void *, void *, u8);
extern f32 vec_distance_xy(void *, void *);
extern s32 map_path_start_by_index(void *, s32, s32, s32);

static __inline__ s32 nearest_003BD560(BossRoutePath *l) {
    vu0_v4 v = hero_position;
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
        if (boss_route_legs[0].list_index != best) {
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
        if (boss_route_legs[0].list_index != best) {
            boss_plan_route(boss, path_ids, path_count, links, mode);
            return 0;
        }
    }
    {
        struct BossRouteLegs leg;
        s32 k;

        for (k = 0; k < 10; k++) {
            if (boss_route_legs[k].list_index == -1) {
                if (k != 0) {
                    struct BossRouteLegs *prev = &boss_route_legs[k - 1];
                    leg = *prev;
                    boss_route_legs[k - 1].list_index = -1;
                    break;
                }
                if (mode == 2) {
                    return 1;
                }
                boss_plan_route(boss, path_ids, path_count, links, mode);
                return 0;
            }
        }
        map_path_start_by_index(boss, list[leg.list_index], leg.exit, leg.entry);
        return 0;
    }
}
/* localdecomp:end func_L09_003BD560 */
