#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L01_003D46A8 */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} V4_3D46A8;

extern void moby_point_local(s32, V4_3D46A8 *, f32, f32, f32);
extern void flutter_pieces_spawn(s32, V4_3D46A8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32);

/* Gets a point from `moby_point_local` (0.35 offset, height y) and passes it to `flutter_pieces_spawn`
 * with fixed scale and fade constants and the given x. */
void func_L01_003D46A8(s32 a0, s32 a1, s32 a2, s32 a3, f32 x, f32 y) {
    V4_3D46A8 v;

    moby_point_local(a0, &v, 0.35f, 0.0f, y);
    flutter_pieces_spawn(a0, &v, a3, 1, a1, a2, 1, 0.2f, 1.0f, 0.0033333336f, x, 0.0f);
}
/* localdecomp:end func_L01_003D46A8 */
