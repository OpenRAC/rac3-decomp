#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/hud_upload_bank.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00393548 */
typedef struct { u8 p0[0x14]; s32 a[8]; s32 b[16]; s32 c[1]; } HudUploadBankTable;
typedef struct { u32 w0; u16 h4; u8 b6; u8 b7; } HudImagePage;
extern HudUploadBankTable * volatile hud_header;
extern HudImagePage *hud_image_pages;
extern volatile s32 D_001A1F08_00393548[];
extern void hud_link_bank_00393548();
extern void gs_upload_image(s32, s32, s32, s32, s32, s32);
/* the copy of func_00393168 */
struct HudTexCounts_00393548 {
    u8 pad0[0x14];
    s32 mid_ends[8];
    s32 ends[16];
    s32 loaded[16];
};
struct HudTexPage_00393548 {
    u32 source_address;
    u16 gs_block_offset;
    u8 width_log2;
    u8 height_log2;
};
struct HudGlobals {
    s32 serial;
    s32 unk4;
    s32 unk8;
    s32 z;
    s32 heap_cur;
    s32 heap_end;
    struct HudTexCounts_00393548 *counts;
    void *anim_defs;
    void *frame_refs;
    struct HudTexPage_00393548 *image_pages;
    struct HudTexPage_00393548 *palette_pages;
};
extern struct HudGlobals D_001D9E88_00393548 __attribute__((section(".sdata")));
extern s32 D_001A1F08_00393548_a00393548[] __asm__("D_001A1F08_00393548");
extern u32 hud_vram_end;
extern void hud_link_bank(s32, s32);
extern void gs_upload_image(s32, s32, s32, s32, s32, s32);

/* Uploads every image page of a HUD texture bank to GS memory and records where each one went.
   If the bank is not yet loaded, it first links bank 0 to base. */
void hud_upload_bank(s32 bank, s32 base, s32 immediate)
{
    struct HudTexCounts_00393548 *counts;
    s32 gs_address;
    s32 bank_bytes;
    s32 first;
    s32 end;
    s32 i;
    s32 gs_block;
    s32 width_log2;
    s32 height_log2;
    s32 size;
    if (D_001D9E88_00393548.counts->loaded[bank] == 0) {
        hud_link_bank(0, base);
        gs_address = D_001A1F08_00393548_a00393548[0];
    } else {
        gs_address = D_001A1F08_00393548_a00393548[0];
    }
    counts = D_001D9E88_00393548.counts;
    bank_bytes = bank << 2;
    first = bank == 0 ? 0 : counts->ends[bank - 1];
    i = first;
    end = *(s32 *)((u8 *)D_001D9E88_00393548.counts + bank_bytes + 0x34);
    do {
        for (; i < end; i++) {
            gs_block = gs_address >> 8;
            width_log2 = D_001D9E88_00393548.image_pages[i].width_log2;
            height_log2 = D_001D9E88_00393548.image_pages[i].height_log2;
            size = 1 << (width_log2 + height_log2);
            gs_upload_image(D_001D9E88_00393548.image_pages[i].source_address, gs_block, 0x1B, width_log2,
                          height_log2, immediate);
            gs_address += size * 4;
            D_001D9E88_00393548.image_pages[i].gs_block_offset = gs_block;
            hud_vram_end = gs_address;
        }
    } while (0);
}
/* localdecomp:end func_00393548 */
