#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0059F838 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ s32 tbp;
    /* 0x04 */ u16 w;
    /* 0x06 */ s16 height;
    /* 0x08 */ s16 mxl;
    /* 0x0A */ s16 cbp;
    /* 0x0C */ s16 tbp2;
    /* 0x0E */ s16 tbp3;
} TextureEntryMp;
extern s32 vram_layout_mp[];
extern unsigned long texture_preset_regs_mp[];
extern unsigned long texture_preset_regs_alt_mp[];

/* Writes the GS register values for one texture (TEX1, CLAMP, TEX0 and MIPTBP1) into a packet. A
   tex_index of 0 or more uses the texture entry's VRAM layout; -2 and -3 use preset TEX0/MIPTBP1
   pairs, and -1 a fixed TEX0. */
void texture_write_gs_regs_mp(unsigned long *packet, TextureEntryMp *tex, s32 lod_k, s32 min_filter, s32 wrap_s, s32 wrap_t, s32 tex_index) {
    s32 vram_block, mip_count, mip3_block, th, mip2_block, clut_block, mip_buffer_width, buffer_width, tw;
    s16 width, height;
    unsigned long *preset;
    width = tex->w;
    height = tex->height;
    buffer_width = width >> 6;
    mip_buffer_width = width >> 7;
    if (buffer_width <= 0) buffer_width = 1;
    if (mip_buffer_width <= 0) mip_buffer_width = 1;
    mip_count = tex->mxl;
    vram_block = vram_layout_mp[8] >> 8;
    clut_block = tex->cbp + vram_block;
    tw = 30 - plzcw_asm(width);
    th = 30 - plzcw_asm(height);
    mip2_block = tex->tbp2 + vram_block;
    mip3_block = tex->tbp3 + vram_block;
    if (tex_index >= 0) {
        if (mip_count == 0) {
            s32 tbp = tex->tbp;
            tbp = (vram_layout_mp[13] + tbp * 4) >> 8;
            *packet = ((unsigned long)1 << 5) | ((unsigned long)min_filter << 6) | ((unsigned long)lod_k << 32);
            packet += 2;
            *packet = wrap_s | ((unsigned long)wrap_t << 2) | ((unsigned long)tex_index << 24);
            packet += 2;
            *packet = (unsigned long)tbp | ((unsigned long)buffer_width << 14) | ((unsigned long)0x1B << 20) | ((unsigned long)tw << 26) | ((unsigned long)th << 30) | ((unsigned long)1 << 34) | ((unsigned long)clut_block << 37) | ((unsigned long)4 << 61);
            packet += 2;
            *packet = ((unsigned long)1 << 14) | ((unsigned long)1 << 34) | ((unsigned long)1 << 54);
        } else {
            *packet = ((unsigned long)(mip_count - 1) << 2) | ((unsigned long)1 << 5) | ((unsigned long)min_filter << 6) | ((unsigned long)lod_k << 32);
            packet += 2;
            *packet = wrap_s | ((unsigned long)wrap_t << 2) | ((unsigned long)tex_index << 24);
            packet += 2;
            *packet = ((unsigned long)buffer_width << 14) | ((unsigned long)0x13 << 20) | ((unsigned long)tw << 26) | ((unsigned long)th << 30) | ((unsigned long)1 << 34) | ((unsigned long)clut_block << 37) | ((unsigned long)4 << 61);
            packet += 2;
            *packet = ((unsigned long)mip_buffer_width << 14) | ((unsigned long)mip2_block << 20) | ((unsigned long)1 << 34) | ((unsigned long)mip3_block << 40) | ((unsigned long)1 << 54);
        }
    } else if (tex_index < -1) {
        preset = texture_preset_regs_mp;
        if (tex_index == -3) preset = texture_preset_regs_alt_mp;
        *packet = ((unsigned long)1 << 5) | ((unsigned long)min_filter << 6) | ((unsigned long)lod_k << 32);
        packet += 2;
        *packet = 5;
        packet += 2;
        packet[0] = preset[0];
        packet[2] = preset[2];
    } else {
        *packet = ((unsigned long)1 << 5) | ((unsigned long)min_filter << 6) | ((unsigned long)lod_k << 32);
        packet += 2;
        *packet = 5;
        packet += 2;
        packet[0] = 0x80000004CC007FFBUL;
        packet[2] = 0;
    }
}
/* localdecomp:end func_L39_0059F838 */
