#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/collision/coll_line.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern s32 coll_line();
extern s32 collision_hit_material(void);
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_3BE7F0;
s32 coll_line(V_3BE7F0 *, V_3BE7F0 *, s32, s32, s32);
extern s32 ball_damage(void *, s32, void *, s32, f32);
/* --- end of declarations from other files --- */

ASM_FUNC("asm/boot_elf/handwritten", func_003D4068);

ASM_FUNC("asm/boot_elf/handwritten", func_003D50B8);

ASM_FUNC("asm/boot_elf/handwritten", func_003D59E8);

LINKER_REMNANT("asm/boot_elf/remnants", func_003D5A18);

ASM_FUNC("asm/boot_elf/handwritten", func_003D5A20);
