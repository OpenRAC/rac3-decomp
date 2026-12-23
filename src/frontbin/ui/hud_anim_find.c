#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/hud_anim_find.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern s32 func_0011A264(s32, s32, s32);
extern s32 popup_queue_push();
extern s32 popup_queue_show_next();
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);



/* localdecomp:start func_00392F68 */
typedef struct HudAnimKeyEntry {
    u16 key;
    u8 reserved[6];
} HudAnimKeyEntry;
extern HudAnimKeyEntry *hud_anim_defs[];
/* Finds key in the 0xFFFF-terminated HUD animation table and returns its index; a missing key
   gives the terminator's index. Returns -1 past entry 0x3FF. */
s32 hud_anim_find(s32 key) {
    HudAnimKeyEntry *first = *hud_anim_defs;
    s32 index = 0;
    if (first->key != 0xFFFF && first->key != key) {
        HudAnimKeyEntry *cursor = first;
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
/* localdecomp:end func_00392F68 */

LINKER_REMNANT("asm/remnants", func_00392FC0);

/* localdecomp:start func_00392FD0 */
typedef struct { u8 p0[0x14]; s32 a[8]; s32 b[16]; s32 c[1]; } HudBankTable;
typedef struct { u32 w; u32 x; } HudTexDataOffset;
extern HudBankTable *D_001D9EA0_00392FD0[];
extern HudTexDataOffset *hud_image_pages[];
extern HudTexDataOffset *hud_palette_pages[];
/* Links HUD texture bank to its data at address base, unless already linked: rounds base up to
   16 bytes and adds it to the data offset of every palette and image in the bank. */
void hud_link_bank(s32 bank, s32 base) {
    s32 first;
    s32 j;
    s32 end;
    if (D_001D9EA0_00392FD0[0]->c[bank] == 0) {
        base = (base + 0xF) & 0xFFFFFFF0;
        D_001D9EA0_00392FD0[0]->c[bank] = base;
        first = (bank != 0) ? D_001D9EA0_00392FD0[0]->a[bank - 1] : 0;
        end = D_001D9EA0_00392FD0[0]->a[bank];
        for (j = first; j < end; j++) {
            hud_palette_pages[0][j].w &= 0x7FFFFFFF;
            hud_palette_pages[0][j].w += base;
        }
        first = (bank != 0) ? D_001D9EA0_00392FD0[0]->b[bank - 1] : 0;
        end = D_001D9EA0_00392FD0[0]->b[bank];
        for (j = first; j < end; j++) {
            hud_image_pages[0][j].w &= 0x7FFFFFFF;
            hud_image_pages[0][j].w += base;
        }
    }
}
/* localdecomp:end func_00392FD0 */

LINKER_REMNANT("asm/remnants", func_00393130);

/* localdecomp:start func_00393138 */
extern u32 hud_vram_next_address;
/* Returns the video memory left below 0x1D0000 after the HUD textures, divided by 4 (probably
   the number of 32-bit texels that still fit). */
u32 hud_vram_free(void) {
    u32 next_addr = hud_vram_next_address;
    u32 free = 0;
    if (next_addr <= 0x1CFFFF) free = (0x1D0000 - next_addr) >> 2;
    return free;
}
/* localdecomp:end func_00393138 */
