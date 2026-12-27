#include "common.h"
#include "names/levels/data_13.h"
#include "names/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"
#include "structs/shared_enemies_records.h"


/* localdecomp:start func_L13_003AF0E8 */
extern u8 *shape_group_table;
extern u8 *cuboid_table;
extern f32 vec_distance_squared(void *, void *);
extern f32 dist2_xy(u8 *, u8 *);

/* Picks a spot from area idx: the listed cuboid that scores highest for distance from the target
   minus half the distance from the moby. The one at pvars +0x3B8 is skipped if there are others.
   A non-zero flag measures in 3D, else only across. */
u8 *tyhrranoid_pick_spot(struct Moby *moby, s32 area_index, u8 flag) {
    struct TyhrranoidPickSpotVars *pvars = moby->pvar;
    struct TyhrranoidPickSpotArea *area = shape_group_table + (area_index * 0x30 + 0x20);
    s32 count = area->count;
    f32 best_score = -100000000.0f;
    u8 *best_cuboid = 0;
    s32 i;

    for (i = 0; i < count; i++) {
        u8 *cuboid = cuboid_table + ((area->unk_20)[i] << 7);
        f32 target_distance, own_distance, score;

        if (cuboid == pvars->unk_3B8 && count >= 2) {
            continue;
        }
        if (flag) {
            target_distance = vec_distance_squared(cuboid + 0x30, &pvars->target_info.position);
            own_distance = vec_distance_squared(cuboid + 0x30, &moby->position);
        } else {
            target_distance = dist2_xy(cuboid + 0x30, &pvars->target_info.position);
            own_distance = dist2_xy(cuboid + 0x30, &moby->position);
        }
        score = target_distance - own_distance * 0.5f;
        if (best_score < score) {
            best_cuboid = cuboid;
            best_score = score;
        }
    }
    return best_cuboid;
}
/* localdecomp:end func_L13_003AF0E8 */
