#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00578118 */
#include "vu0.h"
typedef struct {
    long q[12];
} GsLoadImage __attribute__((aligned(16)));
typedef struct {
    void *clut;
    void *image;
    s32 unk_08[3];
    s32 clutSize;
    s32 imageSize;
    s32 unk_1C[4];
    s32 tbp;
    s32 unk_30[3];
    s32 tbw;
    s32 unk_40[3];
    s32 tw;
    s32 th;
} PifTextureUpload;
typedef struct {
    /* 0x00 */ char unk_00[8];
    /* 0x08 */ s32 w;
    /* 0x0C */ s32 h;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 psm;
    /* 0x18 */ u8 unk_18[0x8];
    /* 0x20 */ u8 unk_20[0x10];
} PifHeader;
extern void fill_words(void *, s32, s32);
extern s32 sce_gs_set_def_load_image(GsLoadImage *, s16, s16, s16, s16, s16, s16, s16);
extern s32 mp_flush_cache(s32);
extern s32 sce_gs_exec_load_image(GsLoadImage *, void *);
extern s32 sce_gs_sync_path(s32, s32);

/* Returns log2 of a texture dimension (rounded down), from its leading-bit count. */
static __inline__ s32 log2dim_00578118(s32 size) {
    return 30 - plzcw_asm(size);
}

/* Uploads a PIF paletted image to video memory (palette at cbp, pixels at tbp, both given as
   byte addresses) and writes its texture register setup to out as an 8-bit texture. */
void load_pif_as_psmt8_h(char *pif_data, long *out, int tbp, int cbp) {
    PifTextureUpload texture;
    GsLoadImage load_image;
    PifHeader *pif = (PifHeader *)pif_data;
    s32 palette_block;

    fill_words(&texture, 0, sizeof(texture));
    texture.clut = pif->unk_20;
    if (pif->psm == 0) {
        texture.clutSize = 0x400;
    } else {
        texture.clutSize = 0x200;
    }
    palette_block = cbp >> 8;
    texture.tw = log2dim_00578118(pif->w);
    texture.th = log2dim_00578118(pif->h);
    texture.image = (char *)pif + (texture.clutSize + 0x20);
    texture.imageSize = pif->w * pif->h;
    sce_gs_set_def_load_image(&load_image, palette_block, 1, pif->psm, 0, 0, 16, 16);
    mp_flush_cache(0);
    sce_gs_exec_load_image(&load_image, texture.clut);
    sce_gs_sync_path(0, 0);
    texture.tbw = pif->w >> 6;
    if (texture.tbw <= 0) {
        texture.tbw = 1;
    }
    texture.tbp = tbp >> 8;
    sce_gs_set_def_load_image(&load_image, texture.tbp, texture.tbw, 0x1B, 0, 0, pif->w, pif->h);
    mp_flush_cache(0);
    sce_gs_exec_load_image(&load_image, texture.image);
    sce_gs_sync_path(0, 0);
    out[0] = (unsigned long)((long)((unsigned long)texture.tbp | ((unsigned long)texture.tbw << 14)
           | ((unsigned long)0x1B << 20) | ((unsigned long)texture.tw << 26))
           | ((long)texture.th << 30) | ((long)1 << 34) | ((long)palette_block << 37))
           | ((unsigned long)pif->psm << 51) | ((unsigned long)4 << 61);
    out[1] = 1;
    out[2] = 0;
}
/* localdecomp:end func_L39_00578118 */
