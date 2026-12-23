#include "common.h"
#include "vu0.h"

/* declared by functions of L01_00450F00.c, which this file was cut from */
extern void func_0038D000(void *, void *, void *);

/* localdecomp:start func_L01_00450F60 */
#include "vu0.h"
extern s32 D_L01_001D673C;
extern void func_003C5180(void *, void *, s32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern void func_0038D000(void *, void *, void *);
extern f32 func_0038CED8(f32 *);
extern f32 func_0038D160(f32, f32);

/* Returns the angle between a vector and up (0 is straight up). On ordinary levels up is +z; on
   levels with their own gravity it is taken from the matrix passed, or from the level's up at
   the moby when that is 0. */
f32 func_L01_00450F60(u8 *moby, u8 *vec, s32 matrix) {
    f32 local[4];
    f32 up[4];
    f32 cos_up;

    if (D_L01_001D673C == 0) {
        return func_0038D160(*(f32 *)(vec + 8), func_0038CED8((f32 *)vec));
    } else if (matrix != 0) {
        func_0038D000(local, vec, (void *)matrix);
        return func_0038D160(local[2], func_0038CED8(local));
    } else {
        func_003C5180(moby + 0x10, up, 1);
        func_0038CF68(local, vec, 1.0f);
        cos_up = func_0038CE68(local, up);
        return func_0038D160(cos_up, sqrt_asm(1.0f - cos_up));
    }
}
/* localdecomp:end func_L01_00450F60 */
