#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_0042D9C0 */
typedef struct {
    u32 clut;
    u16 unk_04;
    u16 unk_06;
    u32 pixels;
    u8 log2_width;
    u8 log2_height;
    u16 unk_0E;
} TextureUploadRecord;
/* Ps2EeAs only uses $gp for this if it knows it is small before the use. */
__asm__(".extern D_L01_001DF97C, 16");
extern TextureUploadRecord texture_uploads[];
extern s32 level_texture_upload_count;

/* Builds the GS texture register value for an 8-bit paletted texture and, while the list of 64
   has room, records it for upload. Width and height are given as powers of two; returns the
   register value. */
unsigned long register_8bit_texture(int log2_width, int log2_height, u32 clut, u32 pixels, int clut_vram, int texture_vram)
{
    int buffer_width;
    unsigned long value;
    unsigned long term;
    unsigned long term2;
    unsigned long result;
    int count;
    buffer_width = log2_width - 6;
    buffer_width = (buffer_width >= 0) ? buffer_width : 0;
    buffer_width = 1 << buffer_width;
    value = (unsigned long)buffer_width << 14;
    value |= (unsigned long)(texture_vram >> 8);
    term = (unsigned long)log2_width << 26;
    term |= 0x01300000;
    value |= term;
    value |= (unsigned long)log2_height << 30;
    term2 = (unsigned long)(clut_vram >> 8) << 37;
    term2 |= 0x400000000UL;
    value |= term2;
    result = value | 0x8000000000000000UL;
    count = level_texture_upload_count;
    if (count < 0x40) {
        texture_uploads[count].clut = clut;
        texture_uploads[count].unk_06 = clut_vram >> 8;
        texture_uploads[count].unk_04 = 0;
        texture_uploads[count].pixels = pixels;
        texture_uploads[count].log2_width = log2_width;
        texture_uploads[count].log2_height = log2_height;
        texture_uploads[count].unk_0E = texture_vram >> 8;
        level_texture_upload_count = count + 1;
    }
    return result;
}
/* localdecomp:end func_L01_0042D9C0 */
