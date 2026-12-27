#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/hud_draw_sprite_gradient.h"
#include "structs/boot_elf_records.h"
#include "vu0.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"
#include "structs/render_types.h"
#include "structs/network_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void hud_draw_sprite_region();
/* --- end of declarations from other files --- */

extern void hud_draw_sprite_gradient(s32, s32, s32, s32, s32, struct HudDrawSpriteColors *);

/* declarations of 397040.c's earlier functions */
extern u32 *packet_write_ptr;
extern s32 hud_draw_depth;
extern s32 screen_offset_x;
extern s32 screen_offset_y;

extern u8 hud_sprite_giftag[];
extern struct HudFrameRefs *hud_frame_refs;
extern struct HudImagePages *hud_image_pages;
extern s32 packet_write_ptr_00397230;
extern unsigned long hud_texture_tex0(s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} HudDrawSpriteGradientDmaHead;


/* localdecomp:start func_00397230 */
/* Draws a whole HUD texture as a w by h quad at (x, y), with a separate color for each corner:
   top left, top right, bottom left, bottom right. */
void hud_draw_sprite_gradient(s32 texture, s32 x, s32 y, s32 w, s32 h, struct HudDrawSpriteColors *colors) {
    struct HudFrameRefs *pair = (struct HudFrameRefs *)((texture << 2) + (s32)hud_frame_refs);
    u8 *image = (u8 *)&hud_image_pages[pair->hud_image_page_index];
    s32 tex_width = 1 << image[6];
    s32 tex_height = 1 << image[7];
    HudDrawSpriteGradientDmaHead *dma_head;
    struct PacketWritePtrRecord *body;
    struct HudDrawSpriteRegs *regs;
    *(s32 *)&((DmaTag *)packet_write_ptr_00397230)->a = 0x10000008;
    *(s32 *)&((DmaTag *)packet_write_ptr_00397230)->b = 0;
    *(s32 *)&((DmaTag *)packet_write_ptr_00397230)->c = 0;
    *(s32 *)&((DmaTag *)packet_write_ptr_00397230)->d = 0x50000008;
    dma_head = (u8 *)packet_write_ptr_00397230;
    packet_write_ptr_00397230 = (s32)dma_head + 0x10;
    *(vu0_q *)&dma_head->unk_10 = *(vu0_q *)hud_sprite_giftag;
    body = (struct PacketWritePtrRecord *)packet_write_ptr_00397230;
    regs = &body->unk_10;
    packet_write_ptr_00397230 = (s32)regs;
    body->unk_10 = hud_texture_tex0(texture);
    regs->unk_08 = 0x15C;
    *(unsigned long *)&regs->unk_10 = colors->unk_00;
    regs->unk_18 = 0;
    regs->unk_20 = (unsigned long)((x << 4) + screen_offset_x - 8) | ((unsigned long)((y << 4) + screen_offset_y - 8) << 16) | ((unsigned long)hud_draw_depth << 32);
    *(unsigned long *)&regs->unk_28 = colors->unk_04;
    *(unsigned long *)&regs->unk_30 = tex_width << 4;
    regs->unk_38 = (unsigned long)(((x + w) << 4) + screen_offset_x - 8) | ((unsigned long)((y << 4) + screen_offset_y - 8) << 16) | ((unsigned long)hud_draw_depth << 32);
    *(unsigned long *)&regs->unk_40 = colors->unk_08;
    *(unsigned long *)&regs->unk_48 = tex_height << 20;
    regs->unk_50 = (unsigned long)((x << 4) + screen_offset_x - 8) | ((unsigned long)(((y + h) << 4) + screen_offset_y - 8) << 16) | ((unsigned long)hud_draw_depth << 32);
    *(unsigned long *)&regs->unk_58 = colors->unk_0C;
    regs->unk_60 = (tex_height << 20) + (tex_width << 4);
    *(unsigned long *)&regs->unk_68 = (unsigned long)(((x + w) << 4) + screen_offset_x - 8) | ((unsigned long)(((y + h) << 4) + screen_offset_y - 8) << 16) | ((unsigned long)hud_draw_depth << 32);
    packet_write_ptr_00397230 = packet_write_ptr_00397230 + 0x70;
}
/* localdecomp:end func_00397230 */

/* localdecomp:start func_003974B8 */
extern unsigned long hud_texture_tex0_003974B8();
/* Draws the top-left w by h texels of a HUD texture at (x, y) without scaling, with the given
   alpha. */
void hud_draw_sprite_region(s32 texture, s32 x, s32 y, s32 w, s32 h, s32 alpha) {
    unsigned long *packet;
    packet_write_ptr[0] = 0x10000005;
    packet_write_ptr[1] = 0;
    packet_write_ptr[2] = 0;
    packet_write_ptr[3] = 0x50000005;
    packet = (unsigned long *)(packet_write_ptr + 4);
    packet_write_ptr = (u32 *)packet;
    packet[0] = 0xE800UL << 47 | 0x8001;
    packet[1] = 0x5353106;
    packet[2] = hud_texture_tex0_003974B8(texture);
    packet[3] = 0x156;
    packet[4] = ((long)alpha << 24) | 0x7F7F7F;
    packet[5] = 0;
    packet[6] = (unsigned long)((x * 16 + screen_offset_x - 8) | ((long)(y * 16 + screen_offset_y - 8) << 16)) | ((long)hud_draw_depth << 32);
    packet[7] = (h << 20) + (w << 4);
    packet[8] = (unsigned long)(((x + w) * 16 + screen_offset_x - 8) | ((long)((y + h) * 16 + screen_offset_y - 8) << 16)) | ((long)hud_draw_depth << 32);
    packet[9] = 0;
    packet_write_ptr += 0x14;
}
/* localdecomp:end func_003974B8 */
