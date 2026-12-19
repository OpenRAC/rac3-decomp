#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00186A78(s32 *, f32 *, s32, s32, const f32 *, const f32 *, s32,
                          const f32 *, const f32 *, s32, const s32 *);
/* --- end of declarations from other files --- */

INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_00186A78);
LINKER_REMNANT("asm/mp_core/remnants", func_00186C60);
INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_00186C68);
