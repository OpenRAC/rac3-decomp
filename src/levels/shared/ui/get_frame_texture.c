#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/shared/ui/get_frame_texture.h"

typedef struct {
    u32 data;
    u16 vram_block;
    u8 log2_width;
    u8 log2_height;
} HudTextureEntry;
typedef struct {
    u32 palette;
    s16 zero;
    s16 paletteAddress;
    u32 image;
    u8 width;
    u8 height;
    s16 imageAddress;
} HudTextureUpload;
typedef struct { s32 w0; s32 w4; u8 p8[0x38]; } MpVramLayoutView;

/* localdecomp:start func_L39_0059C910 */
extern s32 *hud_frame_refs_mp;
extern HudTextureEntry *hud_image_pages_mp;
extern HudTextureEntry *hud_palette_pages_mp;
extern s32 texture_upload_count_mp;
extern HudTextureUpload texture_upload_queue_mp[];
extern s32 vram_alloc_next_mp;
extern s32 vram_alloc_next_mp_sda;

extern MpVramLayoutView mp_vram_layout;

/* Returns the GS TEX0 register value for a HUD texture. A palette or image not yet in VRAM is
   given space there and queued for upload; at most 64 uploads are queued. */
unsigned long func_L39_0059C910(int texture)
{
    int queued = 0;
    short *pair = (short *)((texture << 2) + (u32)hud_frame_refs_mp);
    HudTextureEntry *palette = hud_palette_pages_mp + pair[0];
    HudTextureEntry *image = hud_image_pages_mp + pair[1];
    int buffer_width, psm;
    unsigned long result;
    unsigned long palette_bits;

    if (!palette->vram_block || !image->vram_block) {
        HudTextureUpload *slot = texture_upload_queue_mp + texture_upload_count_mp;
        slot->palette = palette->data;
        slot->zero = 0;
        slot->paletteAddress = 0x3ff0;
        texture_upload_queue_mp[texture_upload_count_mp].image = palette->data;
        slot->width = 5;
        slot->height = 5;
        slot->imageAddress = 0x3ff0;
    }
    if (!palette->vram_block) {
        palette->vram_block = vram_alloc_next_mp >> 8;
        vram_alloc_next_mp_sda = vram_alloc_next_mp + 0x400;
        if (texture_upload_count_mp < 64) {
            HudTextureUpload *slot = texture_upload_queue_mp + texture_upload_count_mp;
            queued = 1;
            slot->palette = palette->data;
            slot->zero = 0;
            slot->paletteAddress = palette->vram_block;
        }
    }
    if (!image->vram_block) {
        int base = vram_alloc_next_mp_sda;
        u8 ih = image->log2_height;
        u8 iw = image->log2_width;
        image->vram_block = base >> 8;
        if (ih < iw) {
            ih += iw - ih;
        }
        vram_alloc_next_mp_sda = base + (1 << (ih * 2));
        if (texture_upload_count_mp < 64) {
            HudTextureUpload *slot = texture_upload_queue_mp + texture_upload_count_mp;
            queued = 1;
            *(u32 *)((u8 *)texture_upload_queue_mp + texture_upload_count_mp * 16 + 8) = image->data;
            slot->width = image->log2_width;
            slot->height = image->log2_height;
            slot->imageAddress = image->vram_block;
        }
    }
    if (queued)
        texture_upload_count_mp++;
    buffer_width = image->log2_width - 6;
    if (buffer_width < 0)
        buffer_width = 0;
    buffer_width = 1 << buffer_width;
    psm = 0x13;
    if (image->vram_block < (mp_vram_layout.w4 >> 8))
        psm = 0x1b;
    result = image->vram_block | ((unsigned long)buffer_width << 14);
    result |= (unsigned long)psm << 20;
    result |= (unsigned long)image->log2_width << 26;
    result |= (unsigned long)image->log2_height << 30;
    palette_bits = (unsigned long)palette->vram_block << 37;
    palette_bits |= (unsigned long)0x8000 << 19;
    result |= palette_bits;
    return result | 0x8000000000000000UL;
}
/* localdecomp:end func_L39_0059C910 */
