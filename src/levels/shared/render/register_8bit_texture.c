#include "common.h"

/* localdecomp:start func_L01_0042D9C0 */
typedef struct {
    u32 word0;
    u16 half4;
    u16 half6;
    u32 word8;
    u8 byteC;
    u8 byteD;
    u16 halfE;
} S_0042D9C0;
/* Ps2EeAs only uses $gp for this if it knows it is small before the use. */
__asm__(".extern D_L01_001DF97C, 16");
extern S_0042D9C0 D_L01_001E7880[];
extern s32 D_L01_001DF97C;

/* Builds the GS texture register value for an 8-bit paletted texture and, while the list of 64
   has room, records it for upload. Width and height are given as powers of two; returns the
   register value. */
unsigned long func_L01_0042D9C0(int log2_width, int log2_height, u32 clut, u32 pixels, int clut_vram, int texture_vram)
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
    count = D_L01_001DF97C;
    if (count < 0x40) {
        D_L01_001E7880[count].word0 = clut;
        D_L01_001E7880[count].half6 = clut_vram >> 8;
        D_L01_001E7880[count].half4 = 0;
        D_L01_001E7880[count].word8 = pixels;
        D_L01_001E7880[count].byteC = log2_width;
        D_L01_001E7880[count].byteD = log2_height;
        D_L01_001E7880[count].halfE = texture_vram >> 8;
        D_L01_001DF97C = count + 1;
    }
    return result;
}
/* localdecomp:end func_L01_0042D9C0 */
