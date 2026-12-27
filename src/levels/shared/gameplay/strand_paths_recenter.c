#include "common.h"
#include "names/levels/data_19.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L19_00336100 */
#include "vu0.h"


typedef struct {
    u8 unk_00[0x28];
    s32 path[4];
    s32 count;
    u8 unk_3C[0xA4];
    vu0_v4 offset;
} StrandObstaclePathVars;

extern struct MapPathTable *map_path_table[];
extern void path_centroid(void *, void *, s32);

/* Moves each of the obstacle's four paths so that its center sits at the offset stored in pvars. */
void strand_paths_recenter(struct Moby *moby) {
    StrandObstaclePathVars *pvars = moby->pvar;
    vu0_v4 center;
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        struct MapPathTable *path = map_path_table[pvars->path[i]];
        if (path != 0) {
            path_centroid(&center, path, pvars->count);
            for (j = 0; j < pvars->count; j++) {
                vec_sub_ab(&path->pts[j], &path->pts[j], &center);
                vec_add_ab(&path->pts[j], &path->pts[j], &pvars->offset);
            }
        }
    }
}
/* localdecomp:end func_L19_00336100 */
