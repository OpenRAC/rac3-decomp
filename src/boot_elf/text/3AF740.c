#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/3af740.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3AF4B8.c's earlier functions (tools/port_from_us.py) */
extern u8 gui_math_util_source_path[];
extern u8 gui_hermite_range_assert_text[];
extern void assert_fail(void *, s32, void *);

LINKER_REMNANT("asm/boot_elf/remnants", func_003AF740);
