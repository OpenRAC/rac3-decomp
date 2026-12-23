#include "common.h"
#include "names/levels/data_19.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L19_00336100 */
#include "vu0.h"

typedef struct {
    s32 n;
    s32 pad[3];
    vu0_v4 pt[1];
} StrandPath;

typedef struct {
    u8 p0[0x28];
    s32 path[4];
    s32 count;
    u8 p3C[0xA4];
    vu0_v4 offset;
} StrandObstaclePathVars;

extern StrandPath *map_path_table[];
extern void path_centroid(void *, void *, s32);

/* Moves each of the obstacle's four paths so that its center sits at the offset stored in pvars. */
void strand_paths_recenter(u8 *moby) {
    StrandObstaclePathVars *pvars = *(StrandObstaclePathVars **)(moby + 0x68);
    vu0_v4 center;
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        StrandPath *path = map_path_table[pvars->path[i]];
        if (path != 0) {
            path_centroid(&center, path, pvars->count);
            for (j = 0; j < pvars->count; j++) {
                vec_sub_ab(&path->pt[j], &path->pt[j], &center);
                vec_add_ab(&path->pt[j], &path->pt[j], &pvars->offset);
            }
        }
    }
}
/* localdecomp:end func_L19_00336100 */
