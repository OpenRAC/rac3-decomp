#include "common.h"
#include "structs/tyhrranosis_path.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L09_003BD360.c, which this file was cut from */
extern u8 *D_L09_0021E640[];
extern PathSearchEntry D_L09_002A29E0[];

/* localdecomp:start func_L09_003BD560 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003BD560;
typedef struct { s32 count; s32 pad[3]; V4_003BD560 v[1]; } VList_003BD560;
extern V4_003BD560 D_001A4C60;
extern void func_L09_003BC450(u8 *, s32, s32, s32, s32);
extern s32 func_L06_004591F8(void *, void *, u8);
extern f32 func_0038CF38(void *, void *);
extern s32 func_L03_00449C30(void *, s32, s32, s32);

static __inline__ s32 nearest_003BD560(VList_003BD560 *l) {
    V4_003BD560 v = D_001A4C60;
    return func_L06_004591F8(&v, l, 0);
}

/* Sends the boss along the next leg of its stored route, replanning first if the hero has moved
   so that another path is now the right destination (mode 0: nearest to him, mode 1: farthest).
   Returns 1 only in mode 2 when the route is used up. */
s32 func_L09_003BD560(u8 *boss, s32 path_ids, s32 path_count, s32 links, s32 mode) {
    s32 *list = (s32 *)path_ids;

    if (mode == 0) {
        VList_003BD560 *path;
        s32 i;
        s32 best;
        f32 best_distance;
        f32 distance;
        best_distance = 1e11f;
        best = -1;
        for (i = 0; i < path_count; i++) {
            path = (VList_003BD560 *)D_L09_0021E640[list[i]];
            distance = func_0038CF38(&D_001A4C60, &path->v[nearest_003BD560(path)]);
            if (distance < best_distance) {
                best_distance = distance;
                best = i;
            }
        }
        if (D_L09_002A29E0[0].node != best) {
            func_L09_003BC450(boss, path_ids, path_count, links, mode);
            return 0;
        }
    } else if (mode == 1) {
        VList_003BD560 *path;
        s32 i;
        s32 j;
        s32 best;
        f32 best_distance;
        f32 distance;
        f32 farthest;
        best_distance = 0.0f;
        best = -1;
        for (i = 0; i < path_count; i++) {
            path = (VList_003BD560 *)D_L09_0021E640[list[i]];
            farthest = 0.0f;
            for (j = 0; j < path->count; j++) {
                distance = func_0038CF38(&D_001A4C60, &path->v[j]);
                if (farthest < distance) {
                    farthest = distance;
                }
            }
            if (best_distance < farthest) {
                best = i;
                best_distance = farthest;
            }
        }
        if (D_L09_002A29E0[0].node != best) {
            func_L09_003BC450(boss, path_ids, path_count, links, mode);
            return 0;
        }
    }
    {
        PathSearchEntry leg;
        s32 k;

        for (k = 0; k < 10; k++) {
            if (D_L09_002A29E0[k].node == -1) {
                if (k != 0) {
                    PathSearchEntry *prev = &D_L09_002A29E0[k - 1];
                    leg = *prev;
                    D_L09_002A29E0[k - 1].node = -1;
                    break;
                }
                if (mode == 2) {
                    return 1;
                }
                func_L09_003BC450(boss, path_ids, path_count, links, mode);
                return 0;
            }
        }
        func_L03_00449C30(boss, list[leg.node], leg.exit, leg.entry);
        return 0;
    }
}
/* localdecomp:end func_L09_003BD560 */
