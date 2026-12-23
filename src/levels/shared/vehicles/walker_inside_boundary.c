#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_0021f6c0.h"

typedef struct { u8 pad[0x10]; f32 x; f32 y; } WalkerMoby;
typedef struct {
    u8 pad[0xDC];
    f32 fDC;
    s16 hE0;
    s16 hE2;
    s16 hE4;
} MobyWalker;

/* localdecomp:start func_L01_0045D0B0 */
extern MobyWalker *moby_get_walker(WalkerMoby *);
extern s32 map_path_table[];
extern s32 point_in_polygon_xy(u8 *, u8 *, s32);
extern s32 spline_wall_push_xy(s32, f32, u8 *, f32 *);

/* Returns 1 when the moby is inside its walker's boundary shape and clear of its edges;
   otherwise flags the walker as outside and returns 0 (also 0 without a boundary). */
s32 walker_inside_boundary(u8 *moby) {
    u8 *walker;
    u8 *boundary;
    u8 *position;
    f32 pushed[4];

    walker = ((u8 * (*)(u8 *))moby_get_walker)(moby);
    if (walker == 0 || *(s32 *)(walker + 60) == -1) {
        return 0;
    }
    boundary = ((u8 * *)&map_path_table)[*(s32 *)(walker + 60)];
    position = moby + 16;
    if (point_in_polygon_xy(position, boundary + 16, *(s32 *)boundary) != 0) {
        if (spline_wall_push_xy(*(s32 *)(walker + 60), *(f32 *)walker, position, pushed) == 0) {
            return 1;
        }
    }
    *(s32 *)(walker + 156) |= 1;
    return 0;
}
/* localdecomp:end func_L01_0045D0B0 */
