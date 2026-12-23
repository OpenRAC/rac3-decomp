#include "common.h"

/* localdecomp:start func_L01_00451388 */
extern void func_003C5278_00451388(void *);

/* Calls func_003C5278 at the moby's position, passing on the other arguments: probably out = in
   moved by a distance along gravity, a negative distance moving up. */
void func_L01_00451388(void *moby) {
    func_003C5278_00451388((u8 *)moby + 0x10);
}
/* localdecomp:end func_L01_00451388 */

/* localdecomp:start func_L01_004513A8 */
typedef int Q_004513A8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_004513A8;
extern s32 D_L01_001D673C_004513A8;
extern s32 D_L01_001D6740_004513A8;
extern u8 D_L01_001DFC50_004513A8;
extern V_004513A8 D_L01_001EAA20_004513A8;
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_003C5278(void *, void *, void *, f32);
extern f32 func_0038CF00(void *, void *);

/* Casts a line from just above the point towards the ground and returns the point's height above
   what it hits. out, when given, receives the hit point, or the point itself on a miss; a miss
   returns z on ordinary levels and the distance to the far end of the line otherwise. */
f32 func_L01_004513A8(V_004513A8 *point, void *ignore_moby, V_004513A8 *ground_point) {
    V_004513A8 cast_end;
    V_004513A8 cast_start;
    f32 end_distance;
    f32 height;
    if (D_L01_001D673C_004513A8 == 0) {
        *(Q_004513A8 *)&cast_start = *(Q_004513A8 *)point;
        *(Q_004513A8 *)&cast_end = *(Q_004513A8 *)point;
        cast_start.z += 0.5f;
        cast_end.z = 0.01f;
        if (func_003D3CB0(&cast_start, &cast_end, 2, ignore_moby, 0) != 0) {
            if (ground_point != 0) {
                *(Q_004513A8 *)ground_point = *(Q_004513A8 *)&D_L01_001EAA20_004513A8;
            }
            return point->z - ((f32 *)&D_L01_001EAA20_004513A8)[2];
        }
        if (ground_point != 0) {
            *(Q_004513A8 *)ground_point = *(Q_004513A8 *)point;
        }
        return point->z;
    }
    *(Q_004513A8 *)&cast_end = *(Q_004513A8 *)&D_L01_001DFC50_004513A8;
    if (D_L01_001D6740_004513A8 != 0) {
        *(Q_004513A8 *)&cast_end = *(Q_004513A8 *)point;
        func_003C5278(&cast_end, &cast_end, &cast_end, -10.0f);
    }
    func_003C5278(point, &cast_start, point, -0.5f);
    end_distance = func_0038CF00(point, &cast_end);
    if (func_003D3CB0(&cast_start, &cast_end, 2, ignore_moby, 0) != 0) {
        if (ground_point != 0) {
            *(Q_004513A8 *)ground_point = *(Q_004513A8 *)&D_L01_001EAA20_004513A8;
        }
        height = func_0038CF00(point, &D_L01_001EAA20_004513A8);
        if (end_distance < func_0038CF00(&D_L01_001EAA20_004513A8, &cast_end)) {
            height = -height;
        }
        return height;
    }
    if (ground_point != 0) {
        *(Q_004513A8 *)ground_point = *(Q_004513A8 *)point;
    }
    return end_distance;
}
/* localdecomp:end func_L01_004513A8 */

LINKER_REMNANT("asm/levels", func_L01_00451578);
