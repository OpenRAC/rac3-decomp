#include "common.h"
#include "names/frontbin.h"
#include "structs/boot_elf_records.h"
#include "structs/globals_save.h"
#include "structs/hero_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 front_vram_next_free;
extern s32 texture_upload_count;
extern struct TextureUploadQueue texture_upload_queue[];
/* localdecomp:start func_0039ACA8 */
#include "vu0.h"
/* BLOCKED: plzcw (twice: 30 - plzcw(w), 30 - plzcw(h)) has no C form. */
long texture_queue_upload(struct TextureQueueUploadImage *image) {
    GadgetPreloadTextureUploadSource tex;
    s32 w, h, buffer_width_shift, vram_addr, clut_block, tex_block;
    long tex0;
    struct TextureUploadQueue *entry;
    /* Allocates VRAM for a 256-color texture, queues its palette and pixels for upload (at most
       0x40 queued) and returns its TEX0 register value. image has the width at +8, the height at
       +0xC, the palette at +0x20 and the pixels at +0x420. */
    w = image->unk_08;
    w = plzcw_asm(w);
    h = image->unk_0C;
    h = plzcw_asm(h);
    tex.width = 0x1E - w;
    tex.height = 0x1E - h;
    buffer_width_shift = tex.width - 6;
    if (buffer_width_shift < 0) buffer_width_shift = 0;
    vram_addr = front_vram_next_free;
    clut_block = vram_addr >> 8;
    vram_addr += 0x400;
    tex_block = vram_addr >> 8;
    tex.palette = (u8 *)image + 0x20;
    tex.pixels = (u8 *)image + 0x420;
    tex.unk_14 = 0x400;
    front_vram_next_free = vram_addr + (1 << (tex.width + tex.height));
    tex0 = tex_block | ((long)(1 << buffer_width_shift) << 14) | (0x13UL << 20) | ((long)tex.width << 26) | ((long)tex.height << 30) | (1UL << 34) | ((long)clut_block << 37) | (4UL << 61);
    if (texture_upload_count < 0x40) {
        entry = &texture_upload_queue[texture_upload_count];
        *(u8 **)&entry->data = tex.palette;
        entry->clut_address = clut_block;
        entry->zero = 0;
        *(u8 **)&texture_upload_queue[texture_upload_count].clut = tex.pixels;
        entry->width = tex.width;
        entry->height = tex.height;
        entry->address = tex_block;
        texture_upload_count++;
    }
    return tex0;
}
/* localdecomp:end func_0039ACA8 */
