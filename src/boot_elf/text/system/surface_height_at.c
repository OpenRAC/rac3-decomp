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
extern s32 func_00381C60();
extern f32 func_0038D318();
/* localdecomp:start func_003C4280 */
extern f32 D_001D99B8_003C4280 __attribute__((section(".data")));
/* Returns the surface height at pos: that of the flat circular surface around D_001D99B0
   (probably water) when pos is within 0.5 of it, else pos's own height. Writes an upward normal
   to out if given, except when func_00381C60 supplies the height. */
f32 func_003C4280(f32 *pos, void *normal) {
    f32 height;
    if (D_001D99C0 != 0) {
        height = pos[2];
        if (((s32 (*)(f32 *, f32, f32, f32))func_00381C60)(&height, pos[0], pos[1], pos[2]) != 0) return height;
    }
    if (D_001D99A8 != 0) {
        if (__builtin_fabsf(pos[2] - D_001D99B8_003C4280) < 0.5f && func_0038D318(pos, D_001D99B0) < D_001D99BC) {
            if (normal != 0) {
                __asm__ __volatile__("vmr32.xyzw $vf1, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(normal) : "memory");
            }
            return D_001D99B8_003C4280;
        }
    }
    if (normal != 0) {
        __asm__ __volatile__("vmr32.xyzw $vf1, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(normal) : "memory");
    }
    return pos[2];
}
/* localdecomp:end func_003C4280 */
