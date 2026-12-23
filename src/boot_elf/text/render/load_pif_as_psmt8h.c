#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/render/load_pif_as_psmt8h.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct { u8 p0[8]; s16 h8; u8 pA[2]; s16 hC; u8 pE[6]; s32 f14; } Img_3824F0;
typedef struct {
    u8 *f0; u8 *f4; u8 p8[0xC]; s32 f14; s32 f18; u8 p1C[0x10]; s32 f2C; u8 p30[0xC]; s32 f3C;
    u8 p40[0xC]; s32 f4C; s32 f50;
} Tex_3824F0;
extern void fill_words(void *, s32, s32);
extern void sceGsSetDefLoadImage_short(void *, s16, s16, s16, s32, s32, s16, s16);
extern void flush_cache_syscall_short(s32);
extern void sceGsExecLoadImage_short(void *, void *);
extern s32 WaitGsPathsIdle_short(s32, s32);
/* localdecomp:start func_003824D0 */
/* the copy of func_003820F0 */
#include "vu0.h"
typedef struct { u8 p0[8]; s16 h8; u8 pA[2]; s16 hC; u8 pE[6]; s32 f14; } PifImageHeader;
typedef struct {
    u8 *f0; u8 *f4; u8 p8[0xC]; s32 f14; s32 f18; u8 p1C[0x10]; s32 f2C; u8 p30[0xC]; s32 f3C;
    u8 p40[0xC]; s32 f4C; s32 f50;
} PifUploadState;
extern void fill_words(void *, s32, s32);
extern void sceGsSetDefLoadImage(void *, s16, s16, s16, s32, s32, s16, s16);
extern void flush_cache_syscall(s32);
extern void sceGsExecLoadImage(void *, void *);
extern s32 WaitGsPathsIdle(s32, s32);
/* Uploads a paletted image (palette at +0x20, pixels after it) to GS memory at the given texture
   and palette addresses and writes the texture register values for it to out. */
void load_pif_as_psmt8h(PifImageHeader *img, unsigned long *tex_regs, s32 texture_addr, s32 palette_addr) {
    PifUploadState tex;
    u8 packet[0x60];
    s32 width, height, width_zeros, height_zeros, palette_block;
    fill_words(&tex, 0, sizeof(tex));
    tex.f0 = (u8 *)img + 0x20;
    if (img->f14 == 0) tex.f14 = 0x400; else tex.f14 = 0x200;
    width = *(s32 *)((u8 *)img + 8);
    height = *(s32 *)((u8 *)img + 0xC);
    width_zeros = plzcw_asm(width);
    tex.f4C = 30 - width_zeros;
    height_zeros = plzcw_asm(height);
    tex.f50 = 30 - height_zeros;
    tex.f4 = (u8 *)img + (tex.f14 + 0x20);
    tex.f18 = width * height;
    palette_block = palette_addr >> 8;
    sceGsSetDefLoadImage(packet, palette_block, 1, img->f14, 0, 0, 0x10, 0x10);
    flush_cache_syscall(0);
    sceGsExecLoadImage(packet, tex.f0);
    WaitGsPathsIdle(0, 0);
    tex.f3C = *(s32 *)((u8 *)img + 8) >> 6;
    if (tex.f3C <= 0) tex.f3C = 1;
    tex.f2C = texture_addr >> 8;
    sceGsSetDefLoadImage(packet, tex.f2C, tex.f3C, 0x1B, 0, 0, img->h8, img->hC);
    flush_cache_syscall(0);
    sceGsExecLoadImage(packet, tex.f4);
    WaitGsPathsIdle(0, 0);
    tex_regs[0] = ((unsigned long)tex.f2C << 0) | ((unsigned long)tex.f3C << 14) | ((unsigned long)0x1B << 20)
        | ((unsigned long)tex.f4C << 26) | ((unsigned long)tex.f50 << 30) | ((unsigned long)1 << 34)
        | ((unsigned long)0 << 35) | ((unsigned long)palette_block << 37) | ((unsigned long)img->f14 << 51)
        | ((unsigned long)0 << 55) | ((unsigned long)0 << 56) | ((unsigned long)4 << 61);
    tex_regs[1] = 1;
    tex_regs[2] = 0;
}
/* localdecomp:end func_003824D0 */
