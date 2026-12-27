#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_11.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L11_00433210 */
typedef struct {
    u8 pad0[0x38];
    s32 flags;
    u8 pad3C[0xC4 - 0x3C];
    u8 *path;
    s16 point;
    s16 end_point;
} WalkerPathProgress;
extern WalkerPathProgress *moby_get_walker(void *);
extern s32 walker_set_path(void *, void *, s32, s32);
extern s32 walker_gravity_move_to(void *, void *);
extern f32 vec_distance(void *, void *);

/* Moves the moby's walker along a path of 16-byte points, stepping to the next point once within
   0.5 units of the current one. Returns 1 when it has reached the end point, else 0. */
s32 walker_l11_follow_path(struct Moby *moby, u8 *path)
{
    WalkerPathProgress *walker;
    f32 distance;

    walker = moby_get_walker(moby);
    if (walker == 0) {
        return 0;
    }
    if (path != walker->path) {
        walker_set_path(moby, path, -1, 0);
    }
    walker_gravity_move_to(moby, path + (walker->point * 16 + 0x10));
    if (walker->flags & 0x400) {
        distance = vec_distance(&moby->position, path + (walker->point * 16 + 0x10));
    } else {
        distance = vec_distance(&moby->position, path + (walker->point * 16 + 0x10));
    }
    if (distance <= 0.5f) {
        if (walker->end_point == walker->point) {
            return 1;
        }
        if (walker->end_point < walker->point) {
            walker->point--;
        } else {
            walker->point++;
        }
    }
    return 0;
}
/* localdecomp:end func_L11_00433210 */
