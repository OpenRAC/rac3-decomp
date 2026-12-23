#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_00489900 */
extern s16 **tie_groups[];
extern u8 *tie_instances[];
extern f32 vec_distance(void *, void *);

/* tie_nearest_in_group: finds the tie of a group that is nearest the moby: the group (table `tie_groups`) is a list of tie ids ending at a negative entry; each tie's matrix (64 bytes in `tie_instances`, position at +0x30) is measured in 3D.
 * @param moby the moby
 * @param group the group index, or -1
 * @return the tie id, or -1 */
s32 tie_nearest_in_group(u8 *moby, s32 group) {
    s32 nearest_id = -1;
    f32 best;
    s16 *p;
    u8 *tie_matrix;
    f32 dist;

    if (group != -1) {
        best = 9999.0f;
        p = tie_groups[0][group];
        while (p != 0) {
            if (p[-1] < 0 && p != tie_groups[0][group]) {
                break;
            }
            tie_matrix = tie_instances[0] + ((*(u16 *)p & 0x7FFF) << 6);
            if (tie_matrix == 0) {
                break;
            }
            dist = vec_distance(tie_matrix + 0x30, moby + 0x10);
            if (dist < best) {
                best = dist;
                nearest_id = *(u16 *)p & 0x7FFF;
            }
            p++;
        }
    }
    return nearest_id;
}
/* localdecomp:end func_L40_00489900 */
