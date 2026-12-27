#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/hud_draw_sprite.h"
#include "structs/frontbin_records.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/globals_ui.h"
#include "structs/weapon.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */


extern void hud_draw_sprite_gradient(s32, s32, s32, s32, s32, struct HudDrawSpriteColors2 *);

/* declarations carried from the file this was cut from */
extern void hud_draw_sprite();
extern void hud_draw_sprite_region();


extern s32 front_screen_offset_x;
extern s32 front_screen_offset_y;
extern s32 front_hud_draw_depth;
/* localdecomp:start func_00396C60 */
extern s32 front_hud_draw_depth_00396C60;

extern struct HudFrameRefs *hud_frame_refs_00396C60_00396C60;
extern struct HudImagePages *hud_image_pages_00396C60_00396C60;
extern u32 *front_dma_cursor_00396C60;
extern s32 hud_texture_tex0_00396C60_00396C60();
extern s32 front_screen_offset_x_00396C60;
extern s32 front_screen_offset_y_00396C60;
/* Draws a whole HUD texture as a w by h sprite with its top-left corner at (x, y), with the
   given alpha. */
void hud_draw_sprite(s32 texture, s32 x, s32 y, s32 w, s32 h, s32 alpha) {
    unsigned long *packet;
    struct HudFrameRefs *pair = (struct HudFrameRefs *)((texture << 2) + (s32)hud_frame_refs_00396C60_00396C60);
    struct HudImagePages *image = &hud_image_pages_00396C60_00396C60[pair->hud_image_page_index];
    s32 tex_width = 1 << image->width;
    s32 tex_height = 1 << image->log2_height;
    front_dma_cursor_00396C60[0] = 0x10000005;
    front_dma_cursor_00396C60[1] = 0;
    front_dma_cursor_00396C60[2] = 0;
    front_dma_cursor_00396C60[3] = 0x50000005;
    packet = (unsigned long *)(front_dma_cursor_00396C60 + 4);
    front_dma_cursor_00396C60 = (u32 *)packet;
    packet[0] = 0xE800UL << 47 | 0x8001;
    packet[1] = 0x5353106;
    packet[2] = hud_texture_tex0_00396C60_00396C60(texture);
    packet[3] = 0x156;
    packet[4] = ((long)alpha << 24) | 0x7F7F7F;
    packet[5] = 0;
    packet[6] = (unsigned long)((x * 16 + front_screen_offset_x_00396C60 - 8) | ((long)(y * 16 + front_screen_offset_y_00396C60 - 8) << 16)) | ((long)front_hud_draw_depth_00396C60 << 32);
    packet[7] = (tex_height << 20) + (tex_width << 4);
    packet[8] = (unsigned long)(((x + w) * 16 + front_screen_offset_x_00396C60 - 8) | ((long)((y + h) * 16 + front_screen_offset_y_00396C60 - 8) << 16)) | ((long)front_hud_draw_depth_00396C60 << 32);
    packet[9] = 0;
    front_dma_cursor_00396C60 += 0x14;
}
/* localdecomp:end func_00396C60 */

extern u8 front_hud_sprite_giftag[];
extern struct HudFrameRefs *hud_frame_refs_00396E50;
extern struct HudImagePages *hud_image_pages_00396E50;
extern s32 front_dma_cursor_00396E50;
extern unsigned long hud_texture_tex0(s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} HudDrawSpriteDmaHead;


/* localdecomp:start func_00396E50 */
/* Draws a whole HUD texture as a w by h quad at (x, y) with a separate color for each corner:
   top left, top right, bottom left, bottom right. */
void hud_draw_sprite_gradient(s32 texture, s32 x, s32 y, s32 w, s32 h, struct HudDrawSpriteColors2 *colors) {
    struct HudFrameRefs *pair = (struct HudFrameRefs *)((texture << 2) + (s32)hud_frame_refs_00396E50);
    u8 *image = (u8 *)&hud_image_pages_00396E50[pair->hud_image_page_index];
    s32 tex_width = 1 << image[6];
    s32 tex_height = 1 << image[7];
    HudDrawSpriteDmaHead *dma_head;
    struct FrontDmaCursor *body;
    struct HudDrawSpriteRegs2 *regs;
    *(s32 *)&((FrontDmaCursorData *)front_dma_cursor_00396E50)->unk_00 = 0x10000008;
    *(s32 *)&((FrontDmaCursorData *)front_dma_cursor_00396E50)->unk_04 = 0;
    *(s32 *)&((FrontDmaCursorData *)front_dma_cursor_00396E50)->unk_08 = 0;
    *(s32 *)&((FrontDmaCursorData *)front_dma_cursor_00396E50)->unk_0C = 0x50000008;
    dma_head = (u8 *)front_dma_cursor_00396E50;
    front_dma_cursor_00396E50 = (s32)dma_head + 0x10;
    *(vu0_q *)&dma_head->unk_10 = *(vu0_q *)front_hud_sprite_giftag;
    body = (struct FrontDmaCursor *)front_dma_cursor_00396E50;
    regs = &body->unk_10;
    front_dma_cursor_00396E50 = (s32)regs;
    body->unk_10 = hud_texture_tex0(texture);
    regs->unk_08 = 0x15C;
    *(unsigned long *)&regs->unk_10 = colors->unk_00;
    regs->unk_18 = 0;
    regs->unk_20 = (unsigned long)((x << 4) + front_screen_offset_x - 8) | ((unsigned long)((y << 4) + front_screen_offset_y - 8) << 16) | ((unsigned long)front_hud_draw_depth << 32);
    *(unsigned long *)&regs->unk_28 = colors->unk_04;
    *(unsigned long *)&regs->unk_30 = tex_width << 4;
    regs->unk_38 = (unsigned long)(((x + w) << 4) + front_screen_offset_x - 8) | ((unsigned long)((y << 4) + front_screen_offset_y - 8) << 16) | ((unsigned long)front_hud_draw_depth << 32);
    *(unsigned long *)&regs->unk_40 = colors->unk_08;
    *(unsigned long *)&regs->unk_48 = tex_height << 20;
    regs->unk_50 = (unsigned long)((x << 4) + front_screen_offset_x - 8) | ((unsigned long)(((y + h) << 4) + front_screen_offset_y - 8) << 16) | ((unsigned long)front_hud_draw_depth << 32);
    *(unsigned long *)&regs->unk_58 = colors->unk_0C;
    regs->unk_60 = (tex_height << 20) + (tex_width << 4);
    *(unsigned long *)&regs->unk_68 = (unsigned long)(((x + w) << 4) + front_screen_offset_x - 8) | ((unsigned long)(((y + h) << 4) + front_screen_offset_y - 8) << 16) | ((unsigned long)front_hud_draw_depth << 32);
    front_dma_cursor_00396E50 = front_dma_cursor_00396E50 + 0x70;
}
/* localdecomp:end func_00396E50 */

/* localdecomp:start func_003970D8 */
extern u32 *front_dma_cursor_003970D8;
extern s32 hud_texture_tex0_003970D8_003970D8();
extern s32 front_screen_offset_x_003970D8;
extern s32 front_screen_offset_y_003970D8;
extern s32 front_hud_draw_depth_003970D8;
/* Draws the top-left w by h texels of a HUD texture at (x, y) without scaling, with the given
   alpha. */
void hud_draw_sprite_region(s32 texture, s32 x, s32 y, s32 w, s32 h, s32 alpha) {
    unsigned long *packet;
    front_dma_cursor_003970D8[0] = 0x10000005;
    front_dma_cursor_003970D8[1] = 0;
    front_dma_cursor_003970D8[2] = 0;
    front_dma_cursor_003970D8[3] = 0x50000005;
    packet = (unsigned long *)(front_dma_cursor_003970D8 + 4);
    front_dma_cursor_003970D8 = (u32 *)packet;
    packet[0] = 0xE800UL << 47 | 0x8001;
    packet[1] = 0x5353106;
    packet[2] = hud_texture_tex0_003970D8_003970D8(texture);
    packet[3] = 0x156;
    packet[4] = ((long)alpha << 24) | 0x7F7F7F;
    packet[5] = 0;
    packet[6] = (unsigned long)((x * 16 + front_screen_offset_x_003970D8 - 8) | ((long)(y * 16 + front_screen_offset_y_003970D8 - 8) << 16)) | ((long)front_hud_draw_depth_003970D8 << 32);
    packet[7] = (h << 20) + (w << 4);
    packet[8] = (unsigned long)(((x + w) * 16 + front_screen_offset_x_003970D8 - 8) | ((long)((y + h) * 16 + front_screen_offset_y_003970D8 - 8) << 16)) | ((long)front_hud_draw_depth_003970D8 << 32);
    packet[9] = 0;
    front_dma_cursor_003970D8 += 0x14;
}
/* localdecomp:end func_003970D8 */
