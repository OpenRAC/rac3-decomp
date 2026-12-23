#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/hud_draw_sprite_gradient.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void hud_draw_sprite_gradient(s32, s32, s32, s32, s32, s32 *);
extern void hud_draw_sprite_region();
/* --- end of declarations from other files --- */

/* declarations of 397040.c's earlier functions */
extern u32 *packet_write_ptr;
extern s32 hud_draw_depth;
typedef struct { s16 a; s16 b; } HudTexPair;
typedef struct { s32 w; s32 pad; } HudImageWord;
extern s32 screen_offset_x;
extern s32 screen_offset_y;

typedef int u128_3925F0 __attribute__((mode(TI)));
extern u8 hud_sprite_giftag[];
extern HudTexPair *hud_frame_refs;
extern HudImageWord *hud_image_pages;
extern s32 packet_write_ptr_00397230;
extern s32 hud_draw_depth;
extern s32 screen_offset_x;
extern s32 screen_offset_y;
extern unsigned long hud_texture_tex0(s32);
/* localdecomp:start func_00397230 */
/* Draws a whole HUD texture as a w by h quad at (x, y), with a separate color for each corner:
   top left, top right, bottom left, bottom right. */
void hud_draw_sprite_gradient(s32 texture, s32 x, s32 y, s32 w, s32 h, s32 *colors) {
    HudTexPair *pair = (HudTexPair *)((texture << 2) + (s32)hud_frame_refs);
    u8 *image = (u8 *)&hud_image_pages[pair->b];
    s32 tex_width = 1 << image[6];
    s32 tex_height = 1 << image[7];
    u8 *dma_head;
    u8 *body;
    u8 *regs;
    *(s32 *)(packet_write_ptr_00397230 + 0) = 0x10000008;
    *(s32 *)(packet_write_ptr_00397230 + 4) = 0;
    *(s32 *)(packet_write_ptr_00397230 + 8) = 0;
    *(s32 *)(packet_write_ptr_00397230 + 0xC) = 0x50000008;
    dma_head = (u8 *)packet_write_ptr_00397230;
    packet_write_ptr_00397230 = (s32)dma_head + 0x10;
    *(u128_3925F0 *)(dma_head + 0x10) = *(u128_3925F0 *)hud_sprite_giftag;
    body = (u8 *)packet_write_ptr_00397230;
    regs = body + 0x10;
    packet_write_ptr_00397230 = (s32)regs;
    *(unsigned long *)(body + 0x10) = hud_texture_tex0(texture);
    *(unsigned long *)(regs + 8) = 0x15C;
    *(unsigned long *)(regs + 0x10) = colors[0];
    *(unsigned long *)(regs + 0x18) = 0;
    *(unsigned long *)(regs + 0x20) = (unsigned long)((x << 4) + screen_offset_x - 8) | ((unsigned long)((y << 4) + screen_offset_y - 8) << 16) | ((unsigned long)hud_draw_depth << 32);
    *(unsigned long *)(regs + 0x28) = colors[1];
    *(unsigned long *)(regs + 0x30) = tex_width << 4;
    *(unsigned long *)(regs + 0x38) = (unsigned long)(((x + w) << 4) + screen_offset_x - 8) | ((unsigned long)((y << 4) + screen_offset_y - 8) << 16) | ((unsigned long)hud_draw_depth << 32);
    *(unsigned long *)(regs + 0x40) = colors[2];
    *(unsigned long *)(regs + 0x48) = tex_height << 20;
    *(unsigned long *)(regs + 0x50) = (unsigned long)((x << 4) + screen_offset_x - 8) | ((unsigned long)(((y + h) << 4) + screen_offset_y - 8) << 16) | ((unsigned long)hud_draw_depth << 32);
    *(unsigned long *)(regs + 0x58) = colors[3];
    *(unsigned long *)(regs + 0x60) = (tex_height << 20) + (tex_width << 4);
    *(unsigned long *)(regs + 0x68) = (unsigned long)(((x + w) << 4) + screen_offset_x - 8) | ((unsigned long)(((y + h) << 4) + screen_offset_y - 8) << 16) | ((unsigned long)hud_draw_depth << 32);
    packet_write_ptr_00397230 = packet_write_ptr_00397230 + 0x70;
}
/* localdecomp:end func_00397230 */

/* localdecomp:start func_003974B8 */
extern u32 *packet_write_ptr;
extern unsigned long hud_texture_tex0_003974B8();
extern s32 screen_offset_x;
extern s32 screen_offset_y;
extern s32 hud_draw_depth;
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
