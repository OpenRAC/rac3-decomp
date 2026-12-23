#include "common.h"

/* localdecomp:start func_L40_00424920 */
#include "vu0.h"
extern s32 func_L40_004224E0(u8 *);
extern s32 func_L40_00422540(u8 *);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_0038DBD8(f32, s32, s32);
extern u8 *func_L39_005CDCF0(void *, s32, u8, s32, s32, s32, s32, u8 *, f32);
typedef struct { s32 a, b; } E_424920;
extern E_424920 D_L40_003A33F0[];
extern s32 D_L40_0024112C;
extern f32 D_L40_00247740;
extern f32 D_L40_00247744;
extern s32 D_L40_00247748;
extern s32 D_L40_0024774C;
__asm__(".extern D_L40_00247740, 4");
__asm__(".extern D_L40_00247744, 4");
__asm__(".extern D_L40_00247748, 4");
__asm__(".extern D_L40_0024774C, 4");

/* structure_draw_sparkles: draw callback for the four rotating sparkles around a structure (a family of classes such as 0x1F1E, or one with an attachment, picks the colour row in D_L40_003A33F0 from pVar +0x7C or +0x80):
 * like ammo_pickup_draw_sparkles, but the centre is the attached glow's position (pVar +0x78) or 0.75 along the moby's up axis.
 * @param moby the structure */
void func_L40_00424920(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    vu0_v4 centre;
    vu0_v4 offset;
    s32 i;
    s32 x;
    s32 a;
    f32 d;
    E_424920 *colour_row;

    if (func_L40_004224E0(moby)) {
        colour_row = &D_L40_003A33F0[*(s32 *)(vars + 0x7C)];
    } else {
        if (!func_L40_00422540(moby)) {
            return;
        }
        colour_row = &D_L40_003A33F0[*(s32 *)(vars + 0x80)];
    }
    if (*(void **)(vars + 0x78) != 0) {
        func_0038CE20(&centre, *(void **)(vars + 0x78), 0.0009765625f);
    } else {
        offset = *(vu0_v4 *)(moby + 0xE0);
        func_0038CF68(&offset, &offset, 0.75f);
        vec_add_ba(&centre, moby + 0x10, &offset);
    }
    for (i = 0; i < 4; i++) {
        s32 col;
        x = (D_L40_0024112C + i * 0x14) & 0xFF;
        d = 0.5f - (f32)(0xD4 - (x * 5 + 2) / 6) / 212.0f;
        d = fabs_asm(d);
        col = func_0038DBD8(d, colour_row->a, colour_row->b);
        a = (u8)D_L40_0024112C;
        if (i & 2) {
            a = a << 1;
        }
        if (i & 1) {
            a = 0xFF - a;
        }
        func_L39_005CDCF0(&centre, col, a, D_L40_0024774C, D_L40_00247748, 2, 0, 0,
                          (D_L40_00247740 + (f32)i * D_L40_00247744) * (*(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24)));
    }
}
/* localdecomp:end func_L40_00424920 */
