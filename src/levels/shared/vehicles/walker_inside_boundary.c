#include "common.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_0021f6c0.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/shared_vehicles_records.h"
#include "structs/vehicles_types.h"


/* localdecomp:start func_L01_0045D0B0 */
extern struct WalkerRecord *moby_get_walker(struct Moby *);
extern s32 map_path_table[];
extern s32 point_in_polygon_xy(u8 *, u8 *, s32);
extern s32 spline_wall_push_xy(s32, f32, u8 *, f32 *);

/* Returns 1 when the moby is inside its walker's boundary shape and clear of its edges;
   otherwise flags the walker as outside and returns 0 (also 0 without a boundary). */
s32 walker_inside_boundary(struct Moby *moby) {
    struct WalkerRecord *walker;
    u8 *boundary;
    u8 *position;
    f32 pushed[4];

    walker = ((u8 * (*)(u8 *))moby_get_walker)(moby);
    if (walker == 0 || walker->boundary_path == -1) {
        return 0;
    }
    boundary = ((u8 * *)&map_path_table)[walker->boundary_path];
    position = &moby->position;
    if (point_in_polygon_xy(position, boundary + 16, *(s32 *)boundary) != 0) {
        if (spline_wall_push_xy(walker->boundary_path, walker->radius, position, pushed) == 0) {
            return 1;
        }
    }
    walker->state |= 1;
    return 0;
}
/* localdecomp:end func_L01_0045D0B0 */
