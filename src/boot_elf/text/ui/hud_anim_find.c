#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/hud_anim_find.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00393348 */
typedef struct HudAnimLookupEntry {
    u16 key;
    u8 reserved[6];
} HudAnimLookupEntry;
extern HudAnimLookupEntry *hud_anim_defs[];
/* Looks up key in the HUD's animation table (8-byte entries ending with 0xFFFF) and returns its
   index; a missing key gives the index of the terminator. Returns -1 past index 0x3FF. */
s32 hud_anim_find(s32 key) {
    HudAnimLookupEntry *entry = *hud_anim_defs;
    s32 index = 0;
    if (entry->key != 0xFFFF && entry->key != key) {
        HudAnimLookupEntry *cursor = entry;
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
typedef struct { u8 p0[0x14]; s32 a[8]; s32 b[16]; s32 c[1]; } HudBankTable;
typedef struct { u32 w; u32 x; } HudBankEntry;
extern HudBankTable *hud_header[];
extern HudBankEntry *hud_image_pages[];
extern HudBankEntry *hud_palette_pages[];
/* Records base (rounded up to 16) as the load address of a HUD texture bank and adds it to the
   source address of each of the bank's palette and image pages. Does nothing if the bank already
   has an address. */
void hud_link_bank(s32 bank, s32 base) {
    s32 i;
    s32 j;
    s32 end;
    if (hud_header[0]->c[bank] == 0) {
        base = (base + 0xF) & 0xFFFFFFF0;
        hud_header[0]->c[bank] = base;
        i = (bank != 0) ? hud_header[0]->a[bank - 1] : 0;
        end = hud_header[0]->a[bank];
        for (j = i; j < end; j++) {
            hud_palette_pages[0][j].w &= 0x7FFFFFFF;
            hud_palette_pages[0][j].w += base;
        }
        i = (bank != 0) ? hud_header[0]->b[bank - 1] : 0;
        end = hud_header[0]->b[bank];
        for (j = i; j < end; j++) {
            hud_image_pages[0][j].w &= 0x7FFFFFFF;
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
