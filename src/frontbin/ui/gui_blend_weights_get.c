#include "common.h"
#include "names/frontbin.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3AA910.c's earlier functions */

extern void assert_fail(s32 *a0, s32 a1, s32 *a2);
extern char blend_weights_assert_file[];
extern char blend_weights_assert_expr[];
/* localdecomp:start func_003AA940 */
/* from the NTSC-U decomp's func_003A53E0 */
void gui_blend_weights_get(void *unused, f32 *out, f32 t) {
    if (!out) assert_fail((s32 *)blend_weights_assert_file, 0x3D, (s32 *)blend_weights_assert_expr);
    out[0] = t;
    out[1] = t * 0.5f;
    out[2] = 1.0f - t;
    out[3] = (1.0f - t) * 0.5f;
}
/* localdecomp:end func_003AA940 */

LINKER_REMNANT("asm/remnants", func_003AA9B8);
