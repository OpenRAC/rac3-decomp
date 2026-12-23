#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/moby/moby_first_pvar_word.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_003826A8 */
/* Reached with lui in retail, as the assembler expands an access to a global it does not know to be
   small: declared sized (gcc leaves the access to the assembler as one macro), then with a section
   attribute, which keeps gcc's .extern size hint out of the assembly. */
extern unsigned long boot_pif_tex0;
__asm__(".extern D_001D4D38_003826A8, 16");
typedef struct { u8 p0[0x64C]; s32 f64C; s32 f650; s32 f654; } BootPifDiscEntry;
extern BootPifDiscEntry disc_toc;
extern u8 level_toc_buffer[];
extern s32 D_1A1F0C[];
extern s32 disc_read(s32, s32, s32);
extern void load_pif_as_psmt8h(void *, unsigned long *, s32, s32);
/* Reads an image from disc into `level_toc_buffer`, uploads it to GS memory and stores its texture
   register value in `boot_pif_tex0`. */
void front_end_image_load(void) {
    unsigned long tex_regs[4];
    BootPifDiscEntry *toc = &disc_toc;
    disc_read((s32)level_toc_buffer, toc->f650 + toc->f64C, toc->f654);
    load_pif_as_psmt8h(level_toc_buffer, tex_regs, D_1A1F0C[0], 0x3FFC00);
    boot_pif_tex0 = tex_regs[0];
}
/* localdecomp:end func_003826A8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00382714);

/* localdecomp:start func_00382728 */
/* Returns the first word of a moby's pvars when its flags at +0x34 have bit 0x20 set, otherwise
   0. */
s32 moby_damage_record(u8 *moby) {
    s32 *pvars;
    if (moby == 0 || (pvars = *(s32 **)(moby + 0x68)) == 0 || !(*(u16 *)(moby + 0x34) & 0x20)) {
        return 0;
    }
    return *pvars;
}
/* localdecomp:end func_00382728 */
