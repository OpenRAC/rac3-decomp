#include "common.h"

/* localdecomp:start func_L01_00412C28 */
extern void func_0038FA18(s32, long, s32, s32, unsigned long, s32, f32, f32);

/* Draws str word-wrapped into a text box through func_0038FA18, at scale 1 with a half-opaque
   black shadow color. The fifth argument is ignored. */
void func_L01_00412C28(s32 box, s32 color, s32 str, s32 length, s32 unused, s32 g) {
    func_0038FA18(box, color, str, length, 0x80000000, g, 1.0f, 1.0f);
}
/* localdecomp:end func_L01_00412C28 */

LINKER_REMNANT("asm/levels", func_L01_00412C58);
