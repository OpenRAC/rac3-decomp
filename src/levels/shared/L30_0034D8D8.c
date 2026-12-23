#include "common.h"

/* declared by functions of L30_0034D1E8.c, which this file was cut from */
extern void func_0038CE20(void *d, void *s, f32 k);

/* localdecomp:start func_L30_0034D8D8 */
#include "vu0.h"
extern s32 D_L30_001DF2C0;
extern u8 D_L30_001E2100[];
typedef struct { u8 pad0[0xA0]; f32 fA0; f32 fA4; u8 pad1[8]; f32 fB0; f32 fB4; } S_001E6E00;
extern S_001E6E00 D_L30_001E6E00;
extern void func_0038D028(f32 *out, void *a, void *b);

/* Returns 1 when a point is inside the vid-comic camera's view, allowing the given margin (1 is
   the screen edge). Always 1 in the first 5 frames or before the camera is set up. */
s32 func_L30_0034D8D8(void *point, f32 margin) {
    vu0_v4 to_point;
    vu0_v4 view_point;
    f32 ratio_x = 17.23f;
    f32 ratio_y = 17.23f;
    f32 depth;

    if (D_L30_001DF2C0 < 5) {
        return 1;
    }
    if (*(f32 *)D_L30_001E2100 < 0.5f) {
        return 1;
    }
    vec_sub_ab(&to_point, point, D_L30_001E2100 + 0x140);
    func_0038CE20(&to_point, &to_point, 1024.0f);
    func_0038D028(&view_point.x, &to_point, D_L30_001E2100);
    depth = view_point.z;
    if (depth < D_L30_001E6E00.fA0) {
        return 0;
    }
    if (D_L30_001E6E00.fA4 < depth) {
        return 0;
    }
    view_point.x = fabs_asm(view_point.x);
    view_point.y = fabs_asm(view_point.y);
    if (depth != 0.0f) {
        if (D_L30_001E6E00.fB0 != 0.0f) {
            ratio_x = view_point.x / (depth * D_L30_001E6E00.fB0);
        }
    }
    if (view_point.z != 0.0f) {
        if (D_L30_001E6E00.fB4 != 0.0f) {
            ratio_y = view_point.y / (view_point.z * D_L30_001E6E00.fB4);
        }
    }
    if (margin < ratio_x) {
        return 0;
    }
    if (margin < ratio_y) {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L30_0034D8D8 */
