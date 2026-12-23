#include "common.h"

/* localdecomp:start func_L11_00433210 */
typedef struct {
    u8 pad0[0x38];
    s32 flags;
    u8 pad3C[0xC4 - 0x3C];
    u8 *path;
    s16 point;
    s16 end_point;
} P_433210;
extern P_433210 *func_L01_0045B958(void *);
extern s32 func_L01_0045C150(void *, void *, s32, s32);
extern s32 func_L01_0045CED0(void *, void *);
extern f32 func_0038CF00(void *, void *);

/* Moves the moby's walker along a path of 16-byte points, stepping to the next point once within
   0.5 units of the current one. Returns 1 when it has reached the end point, else 0. */
s32 func_L11_00433210(u8 *moby, u8 *path)
{
    P_433210 *walker;
    f32 distance;

    walker = func_L01_0045B958(moby);
    if (walker == 0) {
        return 0;
    }
    if (path != walker->path) {
        func_L01_0045C150(moby, path, -1, 0);
    }
    func_L01_0045CED0(moby, path + (walker->point * 16 + 0x10));
    if (walker->flags & 0x400) {
        distance = func_0038CF00(moby + 0x10, path + (walker->point * 16 + 0x10));
    } else {
        distance = func_0038CF00(moby + 0x10, path + (walker->point * 16 + 0x10));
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
