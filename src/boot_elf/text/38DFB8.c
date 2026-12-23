#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_0038DFB8(s32, s32, f32);
/* --- end of declarations from other files --- */

ASM_FUNC("asm/boot_elf/handwritten", func_0038DFB8);

ASM_FUNC("asm/boot_elf/handwritten", func_0038E000);

LINKER_REMNANT("asm/boot_elf/remnants", func_0038E0F8);

ASM_FUNC("asm/boot_elf/handwritten", func_0038E100);

/* localdecomp:start func_0038E1F8 */
typedef struct { u32 f0; u32 f4; } E_0038E1F8;
typedef struct { s32 n; E_0038E1F8 e[1]; } H_0038E1F8;
extern void *D_001D55D0_0038E1F8[2];
extern E_0038E1F8 *D_001D55D8_0038E1F8[2];
extern u8 *D_001D55E0_0038E1F8[2];
/* Registers a font in the given slot: its texture header and its glyph table (a count, the
   glyphs, then the kerning lists). Clears the kerning offset of every glyph whose kerning list
   is empty. */
void func_0038E1F8(s32 font, void *texture_header, void *table) {
    H_0038E1F8 *header = table;
    s32 glyph_count = header->n;
    s32 j;
    D_001D55D0_0038E1F8[font] = texture_header;
    D_001D55D8_0038E1F8[font] = header->e;
    D_001D55E0_0038E1F8[font] = (u8 *)header + glyph_count * 8 + 4;
    for (j = 0; j < glyph_count; j++) {
        E_0038E1F8 *glyph = &D_001D55D8_0038E1F8[font][j];
        u8 *kern_list = D_001D55E0_0038E1F8[font] + ((glyph->f0 >> 2) & 0x3FFC);
        if (kern_list != 0 && kern_list[3] != 0) {
            glyph->f0 &= 0xFFFF000F;
        }
    }
}
/* localdecomp:end func_0038E1F8 */
