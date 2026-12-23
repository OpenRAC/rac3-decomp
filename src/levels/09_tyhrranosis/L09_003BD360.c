#include "common.h"
#include "structs/tyhrranosis_path.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L09_003BD360 */
extern u8 *D_L09_0021E640[];
__asm__(".extern D_L09_0021E640, 16");

/* Returns the x plus y distance, truncated, between point a1 of path a0 and the goal's target
   point: the search's heuristic. */
s32 func_L09_003BD360(s32 path, s32 point, s8 *goal, s32 *path_ids) {
    u8 *from;
    u8 *to;
    f32 distance;
    from = D_L09_0021E640[path_ids[path]] + (point << 4);
    to = D_L09_0021E640[path_ids[goal[2]]] + (goal[3] << 4);
    distance = fabs_asm(*(f32 *)(from + 0x10) - *(f32 *)(to + 0x10));
    distance = distance + fabs_asm(*(f32 *)(from + 0x14) - *(f32 *)(to + 0x14));
    return (s32)distance;
}
/* localdecomp:end func_L09_003BD360 */

/* localdecomp:start func_L09_003BD3E8 */
extern PathSearchEntry D_L09_002A29E0[];

/* Writes the found route to D_L09_002A29E0 by following parent links back from the goal's entry,
   so the goal leg comes first. The last argument is unused. */
void func_L09_003BD3E8(PathSearchEntry *goal, PathSearchEntry *open, PathSearchEntry *closed, s32 *nodes) {
    PathSearchEntry current;
    s32 i;
    s32 j;

    for (i = 0; i < 10; i++) {
        if (open[i].node == goal->entry && open[i].exit == goal->exit) {
            current = open[i];
            break;
        }
    }
    for (j = 0; j < 10; j++) {
        if (current.entry == -1 && current.parent.index != -1) {
            break;
        }
        D_L09_002A29E0[j] = current;
        if (current.parent.index == -1) {
            break;
        }
        for (i = 0; i < 10; i++) {
            if (open[i].id.index == current.parent.index) {
                current = open[i];
                break;
            }
            if (closed[i].id.index == current.parent.index) {
                current = closed[i];
                break;
            }
        }
    }
}
/* localdecomp:end func_L09_003BD3E8 */
