#include "common.h"
#include "names/boot_elf.h"
#include "structs/render_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ u8 unk_0A[2];
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ u8 unk_0E[6];
    /* 0x14 */ s32 dpsm;
    /* 0x18 */ u8 unk_18[0x8];
    /* 0x20 */ u8 unk_20[0x10];
} PifImageHeader;
extern void fill_words(void *, s32, s32);
/* localdecomp:start func_003824D0 */
/* the copy of `load_pif_as_psmt8h` */
#include "vu0.h"
extern void sceGsSetDefLoadImage(void *, s16, s16, s16, s32, s32, s16, s16);
extern void flush_cache_syscall(s32);
extern void sceGsExecLoadImage(void *, void *);
extern s32 WaitGsPathsIdle(s32, s32);
/*
 * Uploads a paletted image (palette, pixels after it) to GS memory at the given texture and
 * palette addresses and writes the texture register values for it to out.
 */
void load_pif_as_psmt8h(PifImageHeader *img, unsigned long *tex_regs, s32 texture_addr, s32 palette_addr) {
    PifUploadState tex;
    u8 packet[0x60];
    s32 width, height, width_zeros, height_zeros, palette_block;
    fill_words(&tex, 0, sizeof(tex));
    tex.image = img->unk_20;
    if (img->dpsm == 0) tex.unk_14 = 0x400; else tex.unk_14 = 0x200;
    width = *(s32 *)&img->unk_08;
    height = *(s32 *)&img->unk_0C;
    width_zeros = plzcw_asm(width);
    tex.unk_4C = 30 - width_zeros;
    height_zeros = plzcw_asm(height);
    tex.unk_50 = 30 - height_zeros;
    tex.image2 = (u8 *)img + (tex.unk_14 + 0x20);
    tex.unk_18 = width * height;
    palette_block = palette_addr >> 8;
    sceGsSetDefLoadImage(packet, palette_block, 1, img->dpsm, 0, 0, 0x10, 0x10);
    flush_cache_syscall(0);
    sceGsExecLoadImage(packet, tex.image);
    WaitGsPathsIdle(0, 0);
    tex.dbw = *(s32 *)&img->unk_08 >> 6;
    if (tex.dbw <= 0) tex.dbw = 1;
    tex.dbp = texture_addr >> 8;
    sceGsSetDefLoadImage(packet, tex.dbp, tex.dbw, 0x1B, 0, 0, img->unk_08, img->unk_0C);
    flush_cache_syscall(0);
    sceGsExecLoadImage(packet, tex.image2);
    WaitGsPathsIdle(0, 0);
    tex_regs[0] = ((unsigned long)tex.dbp << 0) | ((unsigned long)tex.dbw << 14) | ((unsigned long)0x1B << 20)
        | ((unsigned long)tex.unk_4C << 26) | ((unsigned long)tex.unk_50 << 30) | ((unsigned long)1 << 34)
        | ((unsigned long)0 << 35) | ((unsigned long)palette_block << 37) | ((unsigned long)img->dpsm << 51)
        | ((unsigned long)0 << 55) | ((unsigned long)0 << 56) | ((unsigned long)4 << 61);
    tex_regs[1] = 1;
    tex_regs[2] = 0;
}
/* localdecomp:end func_003824D0 */
