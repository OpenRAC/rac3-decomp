#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_picture_tex0 */
#include "vu0.h"
typedef struct { u8 *palette; u8 *pixels; u8 pad8[0xC]; s32 paletteBytes; u8 pad18[0x34]; s32 widthLog2; s32 heightLog2; u8 pad54[4]; } PictureTexture;
typedef struct { u8 *palette; s16 paletteFormat; s16 paletteBlock; u8 *pixels; u8 widthLog2; u8 heightLog2; s16 pixelBlock; } PictureUpload;
extern s32 mp_texture_cursor;
extern s32 mp_effect_upload_count;
extern PictureUpload mp_effect_uploads[];
/* mp_picture_tex0: Reserve VRAM for an indexed picture, queue its palette and pixels if space
   remains, and return the packed TEX0 word. */
long mp_picture_tex0(u8 *picture) {
    PictureTexture texture;
    s32 widthLeadingBits, heightLeadingBits, widthShift, address, paletteBlock, pixelBlock;
    long tex0;
    PictureUpload *upload;
    widthLeadingBits = *(s32 *)(picture + 8);
    widthLeadingBits = plzcw_asm(widthLeadingBits);
    heightLeadingBits = *(s32 *)(picture + 0xC);
    heightLeadingBits = plzcw_asm(heightLeadingBits);
    texture.widthLog2 = 0x1E - widthLeadingBits;
    texture.heightLog2 = 0x1E - heightLeadingBits;
    widthShift = texture.widthLog2 - 6;
    if (widthShift < 0) widthShift = 0;
    address = mp_texture_cursor;
    paletteBlock = address >> 8;
    address += 0x400;
    pixelBlock = address >> 8;
    texture.palette = picture + 0x20;
    texture.pixels = picture + 0x420;
    texture.paletteBytes = 0x400;
    mp_texture_cursor = address + (1 << (texture.widthLog2 + texture.heightLog2));
    tex0 = (long)pixelBlock | ((long)(1 << widthShift) << 14) | (0x13UL << 20) | ((long)texture.widthLog2 << 26) | ((long)texture.heightLog2 << 30) | (1UL << 34) | ((long)paletteBlock << 37) | (4UL << 61);
    if (mp_effect_upload_count < 0x40) {
        upload = &mp_effect_uploads[mp_effect_upload_count];
        upload->palette = texture.palette;
        upload->paletteBlock = paletteBlock;
        upload->paletteFormat = 0;
        mp_effect_uploads[mp_effect_upload_count].pixels = texture.pixels;
        upload->widthLog2 = texture.widthLog2;
        upload->heightLog2 = texture.heightLog2;
        upload->pixelBlock = pixelBlock;
        mp_effect_upload_count++;
    }
    return tex0;
}
/* localdecomp:end mp_picture_tex0 */

/* The table at 00279FD0 points to the return stub at 00287B48. */
LINKER_REMNANT("asm/mp_core/remnants", func_00287B40);

/* localdecomp:start mp_card_handler_stub */
/* mp_card_handler_stub: Return without changing state. The dispatch table at 0x279FD0 uses this
   empty handler. */
void mp_card_handler_stub(void) {
}
/* localdecomp:end mp_card_handler_stub */
