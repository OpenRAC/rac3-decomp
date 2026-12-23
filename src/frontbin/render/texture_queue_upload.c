#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/render/texture_queue_upload.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

typedef struct { u8 *palette; u8 *pixels; u8 pad8[0xC]; s32 f14; u8 pad18[0x34]; s32 tw; s32 th; u8 pad54[4]; } TextureUploadSource;
typedef struct { u8 *palette; s16 f4; s16 f6; u8 *pixels; u8 tw; u8 th; s16 fE; } TextureUploadEntry;
extern s32 front_vram_next_free;
extern s32 texture_upload_count;
extern TextureUploadEntry texture_upload_queue[];
/* localdecomp:start func_0039ACA8 */
#include "vu0.h"
/* BLOCKED: plzcw (twice: 30 - plzcw(w), 30 - plzcw(h)) has no C form. This draft, with plzcw as
   inline asm (forbidden), says MATCH with --as ps2as on PAL and US (66 diff with the default as).
   __builtin_plzcw (TImode) adds por/dsll32 copies: 84 diff. */
long texture_queue_upload(u8 *image) {
    TextureUploadSource tex;
    s32 w, h, buffer_width_shift, vram_addr, clut_block, tex_block;
    long tex0;
    TextureUploadEntry *entry;
    /* Allocates VRAM for a 256-color texture, queues its palette and pixels for upload (at most
       0x40 queued) and returns its TEX0 register value. image has the width at +8, the height at
       +0xC, the palette at +0x20 and the pixels at +0x420. */
    w = *(s32 *)(image + 8);
    w = plzcw_asm(w);
    h = *(s32 *)(image + 0xC);
    h = plzcw_asm(h);
    tex.tw = 0x1E - w;
    tex.th = 0x1E - h;
    buffer_width_shift = tex.tw - 6;
    if (buffer_width_shift < 0) buffer_width_shift = 0;
    vram_addr = front_vram_next_free;
    clut_block = vram_addr >> 8;
    vram_addr += 0x400;
    tex_block = vram_addr >> 8;
    tex.palette = image + 0x20;
    tex.pixels = image + 0x420;
    tex.f14 = 0x400;
    front_vram_next_free = vram_addr + (1 << (tex.tw + tex.th));
    tex0 = (long)tex_block | ((long)(1 << buffer_width_shift) << 14) | (0x13UL << 20) | ((long)tex.tw << 26) | ((long)tex.th << 30) | (1UL << 34) | ((long)clut_block << 37) | (4UL << 61);
    if (texture_upload_count < 0x40) {
        entry = &texture_upload_queue[texture_upload_count];
        entry->palette = tex.palette;
        entry->f6 = clut_block;
        entry->f4 = 0;
        texture_upload_queue[texture_upload_count].pixels = tex.pixels;
        entry->tw = tex.tw;
        entry->th = tex.th;
        entry->fE = tex_block;
        texture_upload_count++;
    }
    return tex0;
}
/* localdecomp:end func_0039ACA8 */
