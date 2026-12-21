#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_upload_hud_bank */
struct HudTexCounts {
    u8 pad0[0x14];
    s32 palette_ends[8];
    s32 ends[16];
    s32 loaded[16];
};
struct HudTexPage {
    u32 source_address;
    u16 gs_block_offset;
    u8 width_log2;
    u8 height_log2;
};
struct HudState {
    s32 serial;
    s32 reserved4;
    s32 reserved8;
    s32 z;
    s32 heap_cur;
    s32 heap_end;
    struct HudTexCounts *counts;
    void *anim_defs;
    void *frame_refs;
    struct HudTexPage *image_pages;
    struct HudTexPage *palette_pages;
};
extern struct HudState mp_hud_bank_state __attribute__((section(".sdata")));
extern s32 mp_hud_upload_base[];
extern u32 mp_hud_upload_end;
extern void mp_relocate_hud_group(s32, s32);
extern void mp_send_image(s32, s32, s32, s32, s32, s32);

/* mp_upload_hud_bank: Resolve bank against base if needed. Upload its image pages now or queue
   them according to immediate, recording the GS block for each. */
void mp_upload_hud_bank(s32 bank, s32 base, s32 immediate)
{
    struct HudTexCounts *counts;
    s32 address;
    s32 bank_offset;
    s32 first;
    s32 end;
    s32 pageIndex;
    s32 page;
    s32 width_log2;
    s32 height_log2;
    s32 size;
    if (mp_hud_bank_state.counts->loaded[bank] == 0) {
        mp_relocate_hud_group(0, base);
        address = mp_hud_upload_base[0];
    } else {
        address = mp_hud_upload_base[0];
    }
    counts = mp_hud_bank_state.counts;
    bank_offset = bank << 2;
    first = bank == 0 ? 0 : counts->ends[bank - 1];
    pageIndex = first;
    end = *(s32 *)((u8 *)mp_hud_bank_state.counts + bank_offset + 0x34);
    do {
        for (; pageIndex < end; pageIndex++) {
            page = address >> 8;
            width_log2 = mp_hud_bank_state.image_pages[pageIndex].width_log2;
            height_log2 = mp_hud_bank_state.image_pages[pageIndex].height_log2;
            size = 1 << (width_log2 + height_log2);
            mp_send_image(mp_hud_bank_state.image_pages[pageIndex].source_address, page, 0x1B, width_log2,
                          height_log2, immediate);
            address += size * 4;
            mp_hud_bank_state.image_pages[pageIndex].gs_block_offset = page;
            mp_hud_upload_end = address;
        }
    } while (0);
}
/* localdecomp:end mp_upload_hud_bank */

/* localdecomp:start mp_init_hud_arena */
extern s32 mp_hud_arena_base[];
extern s32 mp_hud_arena_cursor_00284B00[2];
__asm__(".extern mp_hud_arena_cursor_00284B00, 16");
/* mp_init_hud_arena: Set the HUD allocation cursor and end pointer to span 0x64000 bytes
   starting at the reserved memory slot. */
void mp_init_hud_arena(void) {
    s32 base = mp_hud_arena_base[0];
    mp_hud_arena_cursor_00284B00[0] = base;
    mp_hud_arena_cursor_00284B00[1] = base + 0x64000;
}
/* localdecomp:end mp_init_hud_arena */
