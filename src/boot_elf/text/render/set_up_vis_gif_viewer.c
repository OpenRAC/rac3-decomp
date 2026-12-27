#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/render/set_up_vis_gif_viewer.h"
#include "structs/globals_render.h"
#include "structs/globals_save.h"
#include "structs/globals_system.h"
#include "structs/globals_ui.h"
#include "structs/hero.h"
#include "structs/render_types.h"
#include "structs/system_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 398040.c's earlier functions (tools/port_from_us.py) */
extern int sceGsSetDefLoadImage(void *, s16, s16, s32, s32, s32, s16, s16);
extern void flush_cache_syscall(s32);
extern int sceGsExecLoadImage(void *, void *);
extern s32 WaitGsPathsIdle(s32, s32);
extern unsigned long texture_preset_registers[3];
extern void flush_cache_syscall();
void wad_decompress(u8 *, u32);

/* localdecomp:start func_00399830 */
extern unsigned long special_texture_registers[];
extern unsigned long special_texture_registers_second[];
/* Like `texture_write_gs_regs`, but takes TEX0, MIPTBP1 and the mip level bits from the preset table
   `texture_preset_registers` (three words per texture) and not from a texture entry. */
void texture_write_preset_gs_regs(unsigned long *packet, s32 lod_k, s32 min_filter, s32 wrap_s, s32 wrap_t, s32 tex_index) {
    unsigned long tex0 = texture_preset_registers[tex_index * 3];
    unsigned long tex1_bits = texture_preset_registers[tex_index * 3 + 1];
    unsigned long miptbp = texture_preset_registers[tex_index * 3 + 2];
    if (tex_index >= 0) {
        packet[0] = (((tex1_bits & 0x1C) | 0x20) | ((unsigned long)min_filter << 6)) | ((unsigned long)lod_k << 32);
        packet += 2;
        packet[0] = wrap_s | ((unsigned long)wrap_t << 2) | ((unsigned long)tex_index << 24);
        packet += 2;
        packet[0] = tex0;
        packet[2] = miptbp;
        return;
    }
    if (tex_index < -1) {
        unsigned long *preset = special_texture_registers;
        if (tex_index == -3) preset = special_texture_registers_second;
        packet[0] = (((unsigned long)min_filter << 6) | 0x20) | ((unsigned long)lod_k << 32);
        packet += 2;
        packet[0] = 5;
        packet += 2;
        packet[0] = preset[0];
        packet[2] = preset[2];
    } else {
        packet[0] = (((unsigned long)min_filter << 6) | 0x20) | ((unsigned long)lod_k << 32);
        packet += 2;
        packet[0] = 5;
        packet += 2;
        packet[0] = 0x80000004CC007FFBUL;
        packet[2] = 0;
    }
}
/* localdecomp:end func_00399830 */

/* localdecomp:start func_00399980 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s32 vram_start;
    /* 0x24 */ u8 unk_24[0x10];
    /* 0x34 */ s32 high_vram;
} S_1A1ED0;
extern S_1A1ED0 gs_buffer_addresses;
extern s32 vram_alloc_ptr;
extern s32 vram_alloc_base;
typedef s32 (*F12C9A0_3947B0)(void *, s16, s16, s32, s32, s32, s16, s16);
/* Uploads textures from base to GS memory: first image_count entries (8-bit, 16-bit or 32-bit,
   chosen by the entry's pixel format) at consecutive blocks, then indexed_count PSMT8H images
   from a second VRAM base. Each entry is four words: format, height << 16 | width and two data
   offsets. */
void textures_upload_to_gs(u8 *base, s32 image_count, s32 indexed_count, s32 *entry) {
    u8 buf[0x60];
    s32 vram_start, high_vram, i, j;
    { S_1A1ED0 *g = &gs_buffer_addresses; vram_start = g->vram_start; }
    vram_alloc_ptr = vram_start;
    vram_alloc_base = vram_start;
    if (image_count > 0) {
        s32 one = 1;
        i = image_count;
        do {
            u8 *pixels = base + entry[3];
            s32 width = entry[1] & 0xFFFF;
            s32 height = entry[1] >> 16;
            s32 vram_addr = vram_alloc_ptr;
            if (entry[0] == 0x13) {
                s32 t = width >> 6;
                s32 size;
                if (t == 0) t = one;
                ((F12C9A0_3947B0)sceGsSetDefLoadImage)(buf, vram_addr >> 8, t, 0x13, 0, 0, width, height);
                size = width * height;
                if (size <= 0xFF) size = 0x100;
                vram_alloc_ptr += size;
            } else if (entry[0] == 2) {
                ((F12C9A0_3947B0)sceGsSetDefLoadImage)(buf, vram_addr >> 8, 1, 2, 0, 0, 0x10, 0x10);
                vram_alloc_ptr += 0x200;
            } else if (entry[0] == 0) {
                ((F12C9A0_3947B0)sceGsSetDefLoadImage)(buf, vram_addr >> 8, 1, 0, 0, 0, 0x10, 0x10);
                vram_alloc_ptr += 0x400;
            }
            flush_cache_syscall(0);
            i--;
            entry += 4;
            sceGsExecLoadImage(buf, pixels);
            WaitGsPathsIdle(0, 0);
        } while (i != 0);
    }
    high_vram = gs_buffer_addresses.high_vram;
    vram_alloc_base = vram_alloc_ptr;
    if (indexed_count > 0) {
        j = indexed_count;
        do {
            s32 width = entry[1] & 0xFFFF;
            s32 height = entry[1] >> 16;
            u8 *pixels = base + entry[2];
            s32 t = width >> 6;
            if (t == 0) t = 1;
            ((F12C9A0_3947B0)sceGsSetDefLoadImage)(buf, high_vram >> 8, t, 0x1B, 0, 0, width, height);
            j--;
            entry += 4;
            high_vram += width * height * 4;
            flush_cache_syscall(0);
            sceGsExecLoadImage(buf, pixels);
            WaitGsPathsIdle(0, 0);
        } while (j != 0);
    }
}
/* localdecomp:end func_00399980 */
