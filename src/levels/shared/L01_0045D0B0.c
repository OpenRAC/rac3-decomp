#include "common.h"

typedef struct { u8 pad[0x10]; f32 x; f32 y; } M_4574A0;
typedef struct {
    u8 pad[0xDC];
    f32 fDC;
    s16 hE0;
    s16 hE2;
    s16 hE4;
} S_4574A0;

/* localdecomp:start func_L01_0045D0B0 */
extern S_4574A0 *func_L01_0045B958(M_4574A0 *);
extern s32 D_L01_0021F6C0[];
extern s32 func_L01_004463F8(u8 *, u8 *, s32);
extern s32 func_L01_00476F10(s32, f32, u8 *, f32 *);

/* Returns 1 when the moby is inside its walker's boundary shape and clear of its edges;
   otherwise flags the walker as outside and returns 0 (also 0 without a boundary). */
s32 func_L01_0045D0B0(u8 *moby) {
    u8 *walker;
    u8 *boundary;
    u8 *position;
    f32 pushed[4];

    walker = ((u8 * (*)(u8 *))func_L01_0045B958)(moby);
    if (walker == 0 || *(s32 *)(walker + 60) == -1) {
        return 0;
    }
    boundary = ((u8 * *)&D_L01_0021F6C0)[*(s32 *)(walker + 60)];
    position = moby + 16;
    if (func_L01_004463F8(position, boundary + 16, *(s32 *)boundary) != 0) {
        if (func_L01_00476F10(*(s32 *)(walker + 60), *(f32 *)walker, position, pushed) == 0) {
            return 1;
        }
    }
    *(s32 *)(walker + 156) |= 1;
    return 0;
}
/* localdecomp:end func_L01_0045D0B0 */
