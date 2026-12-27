#include "common.h"
#include "names/boot_elf.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3AACC8.c's earlier functions */

extern void assert_fail(s32 *a0, s32 a1, s32 *a2);
extern char gui_behaviors_source_path[];
extern char gui_behaviors_out_assert_text[];
/* localdecomp:start func_003AACF8 */
/* Writes four weights for parameter `t` into `out`: t, t/2, 1-t and (1-t)/2. Asserts that `out`
   is not null. */
void gui_blend_weights_get(void *unused, f32 *out, f32 t) {
    if (!out) assert_fail((s32 *)gui_behaviors_source_path, 0x3D, (s32 *)gui_behaviors_out_assert_text);
    out[0] = t;
    out[1] = t * 0.5f;
    out[2] = 1.0f - t;
    out[3] = (1.0f - t) * 0.5f;
}
/* localdecomp:end func_003AACF8 */


LINKER_REMNANT("asm/boot_elf/remnants", func_003AAD70);
