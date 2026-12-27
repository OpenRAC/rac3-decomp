#include "common.h"
#include "structs/globals_ui.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_upload_indexed_image */
#include "vu0.h"
typedef struct {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s16 width;
    /* 0x0A */ u8 unk_0A[2];
    /* 0x0C */ s16 height;
    /* 0x0E */ u8 unk_0E[6];
    /* 0x14 */ s32 paletteFormat;
    /* 0x18 */ u8 unk_18[0x8];
    /* 0x20 */ u8 unk_20[0x10];
} IndexedImage;
typedef struct {
    /* 0x00 */ u8 *palette;
    /* 0x04 */ u8 *pixels;
    /* 0x08 */ u8 unk_08[0xC];
    /* 0x14 */ s32 paletteBytes;
    /* 0x18 */ s32 pixelCount;
    /* 0x1C */ u8 unk_1C[0x10];
    /* 0x2C */ s32 textureBlock;
    /* 0x30 */ u8 unk_30[0xC];
    /* 0x3C */ s32 bufferWidth;
    /* 0x40 */ u8 unk_40[0xC];
    /* 0x4C */ s32 widthLog2;
    /* 0x50 */ s32 heightLog2;
} ImageUpload;
extern void func_00280130(void *, s32, s32);
extern void sce_gs_set_def_load_image(void *, s16, s16, s16, s32, s32, s16, s16);
extern void func_001264E0(s32);
extern void sce_gs_exec_load_image(void *, void *);
extern s32 sce_gs_sync_path(s32, s32);
/*
 * Upload the image palette and pixels to the supplied VRAM byte addresses. Write TEX0 and two
 * sampling words to out.
 */
void mp_upload_indexed_image(IndexedImage *image, unsigned long *out, s32 textureBase, s32 paletteBase) {
    ImageUpload texture;
    u8 transfer[0x60];
    s32 width, height, widthLeadingBits, heightLeadingBits, paletteBlock;
    func_00280130(&texture, 0, sizeof(texture));
    texture.palette = image->unk_20;
    /* A 32-bit palette takes 1024 bytes. A 16-bit palette takes half that. */
    if (image->paletteFormat == 0) texture.paletteBytes = 0x400; else texture.paletteBytes = 0x200;
    width = *(s32 *)&image->width;
    height = *(s32 *)&image->height;
    widthLeadingBits = plzcw_asm(width);
    texture.widthLog2 = 30 - widthLeadingBits;
    heightLeadingBits = plzcw_asm(height);
    texture.heightLog2 = 30 - heightLeadingBits;
    texture.pixels = (u8 *)image + (texture.paletteBytes + 0x20);
    texture.pixelCount = width * height;
    paletteBlock = paletteBase >> 8;
    sce_gs_set_def_load_image(transfer, paletteBlock, 1, image->paletteFormat, 0, 0, 0x10, 0x10);
    func_001264E0(0);
    sce_gs_exec_load_image(transfer, texture.palette);
    sce_gs_sync_path(0, 0);
    texture.bufferWidth = *(s32 *)&image->width >> 6;
    if (texture.bufferWidth <= 0) texture.bufferWidth = 1;
    texture.textureBlock = textureBase >> 8;
    sce_gs_set_def_load_image(transfer, texture.textureBlock, texture.bufferWidth, 0x1B, 0, 0, image->width, image->height);
    func_001264E0(0);
    sce_gs_exec_load_image(transfer, texture.pixels);
    sce_gs_sync_path(0, 0);
    out[0] = ((unsigned long)texture.textureBlock << 0) | ((unsigned long)texture.bufferWidth << 14) | ((unsigned long)0x1B << 20)
        | ((unsigned long)texture.widthLog2 << 26) | ((unsigned long)texture.heightLog2 << 30) | ((unsigned long)1 << 34)
        | ((unsigned long)0 << 35) | ((unsigned long)paletteBlock << 37) | ((unsigned long)image->paletteFormat << 51)
        | ((unsigned long)0 << 55) | ((unsigned long)0 << 56) | ((unsigned long)4 << 61);
    out[1] = 1;
    out[2] = 0;
}
/* localdecomp:end mp_upload_indexed_image */

/* localdecomp:start mp_load_boot_texture */
/* Reached with lui in retail, as the assembler expands an access to a global it does not know to be
   small: declared sized (gcc leaves the access to the assembler as one macro), then with a section
   attribute, which keeps gcc's .extern size hint out of the assembly. */
extern unsigned long mp_boot_image_tex0;
__asm__(".extern mp_boot_image_tex0, 16");
extern struct MpDiscDirectory mp_disc_directory_0027BB30;
extern u8 mp_scene_scratch[];
extern s32 mp_boot_image_vram[];
extern s32 mp_read_disc_sync(s32, s32, s32);
extern void mp_upload_indexed_image_0027BB30(void *, unsigned long *, s32, s32);
/*
 * Read the boot image from disc, upload its palette at the top of VRAM and save its TEX0 for
 * drawing.
 */
void mp_load_boot_texture(void) {
    unsigned long textureWords[4];
    struct MpDiscDirectory *disc = &mp_disc_directory_0027BB30;
    mp_read_disc_sync((s32)mp_scene_scratch, disc->offset + disc->base_64C, disc->count);
    mp_upload_indexed_image_0027BB30(mp_scene_scratch, textureWords, mp_boot_image_vram[0], 0x3FFC00);
    mp_boot_image_tex0 = textureWords[0];
}
/* localdecomp:end mp_load_boot_texture */

LINKER_REMNANT("asm/mp_core/remnants", func_0027BBA0);
