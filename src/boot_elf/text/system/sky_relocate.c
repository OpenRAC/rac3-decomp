#include "common.h"
#include "version.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/sky_relocate.h"
#include "vu0.h"
#include "structs/boot_elf_records.h"
#include "structs/globals_save.h"
#include "structs/globals_system.h"
#include "structs/system_types.h"
#include "structs/globals_render.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void packet_wait_flags(s32);
/* --- end of declarations from other files --- */

/* declarations of 398040.c's earlier functions (tools/port_from_us.py) */

/* localdecomp:start func_00398A48 */
extern struct SkyData *sky_data;
/* Prepares a loaded sky: turns its offsets into pointers, rewrites each 16-byte texture entry
   (two words shifted down by 4, then the log2 of two sizes) with its cached TEX0 cleared, and
   relocates every layer and the layer's batches. */
void sky_relocate(struct SkyData *sky) {
    struct SkyData *loaded;
    s32 tex_index, layer_index;
    sky_data = sky;
    sky->unk_04 = 1;
    sky->buffer += (s32)sky;
    sky->unk_14 += (s32)sky;
    sky->unk_18 += (s32)sky;
    if (sky->unk_1C) sky->unk_1C += (s32)sky;
    loaded = sky_data;
    {
        s32 *src = (s32 *)loaded->buffer;
        for (tex_index = 0; tex_index < loaded->count; tex_index++) {
            s32 a = *src++ >> 4;
            s32 b = *src++ >> 4;
            s32 c, d;
            c = 30 - plzcw_asm(*src++);
            d = 30 - plzcw_asm(*src++);
            ((SkyTexture *)loaded->buffer)[tex_index].unk_0A = a;
            ((SkyTexture *)loaded->buffer)[tex_index].unk_08 = b;
            ((SkyTexture *)loaded->buffer)[tex_index].unk_0C = c;
            ((SkyTexture *)loaded->buffer)[tex_index].unk_0E = d;
            ((SkyTexture *)loaded->buffer)[tex_index].z = 0;
        }
    }
    for (layer_index = 0; layer_index < sky_data->unk_06; layer_index++) {
        SkyLayer *layer = (SkyLayer *)(sky_data->arr[layer_index] + (s32)sky);
        s32 batch;
        if (!(layer->unk_02 & 1)) {
            if (layer->unk_04) {
                layer->unk_02 = layer->unk_04;
                layer->unk_04 = 0;
            }
        }
        sky_data->arr[layer_index] = (s32)layer;
        for (batch = 0; batch < layer->unk_00; batch++) {
            ((SkyLayer *)((u8 *)layer + batch * 0x20))->unk_20 += (s32)sky;
        }
    }
}
/* localdecomp:end func_00398A48 */

/* localdecomp:start func_00398BE8 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 tex;
    /* 0x14 */ u8 unk_14[0x10];
    /* 0x24 */ s32 clut;
} ArmorVramLayout;
extern struct DiscToc disc_toc_00398BE8;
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
    struct DiscToc *disc_toc;
    ArmorVramLayout *vram;
    s32 tex_index, tex_addr, clut_addr;
    packet_wait_flags(1);
    armor = requested_armor;
    buffer = *(u8 **)CORE_ADDRESS(0x1D4B64);
    disc_read_update(1);
    if (skin_get() > 0) armor = skin_get();
    disc_toc = &disc_toc_00398BE8;
    disc_read((s32)buffer, disc_toc->unk_1EB8[armor].unk_08 + disc_toc->base_1EB4, disc_toc->unk_1EB8[armor].count2);
    texture_offset = (s32 *)(buffer + 4);
    vram = &gs_buffer_addresses_00398BE8;
    clut_addr = vram->clut;
    tex_addr = vram->tex;
    *(s32 *)CORE_ADDRESS(0x1D4B68) = *(s32 *)buffer;
    for (tex_index = 0; tex_index < *(s32 *)CORE_ADDRESS(0x1D4B68); tex_index++) {
        {
            s32 tex_block = tex_addr >> 8;
            struct ArmorLoadImage *image = buffer + *texture_offset;
            u8 *q20 = image->unk_20;
            s32 clut_block, width, buffer_width, width_log2, lz;
            sceGsSetDefLoadImage(buf, tex_block, 1, 0, 0, 0, 0x10, 0x10);
            clut_block = clut_addr >> 8;
            tex_addr += 0x400;
            flush_cache_syscall(0);
            texture_offset++;
            sceGsExecLoadImage(buf, q20);
            WaitGsPathsIdle(0, 0);
            width = image->width;
            lz = plzcw_asm(width);
            width_log2 = 30 - lz;
            buffer_width = width >> 6;
            if (buffer_width <= 0) buffer_width = 1;
            sceGsSetDefLoadImage(buf, clut_block, buffer_width, 0x1B, 0, 0, ((ArmorImageHeader *)image)->unk_08, ((ArmorImageHeader *)image)->unk_0C);
            flush_cache_syscall(0);
            sceGsExecLoadImage(buf, image->unk_420);
            WaitGsPathsIdle(0, 0);
            armor_texture_registers_short[tex_index] = (unsigned long)clut_block | ((unsigned long)buffer_width << 14) | ((unsigned long)0x1B << 20)
                | ((unsigned long)width_log2 << 26) | ((unsigned long)width_log2 << 30) | ((unsigned long)1 << 34)
                | ((unsigned long)tex_block << 37) | ((unsigned long)4 << 61);
            clut_addr += image->width * image->unk_0C * 4;
        }
    }
    disc_read((s32)buffer, disc_toc_00398BE8.unk_1EB8[armor].unk_00 + disc_toc_00398BE8.base_1EB4, disc_toc_00398BE8.unk_1EB8[armor].count);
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
extern struct ArmorPatchBlocks armor_patch_blocks[];
extern void armor_relocate();
extern void fill_words();
extern s32 skin_get();
extern void copy_qwords();
/*
 * Installs the loaded armor: copies its textures' TEX0 values into the preset texture table,
 * relocates the model, sets up class 0's texture remap and copies the armor's `armor_patch_blocks`
 * block in front of the class's data.
 */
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
        p1->unk_09 = p1->unk_08;
    }
    if (skin_get() > 0) armor = skin_get();
    p = ((ArmorMobyClass **)moby_class_defs)[0];
    copy_qwords(p->unk_14 - (p->unk_0F << 4), armor_patch_blocks[armor].unk_00, armor_patch_blocks[armor].unk_04);
}
/* localdecomp:end func_00398E68 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00398F80);

/* localdecomp:start func_00398F98 */
extern HullScreenState D_16C580;
extern SkyRelocateView disc_toc_short;
extern s32 ship_hull_buffer[];
__asm__(".extern D_001D5F30, 4");
extern s32 D_001D5F30;
extern void moby_class_relocate(s32, s32, void *, s32);
/* Loads ship hull n: reads its moby class from disc, gives it the current paint's TEX0 as its
   preset texture and relocates it. The number is kept in D_16C580. */
void ship_load(s32 hull) {
    SkyRelocateView *disc_toc;
    s32 buffer;
    D_16C580.hull = hull;
    packet_wait_flags(1);
    disc_toc = &disc_toc_short;
    buffer = ship_hull_buffer[0];
    disc_read(buffer, disc_toc->e[hull].a + disc_toc->base, disc_toc->e[hull].b);
    texture_preset_registers[0] = D_16C580.unk_38;
    texture_preset_registers[1] = 0xFFA0000000E0;
    texture_preset_registers[2] = 0x40000400004000;
    moby_class_relocate(buffer, 0, &D_001D5F30, -1);
}
/* localdecomp:end func_00398F98 */

/* localdecomp:start func_00399060 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 p1c[0x10];
    /* 0x2C */ s32 unk_2C;
} PaintVramLayout;
extern PaintScreenState D_16C580_00399060;
extern InitMemSlotsView disc_toc_00399060;
extern PaintVramLayout gs_buffer_addresses_00399060;
__asm__(".extern D_001DA05C, 16");
extern s32 packet_buffer_index;
extern s32 packet_buffer_addresses[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ s32 width;
} SkyRelocateBuffer;

/* Loads ship paint job n: reads the image from disc into the spare buffer, sends its palette and
   pixels to the paint's GS slot and keeps its TEX0 value. The number is kept in D_16C580. */
void texture_slot_load(s32 paint_job) {
    u8 buf[0x60];
    PaintScreenState *ship = &D_16C580_00399060;
    InitMemSlotsView *disc_toc;
    PaintVramLayout *vram;
    u8 *buffer;
    u8 *pixels;
    s32 width, buffer_width, width_log2, lz;
    ship->paint_job = paint_job;
    packet_wait_flags(1);
    buffer = (u8 *)packet_buffer_addresses[1 - packet_buffer_index];
    disc_read_update(1);
    disc_toc = &disc_toc_00399060;
    pixels = buffer + 0x20;
    disc_read((s32)buffer, disc_toc->e[paint_job].a + disc_toc->unk_1284, disc_toc->e[paint_job].b);
    vram = &gs_buffer_addresses_00399060;
    sceGsSetDefLoadImage(buf, vram->unk_18 >> 8, 1, 0, 0, 0, 0x10, 0x10);
    flush_cache_syscall(0);
    sceGsExecLoadImage(buf, pixels);
    WaitGsPathsIdle(0, 0);
    width = ((SkyRelocateBuffer *)buffer)->width;
    lz = plzcw_asm(width);
    width_log2 = 30 - lz;
    buffer_width = width >> 6;
    if (buffer_width <= 0) buffer_width = 1;
    sceGsSetDefLoadImage(buf, vram->unk_2C >> 8, buffer_width, 0x1B, 0, 0, ((ArmorImageHeader *)buffer)->unk_08, ((ArmorImageHeader *)buffer)->unk_0C);
    flush_cache_syscall(0);
    sceGsExecLoadImage(buf, buffer + 0x420);
    WaitGsPathsIdle(0, 0);
    ship->unk_38 = (unsigned long)(vram->unk_2C >> 8) | ((unsigned long)buffer_width << 14) | ((unsigned long)0x1B << 20)
           | ((unsigned long)width_log2 << 26) | ((unsigned long)width_log2 << 30) | ((unsigned long)1 << 34)
           | ((unsigned long)(vram->unk_18 >> 8) << 37) | ((unsigned long)4 << 61);
}
/* localdecomp:end func_00399060 */
