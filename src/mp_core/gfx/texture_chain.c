#include "common.h"
#include "structs/mp_core_records.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_begin_texture_chain */
extern s32 mp_texture_chain_head;
extern s32 mp_packet_cursor_0027E110;
extern s32 mp_effect_texture_count;
extern long mp_effect_textures_0027E110[];
extern s32 mp_hud_groups_0027E110;
extern s32 mp_hud_images_0027E110;
extern volatile s32 mp_hud_palettes_0027E110;
extern s32 mp_effect_upload_count;
extern s32 mp_texture_allocation_base_0027E110;
extern s32 mp_texture_cursor_0027E110;
extern unsigned long mp_effect_copy_tex0, mp_small_effect_copy_tex0;
extern s32 mp_frame_palette_block;
extern s32 mp_vram_layout_0027E110[];
__asm__(".extern mp_effect_upload_count, 4");
__asm__(".extern mp_effect_copy_tex0, 8");
__asm__(".extern mp_small_effect_copy_tex0, 8");
__asm__(".extern mp_frame_palette_block, 4");
extern void mp_invalidate_fonts(void);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ u16 unk_04;
    /* 0x06 */ u8 pad_06[0x2];
} MpHudPaletteEntry;

/*
 * Reserve a DMA link, reset texture allocation and clear cached effect bindings. A zero
 * preserveSlots also invalidates the level texture slots.
 */
void mp_begin_texture_chain(s32 preserveSlots) {
    s32 textureCount;
    s32 link;
    s32 textureBase;
    s32 textureIndex;
    s32 remaining;
    s32 paletteIndex;
    long *entry;
    link = mp_packet_cursor_0027E110;
    mp_texture_chain_head = link;
    link += 0x10;
    mp_packet_cursor_0027E110 = link;
    textureBase = mp_texture_allocation_base_0027E110;
    textureCount = mp_effect_texture_count;
    mp_texture_cursor_0027E110 = textureBase;
    mp_effect_upload_count = 0;
    if (textureCount > 0) {
        entry = mp_effect_textures_0027E110;
        for (remaining = textureCount; remaining != 0; remaining--) {
            *entry = 0;
            entry += 2;
        }
    }
    mp_effect_copy_tex0 = 0;
    mp_small_effect_copy_tex0 = 0;
    mp_frame_palette_block = 0;
    if (preserveSlots == 0) {
        for (textureIndex = 0; textureIndex < ((struct MpBeginTextureChainMpHudGroups *)mp_hud_groups_0027E110)->unk_44; textureIndex++) {
            u16 *block = (u16 *)((textureIndex << 3) + mp_hud_images_0027E110 + 4);
            if (*block >= (mp_vram_layout_0027E110[1] >> 8)) {
                *block = 0;
            }
        }
        for (paletteIndex = 0; paletteIndex < ((struct MpBeginTextureChainMpHudGroups *)mp_hud_groups_0027E110)->unk_24; paletteIndex++) {
            *(u16 *)&((MpHudPaletteEntry *)mp_hud_palettes_0027E110)[paletteIndex].unk_04 = 0;
        }
    }
    mp_invalidate_fonts();
}
/* localdecomp:end mp_begin_texture_chain */
