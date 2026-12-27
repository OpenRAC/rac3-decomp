#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/hud_texture_tex0.h"
#include "structs/globals_save.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 396D48.c's earlier functions */

/* localdecomp:start func_00396E18 */
extern s32 texture_upload_count;
extern s32 vram_alloc_ptr;
extern struct HudFrameRefs *hud_frame_refs;
extern struct HudImagePages *hud_image_pages;
extern struct HudImagePages *hud_palette_pages;
extern s32 gs_frame_buffer_address[];
extern struct TextureUploadQueue texture_upload_queue[];
/* Returns the GS TEX0 register value for a HUD texture. A palette or image not yet in VRAM is
   given space there and queued for upload; at most 64 uploads are queued. */
unsigned long hud_texture_tex0(s32 texture) {
    struct HudFrameRefs *pair = (struct HudFrameRefs *)((texture << 2) + (s32)hud_frame_refs);
    struct HudImagePages *clut = &hud_palette_pages[(*(s16 *)&pair->unk_00)];
    struct HudImagePages *image = &hud_image_pages[pair->hud_image_page_index];
    s32 queued = 0;
    s32 buffer_width;
    s32 psm;
    unsigned long tex0, palette_bits;

    if (!clut->base || !image->base) {
        struct TextureUploadQueue *upload = &texture_upload_queue[texture_upload_count];
        *(void **)&upload->data = clut->w;
        upload->zero = 0;
        upload->clut_address = 0x3FF0;
        *(void **)&texture_upload_queue[texture_upload_count].clut = clut->w;
        upload->width = 5;
        upload->height = 5;
        upload->address = 0x3FF0;
    }
    if (!clut->base) {
        s32 vram_top = vram_alloc_ptr;
        clut->base = vram_top >> 8;
        vram_alloc_ptr = vram_top + 0x400;
        if (texture_upload_count < 64) {
            struct TextureUploadQueue *upload = &texture_upload_queue[texture_upload_count];
            *(void **)&upload->data = clut->w;
            upload->zero = 0;
            upload->clut_address = clut->base;
            queued = 1;
        }
    }
    if (!image->base) {
        s32 vram_top = vram_alloc_ptr;
        u8 log2_size;
        image->base = vram_top >> 8;
        log2_size = image->log2_height < image->width ? image->width : image->log2_height;
        vram_alloc_ptr = vram_top + (1 << (log2_size * 2));
        if (texture_upload_count < 64) {
            struct TextureUploadQueue *upload = &texture_upload_queue[texture_upload_count];
            *(void **)&texture_upload_queue[texture_upload_count].clut = image->w;
            upload->width = image->width;
            upload->height = image->log2_height;
            upload->address = image->base;
            queued = 1;
        }
    }
    if (queued) texture_upload_count++;
    buffer_width = image->width - 6;
    if (buffer_width < 0) buffer_width = 0;
    buffer_width = 1 << buffer_width;
    psm = image->base < (gs_frame_buffer_address[0] >> 8) ? 27 : 19;
    tex0 = image->base | ((unsigned long)buffer_width << 14) |
        ((unsigned long)psm << 20) | ((unsigned long)image->width << 26) |
        ((unsigned long)image->log2_height << 30);
    palette_bits = ((unsigned long)clut->base << 37) | (0x8000UL << 19);
    return tex0 | palette_bits | ((unsigned long)-1 << 63);
}
/* localdecomp:end func_00396E18 */
