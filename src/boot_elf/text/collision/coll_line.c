#include "common.h"
#include "names/boot_elf.h"
#include "vu0.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 coll_line();
extern s32 collision_hit_material(void);
s32 coll_line(vu0_v4 *, vu0_v4 *, s32, s32, s32);
extern s32 ball_damage(void *, s32, void *, s32, f32);
/* --- end of declarations from other files --- */

ASM_FUNC("asm/boot_elf/handwritten", func_003D4068);

ASM_FUNC("asm/boot_elf/handwritten", func_003D50B8);

ASM_FUNC("asm/boot_elf/handwritten", func_003D59E8);

LINKER_REMNANT("asm/boot_elf/remnants", func_003D5A18);

ASM_FUNC("asm/boot_elf/handwritten", func_003D5A20);
