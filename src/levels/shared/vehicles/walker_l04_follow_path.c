#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"
#include "structs/shared_gameplay_records.h"

/* localdecomp:start func_L04_0046CFE0 */
extern struct WalkerRecord *moby_get_walker(void *);
extern s32 walker_set_path(void *, void *, s32, s32);
extern s32 walker_frame_move_to(void *, void *);
extern f32 vec_distance_xy(void *, void *);

/* Walks the moby along a path one node at a time toward its goal node, moving the node index by
   one when close enough. Returns 1 once the goal node is reached, otherwise 0. */
s32 walker_l04_follow_path(struct Moby *moby, u8 *path) {
    struct WalkerRecord *walker;
    f32 distance;
    f32 reach_radius;
    f32 distance2;
    s32 node;
    s32 goal_node;
    if (moby->oclass == 0x1BDC) {
        walker = moby_get_walker(moby);
        if (walker == 0) {
            return 0;
        }
        if (path != walker->path) {
            walker_set_path(moby, path, -1, 0);
        }
        walker_frame_move_to(moby, path + ((s16)walker->path_point * 16 + 0x10));
        if (walker->flags & 0x400) {
            distance = vec_distance_xy(&moby->position, path + ((s16)walker->path_point * 16 + 0x10));
        } else {
            distance = vec_distance_xy(&moby->position, path + ((s16)walker->path_point * 16 + 0x10));
        }
        reach_radius = (walker->flags & 0x400) ? 0.5f : 0.85f;
        if (distance <= reach_radius) {
            goal_node = walker->path_end_point;
            node = (s16)walker->path_point;
            if (goal_node == node) {
                return 1;
            }
            if (goal_node < node) {
                walker->path_point = walker->path_point - 1;
            } else {
                walker->path_point = walker->path_point + 1;
            }
        }
        return 0;
    } else {
        walker = moby_get_walker(moby);
        if (walker == 0) {
            return 0;
        }
        if (path != walker->path) {
            walker_set_path(moby, path, -1, 0);
        }
        walker_frame_move_to(moby, path + (walker->path_end_point * 16 + 0x10));
        if (walker->flags & 0x400) {
            distance2 = vec_distance_xy(&moby->position, path + (walker->path_end_point * 16 + 0x10));
        } else {
            distance2 = vec_distance_xy(&moby->position, path + (walker->path_end_point * 16 + 0x10));
        }
        if (distance2 <= 0.5f) {
            goal_node = walker->path_end_point;
            node = (s16)walker->path_point;
            if (goal_node == node) {
                return 1;
            }
            if (goal_node < node) {
                walker->path_point = walker->path_point - 1;
            } else {
                walker->path_point = walker->path_point + 1;
            }
        }
        return 0;
    }
}
/* localdecomp:end func_L04_0046CFE0 */
