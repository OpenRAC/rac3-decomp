#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/fonts_upload.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void font_select(s32);
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0038E2B0 */
__asm__(".extern D_001D5B34, 4");
__asm__(".extern D_001D5B38, 4");
__asm__(".extern D_001D5B3C, 4");
__asm__(".extern D_001D5B30, 4");
__asm__(".extern D_001D55E8, 4");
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
extern s32 frame_counter_total;
extern s32 font_upload_stamp;
extern u8 *font_active_pages;
extern u8 *font_active_palettes;
extern s32 font_upload_dirty;
extern s32 font_current_index;
extern s32 font_palette_handles[][16];
extern s32 font_page_handles[][16];
extern s32 upload_palette(s32 a, s32 b);
extern s32 upload_texture(s32, s32, s32, s32);
/* Uploads both fonts' palettes and textures and records their handles, then reselects the
   current font. Does nothing if the handles are already up to date for the current `frame_counter_total`
   count. */
void font_textures_upload(void) {
    s32 font, j;
    s32 uploaded_stamp = font_upload_stamp;
    s32 current_stamp = frame_counter_total;
    if (uploaded_stamp == current_stamp && font_active_pages && font_active_palettes && font_upload_dirty == 0) return;
    font_upload_stamp = current_stamp;
    font_upload_dirty = 0;
    for (font = 0; font < 2; font++) {
        for (j = 0; j < font_headers[font]->n0; j++) {
            font_palette_handles[font][j] = upload_palette((s32)font_headers[font] + font_headers[font]->o90[j],
                (font_headers[font]->k30[j] == 0x14) ? 0x14 : 0x13);
        }
        for (j = 0; j < font_headers[font]->n1; j++) {
            font_page_handles[font][j] = upload_texture((s32)font_headers[font] + font_headers[font]->oD0[j],
                font_headers[font]->pt[j].x, font_headers[font]->pt[j].y,
                (font_headers[font]->k40[j] == 0x14) ? 0x14 : 0x13);
        }
    }
    font_select(font_current_index);
}
/* localdecomp:end func_0038E2B0 */
