#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/hud_draw_sprite.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void hud_draw_sprite_gradient(s32, s32, s32, s32, s32, s32 *);
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void hud_draw_sprite();
extern void hud_draw_sprite_region();
typedef struct {
    u8 f0;
    u8 p1[0x37];
    u16 f38;
    u8 p3A[0x50];
    u16 f8A;
    u8 p8C[0xF0 - 0x8C];
} WeaponTableRow;
typedef struct { s16 a; s16 b; } HudTexPair;
typedef struct { s32 w; s32 pad; } HudImageWord;


typedef struct { s32 w; u8 pad[2]; u8 b6; u8 b7; } HudImageInfo;
extern HudTexPair *hud_frame_refs_00396C60;
extern HudImageInfo *hud_image_pages_00396C60;
extern u32 *front_dma_cursor;
extern unsigned long hud_texture_tex0_00396C60();
extern s32 front_screen_offset_x;
extern s32 front_screen_offset_y;
extern s32 front_hud_draw_depth;
/* localdecomp:start func_00396C60 */
extern u8 D_001D5EA4_00396C60;
extern s32 D_001D5E98_00396C60;
extern s32 front_hud_gauge_item;
extern s32 front_hud_gauge_widget_id;
extern u8 hero[];
extern u8 item_weapon_rows[];
extern s32 item_ammo[];
extern WeaponTableRow weapon_table[];
extern s32 func_00396A70(void);
extern void func_00393990(s32 id, s32 v);
extern void func_00396770();
extern void func_00397EF0();
extern s32 func_003967A0(void);
extern void func_00393CD8();
extern s32 func_00396658();
typedef struct { u8 p0[0x18]; void (*f18)(void *); u8 p1c[0x74]; } HudWidgetDraw;
extern HudWidgetDraw front_hud_widget_slots[];
extern s32 front_gui_hidden;
extern s32 front_letterbox_requested;
extern s32 front_hud_draw_depth_00396C60;
extern s32 front_hud_fade_level_timer;
extern s32 front_hud_fade_level;
extern s32 D_001D9E00_00396C60;
extern s32 game_mode;
typedef struct { s16 a; s16 b; } P_392108_00396C60;
typedef struct { s32 w; s32 pad; } W_392108_00396C60;
extern u8 front_hud_icon_lookup_failed;
extern P_392108_00396C60 *hud_frame_refs_00396C60b[];
extern W_392108_00396C60 *hud_image_pages_00396C60b[];
extern W_392108_00396C60 *hud_palette_pages[];

typedef struct { s32 w; u8 pad[2]; u8 b6; u8 b7; } W_392400_00396C60;
extern P_392108_00396C60 *hud_frame_refs_00396C60_00396C60;
extern W_392400_00396C60 *hud_image_pages_00396C60_00396C60;
extern u32 *front_dma_cursor_00396C60;
extern s32 hud_texture_tex0_00396C60_00396C60();
extern s32 front_screen_offset_x_00396C60;
extern s32 front_screen_offset_y_00396C60;
extern s32 front_hud_draw_depth_00396C60;
/* Draws a whole HUD texture as a w by h sprite with its top-left corner at (x, y), with the
   given alpha. */
void hud_draw_sprite(s32 texture, s32 x, s32 y, s32 w, s32 h, s32 alpha) {
    unsigned long *packet;
    P_392108_00396C60 *pair = (P_392108_00396C60 *)((texture << 2) + (s32)hud_frame_refs_00396C60_00396C60);
    W_392400_00396C60 *image = &hud_image_pages_00396C60_00396C60[pair->b];
    s32 tex_width = 1 << image->b6;
    s32 tex_height = 1 << image->b7;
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

typedef int u128_3925F0 __attribute__((mode(TI)));
extern u8 front_hud_sprite_giftag[];
extern HudTexPair *hud_frame_refs_00396E50;
extern HudImageWord *hud_image_pages_00396E50;
extern s32 front_dma_cursor_00396E50;
extern s32 front_hud_draw_depth;
extern s32 front_screen_offset_x;
extern s32 front_screen_offset_y;
extern unsigned long hud_texture_tex0(s32);
/* localdecomp:start func_00396E50 */
/* Draws a whole HUD texture as a w by h quad at (x, y) with a separate color for each corner:
   top left, top right, bottom left, bottom right. */
void hud_draw_sprite_gradient(s32 texture, s32 x, s32 y, s32 w, s32 h, s32 *colors) {
    HudTexPair *pair = (HudTexPair *)((texture << 2) + (s32)hud_frame_refs_00396E50);
    u8 *image = (u8 *)&hud_image_pages_00396E50[pair->b];
    s32 tex_width = 1 << image[6];
    s32 tex_height = 1 << image[7];
    u8 *dma_head;
    u8 *body;
    u8 *regs;
    *(s32 *)(front_dma_cursor_00396E50 + 0) = 0x10000008;
    *(s32 *)(front_dma_cursor_00396E50 + 4) = 0;
    *(s32 *)(front_dma_cursor_00396E50 + 8) = 0;
    *(s32 *)(front_dma_cursor_00396E50 + 0xC) = 0x50000008;
    dma_head = (u8 *)front_dma_cursor_00396E50;
    front_dma_cursor_00396E50 = (s32)dma_head + 0x10;
    *(u128_3925F0 *)(dma_head + 0x10) = *(u128_3925F0 *)front_hud_sprite_giftag;
    body = (u8 *)front_dma_cursor_00396E50;
    regs = body + 0x10;
    front_dma_cursor_00396E50 = (s32)regs;
    *(unsigned long *)(body + 0x10) = hud_texture_tex0(texture);
    *(unsigned long *)(regs + 8) = 0x15C;
    *(unsigned long *)(regs + 0x10) = colors[0];
    *(unsigned long *)(regs + 0x18) = 0;
    *(unsigned long *)(regs + 0x20) = (unsigned long)((x << 4) + front_screen_offset_x - 8) | ((unsigned long)((y << 4) + front_screen_offset_y - 8) << 16) | ((unsigned long)front_hud_draw_depth << 32);
    *(unsigned long *)(regs + 0x28) = colors[1];
    *(unsigned long *)(regs + 0x30) = tex_width << 4;
    *(unsigned long *)(regs + 0x38) = (unsigned long)(((x + w) << 4) + front_screen_offset_x - 8) | ((unsigned long)((y << 4) + front_screen_offset_y - 8) << 16) | ((unsigned long)front_hud_draw_depth << 32);
    *(unsigned long *)(regs + 0x40) = colors[2];
    *(unsigned long *)(regs + 0x48) = tex_height << 20;
    *(unsigned long *)(regs + 0x50) = (unsigned long)((x << 4) + front_screen_offset_x - 8) | ((unsigned long)(((y + h) << 4) + front_screen_offset_y - 8) << 16) | ((unsigned long)front_hud_draw_depth << 32);
    *(unsigned long *)(regs + 0x58) = colors[3];
    *(unsigned long *)(regs + 0x60) = (tex_height << 20) + (tex_width << 4);
    *(unsigned long *)(regs + 0x68) = (unsigned long)(((x + w) << 4) + front_screen_offset_x - 8) | ((unsigned long)(((y + h) << 4) + front_screen_offset_y - 8) << 16) | ((unsigned long)front_hud_draw_depth << 32);
    front_dma_cursor_00396E50 = front_dma_cursor_00396E50 + 0x70;
}
/* localdecomp:end func_00396E50 */

extern u32 *front_dma_cursor;
extern unsigned long hud_texture_tex0_003970D8();
extern s32 front_screen_offset_x;
extern s32 front_screen_offset_y;
extern s32 front_hud_draw_depth;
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
