#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/get_frame_texture.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 396838.c's earlier functions */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);

/* localdecomp:start func_00396A38 */
/* from rac2-decomp's func_0028E640 */
typedef struct { s32 addr; u16 base; u8 w; u8 h; } HudTextureEntry;
typedef struct { s32 data; s16 f4; u16 f6; s32 clut; u8 tw; u8 th; u16 fE; } HudTextureUpload;
extern HudTextureUpload texture_upload_queue[];
extern s16 *hud_frame_refs;
extern HudTextureEntry *hud_image_pages;
extern HudTextureEntry *hud_palette_pages;
extern s32 texture_upload_count;
extern s32 front_vram_next_free;
extern s32 gs_frame_buffer_address[];
/* Returns the GS TEX0 register value for a HUD texture. A palette or image not yet in VRAM is
   given space there and queued for upload; at most 64 uploads are queued. */
unsigned long hud_texture_tex0(s32 texture) {
    s16 *pair = (s16 *)((texture << 2) + (s32)hud_frame_refs);
    HudTextureEntry *palette = hud_palette_pages + pair[0];
    HudTextureEntry *image = hud_image_pages + pair[1];
    s32 queued = 0;
    s32 buffer_width, psm;
    unsigned long tex0, palette_bits;
    if (!palette->base || !image->base) {
        HudTextureUpload *upload = texture_upload_queue + texture_upload_count;
        upload->data = palette->addr;
        upload->f4 = 0;
        upload->f6 = 0x3FF0;
        texture_upload_queue[texture_upload_count].clut = palette->addr;
        upload->tw = 5;
        upload->th = 5;
        upload->fE = 0x3FF0;
    }
    if (!palette->base) {
        palette->base = front_vram_next_free >> 8;
        front_vram_next_free = front_vram_next_free + 0x400;
        if (texture_upload_count < 64) {
            HudTextureUpload *upload = texture_upload_queue + texture_upload_count;
            queued = 1;
            upload->data = palette->addr;
            upload->f4 = 0;
            upload->f6 = palette->base;
        }
    }
    if (!image->base) {
        s32 vram_top = front_vram_next_free;
        u8 log2_size;
        image->base = vram_top >> 8;
        log2_size = image->h < image->w ? image->w : image->h;
        front_vram_next_free = vram_top + (1 << (log2_size * 2));
        if (texture_upload_count < 64) {
            HudTextureUpload *upload = texture_upload_queue + texture_upload_count;
            queued = 1;
            texture_upload_queue[texture_upload_count].clut = image->addr;
            upload->tw = image->w;
            upload->th = image->h;
            upload->fE = image->base;
        }
    }
    if (queued) texture_upload_count++;
    buffer_width = image->w - 6;
    if (buffer_width < 0) buffer_width = 0;
    buffer_width = 1 << buffer_width;
    psm = 0x13;
    if (image->base < (gs_frame_buffer_address[0] >> 8)) psm = 0x1B;
    tex0 = image->base | ((unsigned long)buffer_width << 14);
    tex0 |= (unsigned long)psm << 20;
    tex0 |= (unsigned long)image->w << 26;
    tex0 |= (unsigned long)image->h << 30;
    palette_bits = (unsigned long)palette->base << 37;
    palette_bits |= (unsigned long)0x8000 << 19;
    tex0 |= palette_bits;
    return tex0 | 0x8000000000000000UL;
}
/* localdecomp:end func_00396A38 */
