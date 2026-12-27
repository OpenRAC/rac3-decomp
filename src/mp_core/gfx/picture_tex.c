#include "common.h"
#include "structs/mp_core_records.h"
#include "structs/globals_gameplay.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_picture_tex0 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ u8 *palette;
    /* 0x04 */ u8 *pixels;
    /* 0x08 */ u8 pad8[0xC];
    /* 0x14 */ s32 paletteBytes;
    /* 0x18 */ u8 pad18[0x34];
    /* 0x4C */ s32 widthLog2;
    /* 0x50 */ s32 heightLog2;
    /* 0x54 */ u8 pad54[4];
} PictureTexture;
extern s32 mp_texture_cursor;
extern s32 mp_effect_upload_count;
extern struct MpEffectUploads mp_effect_uploads[];
/*
 * Reserve VRAM for an indexed picture, queue its palette and pixels if space remains, and return
 * the packed TEX0 word.
 */
long mp_picture_tex0(struct MpPictureTex0Picture *picture) {
    PictureTexture texture;
    s32 widthLeadingBits, heightLeadingBits, widthShift, address, paletteBlock, pixelBlock;
    long tex0;
    struct MpEffectUploads *upload;
    widthLeadingBits = picture->width_leading_bits;
    widthLeadingBits = plzcw_asm(widthLeadingBits);
    heightLeadingBits = picture->height_leading_bits;
    heightLeadingBits = plzcw_asm(heightLeadingBits);
    texture.widthLog2 = 0x1E - widthLeadingBits;
    texture.heightLog2 = 0x1E - heightLeadingBits;
    widthShift = texture.widthLog2 - 6;
    if (widthShift < 0) widthShift = 0;
    address = mp_texture_cursor;
    paletteBlock = address >> 8;
    address += 0x400;
    pixelBlock = address >> 8;
    texture.palette = (u8 *)picture + 0x20;
    texture.pixels = (u8 *)picture + 0x420;
    texture.paletteBytes = 0x400;
    mp_texture_cursor = address + (1 << (texture.widthLog2 + texture.heightLog2));
    tex0 = pixelBlock | ((long)(1 << widthShift) << 14) | (0x13UL << 20) | ((long)texture.widthLog2 << 26) | ((long)texture.heightLog2 << 30) | (1UL << 34) | ((long)paletteBlock << 37) | (4UL << 61);
    if (mp_effect_upload_count < 0x40) {
        upload = &mp_effect_uploads[mp_effect_upload_count];
        upload->clut = texture.palette;
        upload->clut_address = paletteBlock;
        upload->zero = 0;
        mp_effect_uploads[mp_effect_upload_count].image = texture.pixels;
        upload->width_log2 = texture.widthLog2;
        upload->height_log2 = texture.heightLog2;
        upload->address = pixelBlock;
        mp_effect_upload_count++;
    }
    return tex0;
}
/* localdecomp:end mp_picture_tex0 */

/* The table at 00279FD0 points to the return stub at 00287B48. */
LINKER_REMNANT("asm/mp_core/remnants", func_00287B40);

/* localdecomp:start mp_card_handler_stub */
/* Return without changing state. The dispatch table at 0x279FD0 uses this empty handler. */
void mp_card_handler_stub(void) {
}
/* localdecomp:end mp_card_handler_stub */
