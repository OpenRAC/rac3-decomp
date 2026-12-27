#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_11.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"

/* localdecomp:start func_L11_00433210 */
extern struct WalkerRecord *moby_get_walker(void *);
extern s32 walker_set_path(void *, void *, s32, s32);
extern s32 walker_gravity_move_to(void *, void *);
extern f32 vec_distance(void *, void *);

/* Moves the moby's walker along a path of 16-byte points, stepping to the next point once within
   0.5 units of the current one. Returns 1 when it has reached the end point, else 0. */
s32 walker_l11_follow_path(struct Moby *moby, u8 *path)
{
    struct WalkerRecord *walker;
    f32 distance;

    walker = moby_get_walker(moby);
    if (walker == 0) {
        return 0;
    }
    if (path != walker->path) {
        walker_set_path(moby, path, -1, 0);
    }
    walker_gravity_move_to(moby, path + (walker->path_point * 16 + 0x10));
    if (walker->flags & 0x400) {
        distance = vec_distance(&moby->position, path + (walker->path_point * 16 + 0x10));
    } else {
        distance = vec_distance(&moby->position, path + (walker->path_point * 16 + 0x10));
    }
    if (distance <= 0.5f) {
        if (walker->path_end_point == walker->path_point) {
            return 1;
        }
        if (walker->path_end_point < walker->path_point) {
            walker->path_point--;
        } else {
            walker->path_point++;
        }
    }
    return 0;
}
/* localdecomp:end func_L11_00433210 */
