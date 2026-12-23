#include "common.h"

typedef struct Obj_004CE458 Obj_004CE458;
typedef struct {
    u8 pad[8];
    void (*fn8)(Obj_004CE458 *);
} Vt_004CE458;
struct Obj_004CE458 {
    u8 pad[36];
    Vt_004CE458 *vt;
    u8 pad2[20];
};

/* localdecomp:start func_L01_004D21E0 */
extern s32 D_L01_001DFD60 __attribute__((section(".data")));
extern f32 D_L01_001DB76C __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DB76C, 4");
extern f32 D_L01_001DB770 __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DB770, 4");
extern f32 D_L01_001DB774 __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DB774, 4");
extern f32 D_L01_001DB778 __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DB778, 4");
extern s32 D_L01_001DB77C __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DB77C, 4");
extern u32 D_L01_001DB780 __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DB780, 4");
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);

/* Places eight widgets of a row on an ellipse of radius 74 (scaled per axis) around (cx, cy),
   probably the quick select ring; the angle step is a full turn over D_L01_001DFD60, and the
   widget numbered D_L01_001DB780 is moved down by D_L01_001DB77C. Does nothing when the count is
   0. */
void func_L01_004D21E0(Obj_004CE458 (*widgets)[26], s32 row, s32 cx, s32 cy, s32 alpha) {
    u32 i;
    f32 angle;
    s32 x, y;

    if (D_L01_001DFD60 != 0) {
        f32 center_x = cx;
        f32 scale_x = D_L01_001DB76C;
        f32 center_y = cy;
        f32 scale_y = D_L01_001DB770;
        f32 offset_x = D_L01_001DB774;
        f32 offset_y = D_L01_001DB778;

        for (i = 0; i < 8; i++) {
            angle = (f32)i * 2.0f * 3.1415927f / (f32)D_L01_001DFD60 - 3.1415927f + 1.5707964f;
            x = center_x + offset_x + (f32)(s32)(func_0038D098(angle) * 74.0f * scale_x);
            y = center_y + offset_y + (f32)(s32)(func_0038D0B0(angle) * 74.0f * scale_y);
            if (i == D_L01_001DB780) {
                func_L01_004D2118(widgets, row, i, x, y + D_L01_001DB77C, alpha);
            } else {
                func_L01_004D2118(widgets, row, i, x, y, alpha);
            }
        }
    }
}
/* localdecomp:end func_L01_004D21E0 */
