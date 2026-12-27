#include "common.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/shared_gameplay_records.h"

/* localdecomp:start func_L31_003A5888 */
extern s32 vidcomic_spawner_frame_counter;
extern void cuboid_xz_bounds(s32 a0, f32 *a1, f32 *a2, f32 *a3, f32 *t0);
/* Returns 1 if the moby is more than r outside its cuboid in x or z, but never during the
   level's first six frames. */
s32 vidcomic_enemy_left_area(struct Moby *moby, f32 margin) {
    f32 bounds[4];
    cuboid_xz_bounds(((struct VidcomicEnemyLeftAreaVars2 *)moby->pvar)->cuboid, &bounds[0], &bounds[1], &bounds[2], &bounds[3]);
    if (bounds[1] + margin < moby->position.x || moby->position.x < bounds[0] - margin
        || bounds[3] + margin < moby->position.z || moby->position.z < bounds[2] - margin) {
        if (vidcomic_spawner_frame_counter >= 6) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L31_003A5888 */

/* localdecomp:start func_L31_003A5948 */
/* Clears the pvar word. */
void vidcomic_enemy_reset_turn_rate(struct Moby *moby) {
    ((struct VidcomicEnemyLeftAreaVars2 *)moby->pvar)->unk_1C4 = 0;
}
/* localdecomp:end func_L31_003A5948 */
