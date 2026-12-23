#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 396D48.c's earlier functions */
typedef struct { s16 a; s16 b; } P_392108;

/* localdecomp:start func_00396E18 */
typedef struct {
    void *data;
    u16 vram_block;
    u8 log2_width;
    u8 log2_height;
} Tex_00396E18;
typedef struct {
    void *clut;
    u16 zero;
    u16 clutAddress;
    void *image;
    u8 width;
    u8 height;
    u16 address;
} Upload_00396E18;
extern s32 D_001D9BFC;
extern s32 D_001D4BB0;
extern P_392108 *D_001D9EA8_00396E18;
extern Tex_00396E18 *D_001D9EAC_00396E18;
extern Tex_00396E18 *D_001D9EB0_00396E18;
extern s32 D_001A1ED4[];
extern Upload_00396E18 D_00225C00[];
/* Returns the GS TEX0 register value for a HUD texture. A palette or image not yet in VRAM is
   given space there and queued for upload; at most 64 uploads are queued. */
unsigned long func_00396E18(s32 texture) {
    P_392108 *pair = (P_392108 *)((texture << 2) + (s32)D_001D9EA8_00396E18);
    Tex_00396E18 *clut = &D_001D9EB0_00396E18[pair->a];
    Tex_00396E18 *image = &D_001D9EAC_00396E18[pair->b];
    s32 queued = 0;
    s32 buffer_width;
    s32 psm;
    unsigned long tex0, palette_bits;

    if (!clut->vram_block || !image->vram_block) {
        Upload_00396E18 *upload = &D_00225C00[D_001D9BFC];
        upload->clut = clut->data;
        upload->zero = 0;
        upload->clutAddress = 0x3FF0;
        D_00225C00[D_001D9BFC].image = clut->data;
        upload->width = 5;
        upload->height = 5;
        upload->address = 0x3FF0;
    }
    if (!clut->vram_block) {
        s32 vram_top = D_001D4BB0;
        clut->vram_block = vram_top >> 8;
        D_001D4BB0 = vram_top + 0x400;
        if (D_001D9BFC < 64) {
            Upload_00396E18 *upload = &D_00225C00[D_001D9BFC];
            upload->clut = clut->data;
            upload->zero = 0;
            upload->clutAddress = clut->vram_block;
            queued = 1;
        }
    }
    if (!image->vram_block) {
        s32 vram_top = D_001D4BB0;
        u8 log2_size;
        image->vram_block = vram_top >> 8;
        log2_size = image->log2_height < image->log2_width ? image->log2_width : image->log2_height;
        D_001D4BB0 = vram_top + (1 << (log2_size * 2));
        if (D_001D9BFC < 64) {
            Upload_00396E18 *upload = &D_00225C00[D_001D9BFC];
            D_00225C00[D_001D9BFC].image = image->data;
            upload->width = image->log2_width;
            upload->height = image->log2_height;
            upload->address = image->vram_block;
            queued = 1;
        }
    }
    if (queued) D_001D9BFC++;
    buffer_width = image->log2_width - 6;
    if (buffer_width < 0) buffer_width = 0;
    buffer_width = 1 << buffer_width;
    psm = image->vram_block < (D_001A1ED4[0] >> 8) ? 27 : 19;
    tex0 = image->vram_block | ((unsigned long)buffer_width << 14) |
        ((unsigned long)psm << 20) | ((unsigned long)image->log2_width << 26) |
        ((unsigned long)image->log2_height << 30);
    palette_bits = ((unsigned long)clut->vram_block << 37) | (0x8000UL << 19);
    return tex0 | palette_bits | ((unsigned long)-1 << 63);
}
/* localdecomp:end func_00396E18 */
