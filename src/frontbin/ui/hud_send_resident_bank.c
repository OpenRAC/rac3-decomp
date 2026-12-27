#include "common.h"
#include "names/frontbin.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00393168 */
struct HudTexBankCounts {
    u8 pad0[0x14];
    s32 mid_ends[8];
    s32 ends[16];
    s32 loaded[16];
};
struct HudState {
    s32 serial;
    s32 unk_04;
    s32 unk_08;
    s32 z;
    s32 heap_cur;
    s32 heap_end;
    struct HudTexBankCounts *counts;
    void *anim_defs;
    void *frame_refs;
    struct HudTexPage *image_pages;
    struct HudTexPage *palette_pages;
};
extern struct HudState D_001D9E88_00393168 __attribute__((section(".sdata")));
extern s32 D_001A1F08_00393168x[];
extern u32 hud_vram_next_address;
extern void hud_link_bank(s32, s32);
extern void gs_upload_image(s32, s32, s32, s32, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x34];
    /* 0x34 */ s32 unk_34;
} HudSendResidentBankBankOffset;


/* Links a HUD texture bank to its data if needed and uploads its images to video memory one
   after another, recording each image's block number. immediate is passed to the upload routine. */
void hud_upload_bank(s32 bank, s32 base, s32 immediate)
{
    struct HudTexBankCounts *counts;
    s32 address;
    s32 bank_offset;
    s32 first;
    s32 end;
    s32 i;
    s32 page;
    s32 width_log2;
    s32 height_log2;
    s32 size;
    if (D_001D9E88_00393168.counts->loaded[bank] == 0) {
        hud_link_bank(0, base);
        address = D_001A1F08_00393168x[0];
    } else {
        address = D_001A1F08_00393168x[0];
    }
    counts = D_001D9E88_00393168.counts;
    bank_offset = bank << 2;
    first = bank == 0 ? 0 : counts->ends[bank - 1];
    i = first;
    end = ((HudSendResidentBankBankOffset *)((u8 *)D_001D9E88_00393168.counts + bank_offset))->unk_34;
    do {
        for (; i < end; i++) {
            page = address >> 8;
            width_log2 = D_001D9E88_00393168.image_pages[i].width_log2;
            height_log2 = D_001D9E88_00393168.image_pages[i].height_log2;
            size = 1 << (width_log2 + height_log2);
            gs_upload_image(D_001D9E88_00393168.image_pages[i].source_address, page, 0x1B, width_log2,
                          height_log2, immediate);
            address += size * 4;
            D_001D9E88_00393168.image_pages[i].gs_block_offset = page;
            hud_vram_next_address = address;
        }
    } while (0);
}
/* localdecomp:end func_00393168 */
