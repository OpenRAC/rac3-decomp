#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/sky_relocate.h"
#include "vu0.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void packet_wait_flags(s32);
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 398040.c's earlier functions (tools/port_from_us.py) */
extern s32 exec_boot_option_prefix[];
extern s32 exec_program_path[];
extern s32 exec_boot_args_second;
extern s32 exec_boot_args;
extern void encode_boot_options();
extern void shutdown_and_exec();
typedef struct { u8 pad[0x10]; s32 a; u16 b; u8 pad2[0x1A]; } S_3934E8;
extern void func_00123C90(void);
extern void func_00123C20(void);
extern s32 sif_set_dma_syscall();
extern s32 sif_dma_status_syscall();
extern s32 boot_iop_load_module_buffer_no_result();
extern void func_003981B0(void);
extern u8 packet_buffer_info[];
extern u8 D_3F3777[];
extern u8 D_01FF8000[];
extern u8 D_01FFC000[];
extern u32 packet_buffer_size;
extern s32 func_0011A264(s32, s32, s32);
extern void fonts_init();
extern u8 relocated_asset_data[];
extern s32 relocated_asset_pointers[];
typedef struct { s32 a, b; } P_3936A8;
extern P_3936A8 D_002FC840[];
extern s32 D_001DA5D4;
extern void copy_memory_aligned();

/* localdecomp:start func_00398A48 */
typedef struct { unsigned long z; s16 h8; s16 hA; s16 hC; s16 hE; } SkyTexture;
typedef struct { s16 h0; s16 h2; s16 h4; u8 p6[0x1A]; s32 f20; } SkyLayer;
typedef struct { u8 p0[4]; s16 h4; s16 h6; u8 p8[4]; s16 hC; u8 pE[2]; s32 f10; s32 f14; s32 f18; s32 f1C; s32 f20[1]; } SkyHeader;
extern SkyHeader *sky_data;
/* Prepares a loaded sky: turns its offsets into pointers, rewrites each 16-byte texture entry
   (two words shifted down by 4, then the log2 of two sizes) with its cached TEX0 cleared, and
   relocates every layer and the layer's batches. */
void sky_relocate(SkyHeader *sky) {
    SkyHeader *loaded;
    s32 tex_index, layer_index;
    sky_data = sky;
    sky->h4 = 1;
    sky->f10 += (s32)sky;
    sky->f14 += (s32)sky;
    sky->f18 += (s32)sky;
    if (sky->f1C) sky->f1C += (s32)sky;
    loaded = sky_data;
    {
        s32 *src = (s32 *)loaded->f10;
        for (tex_index = 0; tex_index < loaded->hC; tex_index++) {
            s32 a = *src++ >> 4;
            s32 b = *src++ >> 4;
            s32 c, d;
            c = 30 - plzcw_asm(*src++);
            d = 30 - plzcw_asm(*src++);
            ((SkyTexture *)loaded->f10)[tex_index].hA = a;
            ((SkyTexture *)loaded->f10)[tex_index].h8 = b;
            ((SkyTexture *)loaded->f10)[tex_index].hC = c;
            ((SkyTexture *)loaded->f10)[tex_index].hE = d;
            ((SkyTexture *)loaded->f10)[tex_index].z = 0;
        }
    }
    for (layer_index = 0; layer_index < sky_data->h6; layer_index++) {
        SkyLayer *layer = (SkyLayer *)(sky_data->f20[layer_index] + (s32)sky);
        s32 batch;
        if (!(layer->h2 & 1)) {
            if (layer->h4) {
                layer->h2 = layer->h4;
                layer->h4 = 0;
            }
        }
        sky_data->f20[layer_index] = (s32)layer;
        for (batch = 0; batch < layer->h0; batch++) {
            ((SkyLayer *)((u8 *)layer + batch * 0x20))->f20 += (s32)sky;
        }
    }
}
/* localdecomp:end func_00398A48 */

/* localdecomp:start func_00398BE8 */
typedef struct { s32 a, b, c, d; } ArmorTocEntry;
typedef struct { u8 p0[0x1EB4]; s32 x1EB4; ArmorTocEntry e[1]; } ArmorDiscToc;
typedef struct { u8 p0[0x10]; s32 x10; u8 p14[0x10]; s32 x24; } ArmorVramLayout;
typedef struct { u8 p0[8]; s16 h8; u8 pA[2]; s16 hC; } ArmorImageHeader;
extern ArmorDiscToc disc_toc_00398BE8;
extern ArmorVramLayout gs_buffer_addresses_00398BE8;
extern unsigned long armor_texture_registers_short[1];
extern s32 disc_read_update(s32);
extern s32 disc_read(s32, s32, s32);
extern s32 skin_get(void);
extern void sceGsSetDefLoadImage(void *, s16, s16, s32, s32, s32, s16, s16);
extern void flush_cache_syscall(s32);
extern void sceGsExecLoadImage(void *, void *);
extern s32 WaitGsPathsIdle(s32, s32);
/* Loads an armor: reads its textures from disc into the armor buffer, sends each one's palette
   and pixels to the GS and records its TEX0 value in `armor_texture_registers_short`, then reads the armor's model over
   them. A non-zero `skin_get` overrides the armor asked for. */
void armor_load(s32 requested_armor) {
    s32 armor;
    u8 buf[0x60];
    u8 *buffer;
    s32 *texture_offset;
    ArmorDiscToc *disc_toc;
    ArmorVramLayout *vram;
    s32 tex_index, tex_addr, clut_addr;
    packet_wait_flags(1);
    armor = requested_armor;
    buffer = *(u8 **)0x1D4B64;
    disc_read_update(1);
    if (skin_get() > 0) armor = skin_get();
    disc_toc = &disc_toc_00398BE8;
    disc_read((s32)buffer, disc_toc->e[armor].c + disc_toc->x1EB4, disc_toc->e[armor].d);
    texture_offset = (s32 *)(buffer + 4);
    vram = &gs_buffer_addresses_00398BE8;
    clut_addr = vram->x24;
    tex_addr = vram->x10;
    *(s32 *)0x1D4B68 = *(s32 *)buffer;
    for (tex_index = 0; tex_index < *(s32 *)0x1D4B68; tex_index++) {
        {
            s32 tex_block = tex_addr >> 8;
            u8 *image = buffer + *texture_offset;
            u8 *q20 = image + 0x20;
            s32 clut_block, width, buffer_width, width_log2, lz;
            sceGsSetDefLoadImage(buf, tex_block, 1, 0, 0, 0, 0x10, 0x10);
            clut_block = clut_addr >> 8;
            tex_addr += 0x400;
            flush_cache_syscall(0);
            texture_offset++;
            sceGsExecLoadImage(buf, q20);
            WaitGsPathsIdle(0, 0);
            width = *(s32 *)(image + 8);
            lz = plzcw_asm(width);
            width_log2 = 30 - lz;
            buffer_width = width >> 6;
            if (buffer_width <= 0) buffer_width = 1;
            sceGsSetDefLoadImage(buf, clut_block, buffer_width, 0x1B, 0, 0, ((ArmorImageHeader *)image)->h8, ((ArmorImageHeader *)image)->hC);
            flush_cache_syscall(0);
            sceGsExecLoadImage(buf, image + 0x420);
            WaitGsPathsIdle(0, 0);
            armor_texture_registers_short[tex_index] = (unsigned long)clut_block | ((unsigned long)buffer_width << 14) | ((unsigned long)0x1B << 20)
                | ((unsigned long)width_log2 << 26) | ((unsigned long)width_log2 << 30) | ((unsigned long)1 << 34)
                | ((unsigned long)tex_block << 37) | ((unsigned long)4 << 61);
            clut_addr += *(s32 *)(image + 8) * *(s32 *)(image + 0xC) * 4;
        }
    }
    disc_read((s32)buffer, disc_toc_00398BE8.e[armor].a + disc_toc_00398BE8.x1EB4, disc_toc_00398BE8.e[armor].b);
}
/* localdecomp:end func_00398BE8 */

/* localdecomp:start func_00398E68 */
extern unsigned long texture_preset_registers[3];
extern s32 D_002DDC30[];
extern s32 moby_class_defs[];
extern s32 armor_buffer;
extern s32 armor_texture_count;
extern unsigned long armor_texture_registers[1];
__asm__(".extern D_001D5F40, 4");
extern s32 armor_texture_remap;
extern s32 moby_class_texture_remaps[];
typedef struct { u8 p0[8]; u8 f8; u8 f9; u8 pa[5]; u8 fF; u8 p10[4]; s32 f14; } ArmorMobyClass;
typedef struct { s32 a; s32 b; } ArmorPatchBlock;
extern ArmorPatchBlock armor_patch_blocks[];
extern void armor_relocate();
extern void fill_words();
extern s32 skin_get();
extern void copy_qwords();
/* Installs the loaded armor: copies its textures' TEX0 values into the preset texture table,
   relocates the model, sets up class 0's texture remap and copies the armor's `armor_patch_blocks` block
   in front of the class's data at +0x14. */
void armor_install(s32 armor) {
    s32 tex_index, texture_count;
    ArmorMobyClass *p;
    texture_count = armor_texture_count;
    for (tex_index = 0; tex_index < texture_count; tex_index++) {
        texture_preset_registers[tex_index * 3] = armor_texture_registers[tex_index];
        texture_preset_registers[tex_index * 3 + 1] = 0xFFA0000000E0;
        texture_preset_registers[tex_index * 3 + 2] = 0x40000400004000;
    }
    armor_relocate(armor_buffer, 0, &armor_texture_remap);
    D_002DDC30[0] = 0xFFFC0000;
    fill_words(moby_class_texture_remaps, -1, 0x10);
    {
        ArmorMobyClass *p1 = ((ArmorMobyClass **)moby_class_defs)[0];
        p1->f9 = p1->f8;
    }
    if (skin_get() > 0) armor = skin_get();
    p = ((ArmorMobyClass **)moby_class_defs)[0];
    copy_qwords(p->f14 - (p->fF << 4), armor_patch_blocks[armor].a, armor_patch_blocks[armor].b);
}
/* localdecomp:end func_00398E68 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00398F80);

/* localdecomp:start func_00398F98 */
typedef struct { u8 p0[0x18]; s32 f18; u8 p1c[0x1C]; unsigned long f38; } HullScreenState;
typedef struct { u8 p0[0x1284]; s32 f1284; u8 p1[0xAD8]; struct { s32 a; s32 b; } e[1]; } S_160C40_00393DC8;
extern HullScreenState D_16C580;
extern S_160C40_00393DC8 disc_toc_short;
extern s32 ship_hull_buffer[];
extern unsigned long texture_preset_registers[3];
__asm__(".extern D_001D5F30, 4");
extern s32 D_001D5F30;
extern void packet_wait_flags(s32);
extern s32 disc_read(s32, s32, s32);
extern void moby_class_relocate(s32, s32, void *, s32);
/* Loads ship hull n: reads its moby class from disc, gives it the current paint's TEX0 as its
   preset texture and relocates it. The number is kept in D_16C580. */
void ship_load(s32 hull) {
    S_160C40_00393DC8 *disc_toc;
    s32 buffer;
    D_16C580.f18 = hull;
    packet_wait_flags(1);
    disc_toc = &disc_toc_short;
    buffer = ship_hull_buffer[0];
    disc_read(buffer, disc_toc->e[hull].a + disc_toc->f1284, disc_toc->e[hull].b);
    texture_preset_registers[0] = D_16C580.f38;
    texture_preset_registers[1] = 0xFFA0000000E0;
    texture_preset_registers[2] = 0x40000400004000;
    moby_class_relocate(buffer, 0, &D_001D5F30, -1);
}
/* localdecomp:end func_00398F98 */

/* localdecomp:start func_00399060 */
/* MATCH */
typedef struct { u8 p0[0x30]; s32 x30; u8 p34[4]; unsigned long x38; } PaintScreenState;
typedef struct { u8 p0[0x1284]; s32 f1284; u8 p1[0xAF0]; struct { s32 a; s32 b; } e[1]; } S_160C40_00393E90;
typedef struct { u8 p0[0x18]; s32 x18; u8 p1c[0x10]; s32 x2C; } PaintVramLayout;
typedef struct { u8 p0[8]; s16 h8; u8 pA[2]; s16 hC; } PaintImageHeader;
extern PaintScreenState D_16C580_00399060;
extern S_160C40_00393E90 disc_toc_00399060;
extern PaintVramLayout gs_buffer_addresses_00399060;
__asm__(".extern D_001DA05C, 16");
extern s32 packet_buffer_index;
extern s32 packet_buffer_addresses[];
extern s32 disc_read_update(s32);
extern s32 disc_read(s32, s32, s32);
extern void sceGsSetDefLoadImage(void *, s16, s16, s32, s32, s32, s16, s16);
extern void flush_cache_syscall(s32);
extern void sceGsExecLoadImage(void *, void *);
extern s32 WaitGsPathsIdle(s32, s32);
/* Loads ship paint job n: reads the image from disc into the spare buffer, sends its palette and
   pixels to the paint's GS slot and keeps its TEX0 value. The number is kept in D_16C580. */
void texture_slot_load(s32 paint_job) {
    u8 buf[0x60];
    PaintScreenState *ship = &D_16C580_00399060;
    S_160C40_00393E90 *disc_toc;
    PaintVramLayout *vram;
    u8 *buffer;
    u8 *pixels;
    s32 width, buffer_width, width_log2, lz;
    ship->x30 = paint_job;
    packet_wait_flags(1);
    buffer = (u8 *)packet_buffer_addresses[1 - packet_buffer_index];
    disc_read_update(1);
    disc_toc = &disc_toc_00399060;
    pixels = buffer + 0x20;
    disc_read((s32)buffer, disc_toc->e[paint_job].a + disc_toc->f1284, disc_toc->e[paint_job].b);
    vram = &gs_buffer_addresses_00399060;
    sceGsSetDefLoadImage(buf, vram->x18 >> 8, 1, 0, 0, 0, 0x10, 0x10);
    flush_cache_syscall(0);
    sceGsExecLoadImage(buf, pixels);
    WaitGsPathsIdle(0, 0);
    width = *(s32 *)(buffer + 8);
    lz = plzcw_asm(width);
    width_log2 = 30 - lz;
    buffer_width = width >> 6;
    if (buffer_width <= 0) buffer_width = 1;
    sceGsSetDefLoadImage(buf, vram->x2C >> 8, buffer_width, 0x1B, 0, 0, ((PaintImageHeader *)buffer)->h8, ((PaintImageHeader *)buffer)->hC);
    flush_cache_syscall(0);
    sceGsExecLoadImage(buf, buffer + 0x420);
    WaitGsPathsIdle(0, 0);
    ship->x38 = (unsigned long)(vram->x2C >> 8) | ((unsigned long)buffer_width << 14) | ((unsigned long)0x1B << 20)
           | ((unsigned long)width_log2 << 26) | ((unsigned long)width_log2 << 30) | ((unsigned long)1 << 34)
           | ((unsigned long)(vram->x18 >> 8) << 37) | ((unsigned long)4 << 61);
}
/* localdecomp:end func_00399060 */
