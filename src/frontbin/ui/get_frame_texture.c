#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 396838.c's earlier functions */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);

/* localdecomp:start func_00396A38 */
/* from rac2-decomp's func_0028E640 */
typedef struct { s32 addr; u16 base; u8 w; u8 h; } T_00396A38;
typedef struct { s32 data; s16 f4; u16 f6; s32 clut; u8 tw; u8 th; u16 fE; } Q_00396A38;
extern Q_00396A38 D_00225C00[];
extern s16 *D_001D9EA8_00396A38;
extern T_00396A38 *D_001D9EAC_00396A38;
extern T_00396A38 *D_001D9EB0_00396A38;
extern s32 D_001D9BFC;
extern s32 D_001D4BB0;
extern s32 D_001A1ED4[];
/* Returns the GS TEX0 register value for a HUD texture. A palette or image not yet in VRAM is
   given space there and queued for upload; at most 64 uploads are queued. */
unsigned long func_00396A38(s32 texture) {
    s16 *pair = (s16 *)((texture << 2) + (s32)D_001D9EA8_00396A38);
    T_00396A38 *palette = D_001D9EB0_00396A38 + pair[0];
    T_00396A38 *image = D_001D9EAC_00396A38 + pair[1];
    s32 queued = 0;
    s32 buffer_width, psm;
    unsigned long tex0, palette_bits;
    if (!palette->base || !image->base) {
        Q_00396A38 *upload = D_00225C00 + D_001D9BFC;
        upload->data = palette->addr;
        upload->f4 = 0;
        upload->f6 = 0x3FF0;
        D_00225C00[D_001D9BFC].clut = palette->addr;
        upload->tw = 5;
        upload->th = 5;
        upload->fE = 0x3FF0;
    }
    if (!palette->base) {
        palette->base = D_001D4BB0 >> 8;
        D_001D4BB0 = D_001D4BB0 + 0x400;
        if (D_001D9BFC < 64) {
            Q_00396A38 *upload = D_00225C00 + D_001D9BFC;
            queued = 1;
            upload->data = palette->addr;
            upload->f4 = 0;
            upload->f6 = palette->base;
        }
    }
    if (!image->base) {
        s32 vram_top = D_001D4BB0;
        u8 log2_size;
        image->base = vram_top >> 8;
        log2_size = image->h < image->w ? image->w : image->h;
        D_001D4BB0 = vram_top + (1 << (log2_size * 2));
        if (D_001D9BFC < 64) {
            Q_00396A38 *upload = D_00225C00 + D_001D9BFC;
            queued = 1;
            D_00225C00[D_001D9BFC].clut = image->addr;
            upload->tw = image->w;
            upload->th = image->h;
            upload->fE = image->base;
        }
    }
    if (queued) D_001D9BFC++;
    buffer_width = image->w - 6;
    if (buffer_width < 0) buffer_width = 0;
    buffer_width = 1 << buffer_width;
    psm = 0x13;
    if (image->base < (D_001A1ED4[0] >> 8)) psm = 0x1B;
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
