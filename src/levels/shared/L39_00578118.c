#include "common.h"

/* localdecomp:start func_L39_00578118 */
#include "vu0.h"
typedef struct {
    long q[12];
} GsLoadImage_00578118 __attribute__((aligned(16)));
typedef struct {
    void *clut;
    void *image;
    s32 unk08[3];
    s32 clutSize;
    s32 imageSize;
    s32 unk1C[4];
    s32 tbp;
    s32 unk30[3];
    s32 tbw;
    s32 unk40[3];
    s32 tw;
    s32 th;
} PifTex_00578118;
typedef struct {
    char unk00[8];
    s32 w;
    s32 h;
    s32 unk10;
    s32 psm;
} PifHeader_00578118;
extern void func_0038CB78(void *, s32, s32);
extern s32 func_00139EA0(GsLoadImage_00578118 *, s16, s16, s16, s16, s16, s16, s16);
extern s32 func_001264E0(s32);
extern s32 func_0013A1C8(GsLoadImage_00578118 *, void *);
extern s32 func_001331A0(s32, s32);

/* Returns log2 of a texture dimension (rounded down), from its leading-bit count. */
static __inline__ s32 log2dim_00578118(s32 size) {
    return 30 - plzcw_asm(size);
}

/* Uploads a PIF paletted image to video memory (palette at cbp, pixels at tbp, both given as
   byte addresses) and writes its texture register setup to out as an 8-bit texture. */
void func_L39_00578118(char *pif_data, long *out, int tbp, int cbp) {
    PifTex_00578118 texture;
    GsLoadImage_00578118 load_image;
    PifHeader_00578118 *pif = (PifHeader_00578118 *)pif_data;
    s32 palette_block;

    func_0038CB78(&texture, 0, sizeof(texture));
    texture.clut = (char *)pif + 0x20;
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
    func_00139EA0(&load_image, palette_block, 1, pif->psm, 0, 0, 16, 16);
    func_001264E0(0);
    func_0013A1C8(&load_image, texture.clut);
    func_001331A0(0, 0);
    texture.tbw = pif->w >> 6;
    if (texture.tbw <= 0) {
        texture.tbw = 1;
    }
    texture.tbp = tbp >> 8;
    func_00139EA0(&load_image, texture.tbp, texture.tbw, 0x1B, 0, 0, pif->w, pif->h);
    func_001264E0(0);
    func_0013A1C8(&load_image, texture.image);
    func_001331A0(0, 0);
    out[0] = (unsigned long)((long)((unsigned long)texture.tbp | ((unsigned long)texture.tbw << 14)
           | ((unsigned long)0x1B << 20) | ((unsigned long)texture.tw << 26))
           | ((long)texture.th << 30) | ((long)1 << 34) | ((long)palette_block << 37))
           | ((unsigned long)pif->psm << 51) | ((unsigned long)4 << 61);
    out[1] = 1;
    out[2] = 0;
}
/* localdecomp:end func_L39_00578118 */
