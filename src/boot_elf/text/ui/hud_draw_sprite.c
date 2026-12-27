#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/hud_draw_sprite.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/pad.h"
#include "structs/globals_ui.h"
#include "structs/weapon.h"
#include "structs/hero_types.h"
#include "structs/text_types.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void hud_draw_sprite();
/* --- end of declarations from other files --- */

/* declarations of 38E1F8.c's earlier functions (tools/port_from_us.py) */
extern u32 *packet_write_ptr;
extern u8 gfx_clear_packet_ref[], gfx_clear_packet_copy_ref[];
s32 hud_anim_find(s32);
extern s32 hud_draw_depth;

/* localdecomp:start func_00397040 */
extern struct HudFrameRefs *hud_frame_refs;
extern struct HudImagePages *hud_image_pages;
extern unsigned long hud_texture_tex0();
extern s32 screen_offset_x;
extern s32 screen_offset_y;
/* Draws a whole HUD texture as a w by h sprite with its top-left corner at (x, y), with the
   given alpha. */
void hud_draw_sprite(s32 texture, s32 x, s32 y, s32 w, s32 h, s32 alpha) {
    unsigned long *packet;
    struct HudFrameRefs *pair = (struct HudFrameRefs *)((texture << 2) + (s32)hud_frame_refs);
    struct HudImagePages *image = &hud_image_pages[pair->hud_image_page_index];
    s32 tex_width = 1 << image->width;
    s32 tex_height = 1 << image->log2_height;
    packet_write_ptr[0] = 0x10000005;
    packet_write_ptr[1] = 0;
    packet_write_ptr[2] = 0;
    packet_write_ptr[3] = 0x50000005;
    packet = (unsigned long *)(packet_write_ptr + 4);
    packet_write_ptr = (u32 *)packet;
    packet[0] = 0xE800UL << 47 | 0x8001;
    packet[1] = 0x5353106;
    packet[2] = hud_texture_tex0(texture);
    packet[3] = 0x156;
    packet[4] = ((long)alpha << 24) | 0x7F7F7F;
    packet[5] = 0;
    packet[6] = (unsigned long)((x * 16 + screen_offset_x - 8) | ((long)(y * 16 + screen_offset_y - 8) << 16)) | ((long)hud_draw_depth << 32);
    packet[7] = (tex_height << 20) + (tex_width << 4);
    packet[8] = (unsigned long)(((x + w) * 16 + screen_offset_x - 8) | ((long)((y + h) * 16 + screen_offset_y - 8) << 16)) | ((long)hud_draw_depth << 32);
    packet[9] = 0;
    packet_write_ptr += 0x14;
}
/* localdecomp:end func_00397040 */
