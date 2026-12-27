#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/hud_anim_find.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00393348 */
extern struct HudAnimDefs *hud_anim_defs[];
/* Looks up key in the HUD's animation table (8-byte entries ending with 0xFFFF) and returns its
   index; a missing key gives the index of the terminator. Returns -1 past index 0x3FF. */
s32 hud_anim_find(s32 key) {
    struct HudAnimDefs *entry = *hud_anim_defs;
    s32 index = 0;
    if (entry->key != 0xFFFF && entry->key != key) {
        struct HudAnimDefs *cursor = entry;
        s32 current;
        for (;;) {
            cursor++;
            current = cursor->key;
            index++;
            if (current == 0xFFFF || current == key) break;
        }
    }
    return index <= 0x3FF ? index : -1;
}
/* localdecomp:end func_00393348 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003933A0);

/* localdecomp:start func_003933B0 */
extern struct HudHeader *hud_header[];
extern struct HudImagePages *hud_image_pages[];
extern struct HudImagePages *hud_palette_pages[];
/* Records base (rounded up to 16) as the load address of a HUD texture bank and adds it to the
   source address of each of the bank's palette and image pages. Does nothing if the bank already
   has an address. */
void hud_link_bank(s32 bank, s32 base) {
    s32 i;
    s32 j;
    s32 end;
    if (hud_header[0]->arr[bank] == 0) {
        base = (base + 0xF) & 0xFFFFFFF0;
        hud_header[0]->arr[bank] = base;
        i = (bank != 0) ? hud_header[0]->unk_14[bank - 1] : 0;
        end = hud_header[0]->unk_14[bank];
        for (j = i; j < end; j++) {
            *(u32 *)&hud_palette_pages[0][j].w &= 0x7FFFFFFF;
            hud_palette_pages[0][j].w += base;
        }
        i = (bank != 0) ? hud_header[0]->unk_34[bank - 1] : 0;
        end = hud_header[0]->unk_34[bank];
        for (j = i; j < end; j++) {
            *(u32 *)&hud_image_pages[0][j].w &= 0x7FFFFFFF;
            hud_image_pages[0][j].w += base;
        }
    }
}
/* localdecomp:end func_003933B0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00393510);

/* localdecomp:start func_00393518 */
extern u32 hud_vram_end;
/* Returns a quarter of the space left between `hud_vram_end` (the end of the uploaded HUD textures)
   and 0x1D0000, or 0 if past it. */
u32 hud_vram_free(void) {
    u32 used_end = hud_vram_end;
    u32 words_free = 0;
    if (used_end <= 0x1CFFFF) words_free = (0x1D0000 - used_end) >> 2;
    return words_free;
}
/* localdecomp:end func_00393518 */
