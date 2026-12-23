#include "common.h"

typedef struct {
    u32 data;
    u16 vram_block;
    u8 log2_width;
    u8 log2_height;
} TextureEntry_0059C910;
typedef struct {
    u32 palette;
    s16 zero;
    s16 paletteAddress;
    u32 image;
    u8 width;
    u8 height;
    s16 imageAddress;
} Upload_0059C910;
typedef struct { s32 w0; s32 w4; u8 p8[0x38]; } Cfg_0059C910;

/* localdecomp:start func_L39_0059C910 */
extern s32 *D_L39_0024BD00;
extern TextureEntry_0059C910 *D_L39_0024BD04;
extern TextureEntry_0059C910 *D_L39_0024BD08;
extern s32 D_L39_0024B9FC;
extern Upload_0059C910 D_L39_0025D9C0[];
extern s32 D_L39_002402F0;
extern s32 D_001D4BE0_sda;

extern Cfg_0059C910 D_001FC450;

/* Returns the GS TEX0 register value for a HUD texture. A palette or image not yet in VRAM is
   given space there and queued for upload; at most 64 uploads are queued. */
unsigned long func_L39_0059C910(int texture)
{
    int queued = 0;
    short *pair = (short *)((texture << 2) + (u32)D_L39_0024BD00);
    TextureEntry_0059C910 *palette = D_L39_0024BD08 + pair[0];
    TextureEntry_0059C910 *image = D_L39_0024BD04 + pair[1];
    int buffer_width, psm;
    unsigned long result;
    unsigned long palette_bits;

    if (!palette->vram_block || !image->vram_block) {
        Upload_0059C910 *slot = D_L39_0025D9C0 + D_L39_0024B9FC;
        slot->palette = palette->data;
        slot->zero = 0;
        slot->paletteAddress = 0x3ff0;
        D_L39_0025D9C0[D_L39_0024B9FC].image = palette->data;
        slot->width = 5;
        slot->height = 5;
        slot->imageAddress = 0x3ff0;
    }
    if (!palette->vram_block) {
        palette->vram_block = D_L39_002402F0 >> 8;
        D_001D4BE0_sda = D_L39_002402F0 + 0x400;
        if (D_L39_0024B9FC < 64) {
            Upload_0059C910 *slot = D_L39_0025D9C0 + D_L39_0024B9FC;
            queued = 1;
            slot->palette = palette->data;
            slot->zero = 0;
            slot->paletteAddress = palette->vram_block;
        }
    }
    if (!image->vram_block) {
        int base = D_001D4BE0_sda;
        u8 ih = image->log2_height;
        u8 iw = image->log2_width;
        image->vram_block = base >> 8;
        if (ih < iw) {
            ih += iw - ih;
        }
        D_001D4BE0_sda = base + (1 << (ih * 2));
        if (D_L39_0024B9FC < 64) {
            Upload_0059C910 *slot = D_L39_0025D9C0 + D_L39_0024B9FC;
            queued = 1;
            *(u32 *)((u8 *)D_L39_0025D9C0 + D_L39_0024B9FC * 16 + 8) = image->data;
            slot->width = image->log2_width;
            slot->height = image->log2_height;
            slot->imageAddress = image->vram_block;
        }
    }
    if (queued)
        D_L39_0024B9FC++;
    buffer_width = image->log2_width - 6;
    if (buffer_width < 0)
        buffer_width = 0;
    buffer_width = 1 << buffer_width;
    psm = 0x13;
    if (image->vram_block < (D_001FC450.w4 >> 8))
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
