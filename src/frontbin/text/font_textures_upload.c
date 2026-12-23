#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/text/font_textures_upload.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

typedef struct { s16 x; s16 y; } FontPageSize;
typedef struct {
    u8 n0; u8 n1; u8 p2[0x2E];
    u8 k30[0x10];
    u8 k40[0x10];
    FontPageSize pt[0x10];
    s32 o90[0x10];
    s32 oD0[0x10];
} FontHeader;
extern FontHeader *font_headers[2];
extern s32 frame_counter;
extern s32 font_upload_stamp;
extern u8 *font_active_pages;
extern u8 *font_active_palettes;
extern s32 font_upload_dirty;
extern s32 font_current_index;
extern s32 font_palette_handles[][16];
extern s32 font_page_handles[][16];
extern s32 upload_palette(s32 a, s32 b);
extern s32 upload_texture(s32, s32, s32, s32);
/* localdecomp:start func_0038DED0 */
/* from boot_elf's twin func_0038E2B0 */
__asm__(".extern D_001D5B34, 4");
__asm__(".extern D_001D5B38, 4");
__asm__(".extern D_001D5B3C, 4");
__asm__(".extern D_001D5B30, 4");
__asm__(".extern D_001D55E8, 4");
extern void font_select(s32);
/* Uploads the palettes and textures of both fonts to video memory, records their block numbers
   and reselects the current font. Does nothing when this was already done for the current value
   of `frame_counter`. */
void font_textures_upload(void) {
    s32 i, j;
    s32 uploaded_stamp = font_upload_stamp;
    s32 current_stamp = frame_counter;
    if (uploaded_stamp == current_stamp && font_active_pages && font_active_palettes && font_upload_dirty == 0) return;
    font_upload_stamp = current_stamp;
    font_upload_dirty = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < font_headers[i]->n0; j++) {
            font_palette_handles[i][j] = upload_palette((s32)font_headers[i] + font_headers[i]->o90[j],
                (font_headers[i]->k30[j] == 0x14) ? 0x14 : 0x13);
        }
        for (j = 0; j < font_headers[i]->n1; j++) {
            font_page_handles[i][j] = upload_texture((s32)font_headers[i] + font_headers[i]->oD0[j],
                font_headers[i]->pt[j].x, font_headers[i]->pt[j].y,
                (font_headers[i]->k40[j] == 0x14) ? 0x14 : 0x13);
        }
    }
    font_select(font_current_index);
}
/* localdecomp:end func_0038DED0 */
