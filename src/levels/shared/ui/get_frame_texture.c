#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/get_frame_texture.h"
#include "structs/globals_render.h"
#include "structs/globals_ui.h"
#include "structs/globals_save.h"


/* localdecomp:start func_L39_0059C910 */
extern s32 *hud_frame_refs_mp;
extern struct HudImagePages *hud_image_pages_mp;
extern struct HudImagePages *hud_palette_pages_mp;
extern s32 texture_upload_count_mp;
extern struct TextureUploadQueue texture_upload_queue_mp[];
extern s32 vram_alloc_next_mp;
extern s32 vram_alloc_next_mp_sda;

extern struct MpVramLayout mp_vram_layout;

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
} TextureUploadQueueEntry;


/* Returns the GS TEX0 register value for a HUD texture. A palette or image not yet in VRAM is
   given space there and queued for upload; at most 64 uploads are queued. */
unsigned long get_frame_texture(int texture)
{
    int queued = 0;
    short *pair = (short *)((texture << 2) + (u32)hud_frame_refs_mp);
    struct HudImagePages *palette = hud_palette_pages_mp + pair[0];
    struct HudImagePages *image = hud_image_pages_mp + pair[1];
    int buffer_width, psm;
    unsigned long result;
    unsigned long palette_bits;

    if (!palette->base || !image->base) {
        struct TextureUploadQueue *slot = texture_upload_queue_mp + texture_upload_count_mp;
        *(u32 *)&slot->data = *(u32 *)&palette->w;
        slot->zero = 0;
        slot->clut_address = 0x3ff0;
        texture_upload_queue_mp[texture_upload_count_mp].clut = *(u32 *)&palette->w;
        slot->width = 5;
        slot->height = 5;
        slot->address = 0x3ff0;
    }
    if (!palette->base) {
        palette->base = vram_alloc_next_mp >> 8;
        vram_alloc_next_mp_sda = vram_alloc_next_mp + 0x400;
        if (texture_upload_count_mp < 64) {
            struct TextureUploadQueue *slot = texture_upload_queue_mp + texture_upload_count_mp;
            queued = 1;
            *(u32 *)&slot->data = *(u32 *)&palette->w;
            slot->zero = 0;
            slot->clut_address = palette->base;
        }
    }
    if (!image->base) {
        int base = vram_alloc_next_mp_sda;
        u8 ih = image->log2_height;
        u8 iw = image->width;
        image->base = base >> 8;
        if (ih < iw) {
            ih += iw - ih;
        }
        vram_alloc_next_mp_sda = base + (1 << (ih * 2));
        if (texture_upload_count_mp < 64) {
            struct TextureUploadQueue *slot = texture_upload_queue_mp + texture_upload_count_mp;
            queued = 1;
            *(u32 *)&((TextureUploadQueueEntry *)texture_upload_queue_mp)[texture_upload_count_mp].unk_08 = *(u32 *)&image->w;
            slot->width = image->width;
            slot->height = image->log2_height;
            slot->address = image->base;
        }
    }
    if (queued)
        texture_upload_count_mp++;
    buffer_width = image->width - 6;
    if (buffer_width < 0)
        buffer_width = 0;
    buffer_width = 1 << buffer_width;
    psm = 0x13;
    if (image->base < (mp_vram_layout.frame >> 8))
        psm = 0x1b;
    result = image->base | ((unsigned long)buffer_width << 14);
    result |= (unsigned long)psm << 20;
    result |= (unsigned long)image->width << 26;
    result |= (unsigned long)image->log2_height << 30;
    palette_bits = (unsigned long)palette->base << 37;
    palette_bits |= (unsigned long)0x8000 << 19;
    result |= palette_bits;
    return result | 0x8000000000000000UL;
}
/* localdecomp:end func_L39_0059C910 */
