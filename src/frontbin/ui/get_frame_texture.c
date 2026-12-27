#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/get_frame_texture.h"
#include "structs/globals_save.h"
#include "structs/globals_ui.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 396838.c's earlier functions */

/* localdecomp:start func_00396A38 */
/* from rac2-decomp's func_0028E640 */
extern struct TextureUploadQueue texture_upload_queue[];
extern s16 *hud_frame_refs;
extern struct HudImagePages *hud_image_pages;
extern struct HudImagePages *hud_palette_pages;
extern s32 texture_upload_count;
extern s32 front_vram_next_free;
extern s32 gs_frame_buffer_address[];
/* Returns the GS TEX0 register value for a HUD texture. A palette or image not yet in VRAM is
   given space there and queued for upload; at most 64 uploads are queued. */
unsigned long hud_texture_tex0(s32 texture) {
    s16 *pair = (s16 *)((texture << 2) + (s32)hud_frame_refs);
    struct HudImagePages *palette = hud_palette_pages + pair[0];
    struct HudImagePages *image = hud_image_pages + pair[1];
    s32 queued = 0;
    s32 buffer_width, psm;
    unsigned long tex0, palette_bits;
    if (!palette->base || !image->base) {
        struct TextureUploadQueue *upload = texture_upload_queue + texture_upload_count;
        upload->data = (s32)palette->w;
        upload->zero = 0;
        upload->clut_address = 0x3FF0;
        texture_upload_queue[texture_upload_count].clut = (s32)palette->w;
        upload->width = 5;
        upload->height = 5;
        upload->address = 0x3FF0;
    }
    if (!palette->base) {
        palette->base = front_vram_next_free >> 8;
        front_vram_next_free = front_vram_next_free + 0x400;
        if (texture_upload_count < 64) {
            struct TextureUploadQueue *upload = texture_upload_queue + texture_upload_count;
            queued = 1;
            upload->data = (s32)palette->w;
            upload->zero = 0;
            upload->clut_address = palette->base;
        }
    }
    if (!image->base) {
        s32 vram_top = front_vram_next_free;
        u8 log2_size;
        image->base = vram_top >> 8;
        log2_size = image->log2_height < image->width ? image->width : image->log2_height;
        front_vram_next_free = vram_top + (1 << (log2_size * 2));
        if (texture_upload_count < 64) {
            struct TextureUploadQueue *upload = texture_upload_queue + texture_upload_count;
            queued = 1;
            texture_upload_queue[texture_upload_count].clut = (s32)image->w;
            upload->width = image->width;
            upload->height = image->log2_height;
            upload->address = image->base;
        }
    }
    if (queued) texture_upload_count++;
    buffer_width = image->width - 6;
    if (buffer_width < 0) buffer_width = 0;
    buffer_width = 1 << buffer_width;
    psm = 0x13;
    if (image->base < (gs_frame_buffer_address[0] >> 8)) psm = 0x1B;
    tex0 = image->base | ((unsigned long)buffer_width << 14);
    tex0 |= (unsigned long)psm << 20;
    tex0 |= (unsigned long)image->width << 26;
    tex0 |= (unsigned long)image->log2_height << 30;
    palette_bits = (unsigned long)palette->base << 37;
    palette_bits |= (unsigned long)0x8000 << 19;
    tex0 |= palette_bits;
    return tex0 | 0x8000000000000000UL;
}
/* localdecomp:end func_00396A38 */
