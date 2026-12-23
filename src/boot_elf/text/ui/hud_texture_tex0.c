#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/hud_texture_tex0.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 396D48.c's earlier functions */
typedef struct { s16 a; s16 b; } HudTexPair;

/* localdecomp:start func_00396E18 */
typedef struct {
    void *data;
    u16 vram_block;
    u8 log2_width;
    u8 log2_height;
} HudTextureEntry;
typedef struct {
    void *clut;
    u16 zero;
    u16 clutAddress;
    void *image;
    u8 width;
    u8 height;
    u16 address;
} HudTextureUpload;
extern s32 texture_upload_count;
extern s32 vram_alloc_ptr;
extern HudTexPair *hud_frame_refs;
extern HudTextureEntry *hud_image_pages;
extern HudTextureEntry *hud_palette_pages;
extern s32 gs_frame_buffer_address[];
extern HudTextureUpload texture_upload_queue[];
/* Returns the GS TEX0 register value for a HUD texture. A palette or image not yet in VRAM is
   given space there and queued for upload; at most 64 uploads are queued. */
unsigned long hud_texture_tex0(s32 texture) {
    HudTexPair *pair = (HudTexPair *)((texture << 2) + (s32)hud_frame_refs);
    HudTextureEntry *clut = &hud_palette_pages[pair->a];
    HudTextureEntry *image = &hud_image_pages[pair->b];
    s32 queued = 0;
    s32 buffer_width;
    s32 psm;
    unsigned long tex0, palette_bits;

    if (!clut->vram_block || !image->vram_block) {
        HudTextureUpload *upload = &texture_upload_queue[texture_upload_count];
        upload->clut = clut->data;
        upload->zero = 0;
        upload->clutAddress = 0x3FF0;
        texture_upload_queue[texture_upload_count].image = clut->data;
        upload->width = 5;
        upload->height = 5;
        upload->address = 0x3FF0;
    }
    if (!clut->vram_block) {
        s32 vram_top = vram_alloc_ptr;
        clut->vram_block = vram_top >> 8;
        vram_alloc_ptr = vram_top + 0x400;
        if (texture_upload_count < 64) {
            HudTextureUpload *upload = &texture_upload_queue[texture_upload_count];
            upload->clut = clut->data;
            upload->zero = 0;
            upload->clutAddress = clut->vram_block;
            queued = 1;
        }
    }
    if (!image->vram_block) {
        s32 vram_top = vram_alloc_ptr;
        u8 log2_size;
        image->vram_block = vram_top >> 8;
        log2_size = image->log2_height < image->log2_width ? image->log2_width : image->log2_height;
        vram_alloc_ptr = vram_top + (1 << (log2_size * 2));
        if (texture_upload_count < 64) {
            HudTextureUpload *upload = &texture_upload_queue[texture_upload_count];
            texture_upload_queue[texture_upload_count].image = image->data;
            upload->width = image->log2_width;
            upload->height = image->log2_height;
            upload->address = image->vram_block;
            queued = 1;
        }
    }
    if (queued) texture_upload_count++;
    buffer_width = image->log2_width - 6;
    if (buffer_width < 0) buffer_width = 0;
    buffer_width = 1 << buffer_width;
    psm = image->vram_block < (gs_frame_buffer_address[0] >> 8) ? 27 : 19;
    tex0 = image->vram_block | ((unsigned long)buffer_width << 14) |
        ((unsigned long)psm << 20) | ((unsigned long)image->log2_width << 26) |
        ((unsigned long)image->log2_height << 30);
    palette_bits = ((unsigned long)clut->vram_block << 37) | (0x8000UL << 19);
    return tex0 | palette_bits | ((unsigned long)-1 << 63);
}
/* localdecomp:end func_00396E18 */
