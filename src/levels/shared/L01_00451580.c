#include "common.h"

/* localdecomp:start func_L01_00451580 */
extern s32 D_L01_001D6740[];
extern u8 D_L01_001DFC50[];
extern u8 D_L01_001D6750[];
extern f32 func_0038CF00(void *, void *);
/* Returns the point's height under the level's own gravity: its distance from the point at
   D_L01_001DFC50, or, when D_L01_001D6740 is set, 100 less its distance from D_L01_001D6750. */
f32 func_L01_00451580(void *point) {
    if (D_L01_001D6740[0] != 0) {
        return 100.0f - func_0038CF00(point, D_L01_001D6750);
    }
    return func_0038CF00(point, D_L01_001DFC50);
}
/* localdecomp:end func_L01_00451580 */

/* localdecomp:start func_L01_004515D8 */
extern void func_0038CE20(f32 *, void *, f32);

extern void func_003C5370(s32, f32 *, s32);
/* Negates the vector b (usually a down direction) and passes it with a and c to func_003C5370,
   probably to stand a matrix upright against it. */
void func_L01_004515D8(s32 matrix, s32 down, s32 out_matrix) {
    f32 up[4];
    ((void (*)(f32 *, f32))func_0038CE20)(up, -1.0f);
    func_003C5370(matrix, up, out_matrix);
}
/* localdecomp:end func_L01_004515D8 */
