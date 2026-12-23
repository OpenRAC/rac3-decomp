#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */


extern s32 D_001D99C0;
extern s32 D_001D99A8;
extern f32 D_001D99B8;
extern f32 D_001D99BC;
extern f32 D_001D99B0[];
extern s32 func_00381D50();
extern f32 func_0038CF38();
/* localdecomp:start func_003C3EC8 */
/* the copy of func_003C4280 */
extern f32 D_001D99B8_003C3EC8 __attribute__((section(".data")));
/* Returns the surface height at pos: the result of func_00381D50 when D_001D99C0 is set and it
   succeeds, or the height D_001D99B8 when pos is within 0.5 of it and inside the circle around
   D_001D99B0, else pos z. In the last two cases normal, if given, is set to straight up. Same
   code as func_003C4280. */
f32 func_003C3EC8(f32 *pos, void *normal) {
    f32 height;
    if (D_001D99C0 != 0) {
        height = pos[2];
        if (((s32 (*)(f32 *, f32, f32, f32))func_00381D50)(&height, pos[0], pos[1], pos[2]) != 0) return height;
    }
    if (D_001D99A8 != 0) {
        if (__builtin_fabsf(pos[2] - D_001D99B8_003C3EC8) < 0.5f && func_0038CF38(pos, D_001D99B0) < D_001D99BC) {
            if (normal != 0) {
                __asm__ __volatile__("vmr32.xyzw $vf1, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(normal) : "memory");
            }
            return D_001D99B8_003C3EC8;
        }
    }
    if (normal != 0) {
        __asm__ __volatile__("vmr32.xyzw $vf1, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(normal) : "memory");
    }
    return pos[2];
}
/* localdecomp:end func_003C3EC8 */
