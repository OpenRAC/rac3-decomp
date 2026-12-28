#include "common.h"
#include "version.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/init_mem_slots.h"
#include "enums/image_header.h"
#include "structs/frontbin_records.h"
#include "structs/boot_elf_records.h"
#include "structs/globals_save.h"
#include "structs/globals_system.h"
#include "structs/globals_ui.h"
#include "structs/system_types.h"
#include "structs/globals_render.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void exec_disc_program(s32, s32);
extern void packet_buffers_set_size(void);
extern void init_memory_slots(void);
extern void screen_params_init(void);
extern void packet_buffers_reset(void);
extern void install_packet_dma_handlers(void);
extern void gadget_buffers_init(void);
extern void queue_frame_setup(void);
extern void wad_decompress(u8 *, u32);
extern void fill_words(void *, s32, s32);
extern void view_projection_setup();
extern void fill_words();
extern void flush_cache_syscall(s32);
extern s32 WaitGsPathsIdle(s32, s32);
extern void sceGsSetDefLoadImage(LoadImagePacket *, s16, s16, s16, s16, s16, s16, s16);
extern void sceGsExecLoadImage(LoadImagePacket *, u8 *);
extern void reset_vif1_gif(void), sceGsResetGraph(s32, s32, s32, s32);
extern void *popup_queue_reset();
/* --- end of declarations from other files --- */

/* localdecomp:start func_00397D48 */
__asm__(".extern D_001D9F48_f, 4");
extern s32 exec_boot_option[];
extern s32 exec_program_path[];
extern s32 D_001D9F4C_f;
extern s32 exec_argv;
extern void encode_boot_options();
extern void shutdown_and_exec();
typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ s32 a;
    /* 0x14 */ u16 b;
    /* 0x16 */ u8 pad2[0x1A];
} S_3934E8_f;
/* Builds a two-entry argument list (a buffer, and a copy of the 6 bytes at `exec_boot_option` that
   func_13B0C8 extends from offset 5) and hands it with the path `exec_program_path` to `shutdown_and_exec`,
   probably to launch another executable. Both arguments are unused. */
void exec_disc_program(s32 x, s32 y) {
    S_3934E8_f arg_buffer;
    s32 *path;
    s32 *second_arg;
    path = exec_program_path;
    second_arg = &arg_buffer.a;
    D_001D9F4C_f = (s32)second_arg;
    arg_buffer.a = exec_boot_option[0];
    arg_buffer.b = ((u16 *)exec_boot_option)[2];
    exec_argv = (s32)&arg_buffer;
    encode_boot_options((u8 *)second_arg + 5);
    shutdown_and_exec(path, 2, &exec_argv);
}
/* localdecomp:end func_00397D48 */

LINKER_REMNANT("asm/remnants", func_00397DB0);

/* localdecomp:start func_00397DD0 */
extern void func_00123C90(void);
extern void func_00123C20(void);

/* Calls func_00123C90 and then func_00123C20. */
void iop_heap_query_both(void) {
    func_00123C90();
    func_00123C20();
}
/* localdecomp:end func_00397DD0 */

/* localdecomp:start func_00397DF8 */
extern s32 sif_set_dma_syscall();
extern s32 sif_dma_status_syscall();
extern s32 boot_iop_load_module_buffer_no_result();
extern void iop_heap_query_both_00397DF8(void);
/* Copies size bytes from src to iop_address over SIF DMA, waits for the transfer, then calls
   `boot_iop_load_module_buffer_no_result`(iop_address, d, e), probably to load an IOP module from that buffer. Returns
   that call's result, or -1 if the DMA could not be queued. */
s32 iop_module_load_from_ee(s32 src, s32 size, s32 iop_address, s32 d, s32 e) {
    s32 transfer[4];
    s32 dma_id;
    s32 result;
    result = -1;
    transfer[0] = src;
    transfer[1] = iop_address;
    transfer[2] = size;
    transfer[3] = 0;
    dma_id = sif_set_dma_syscall(transfer, 1);
    if (dma_id != 0) {
        do {} while (sif_dma_status_syscall(dma_id) >= 0);
        result = boot_iop_load_module_buffer_no_result(iop_address, d, e);
    }
    iop_heap_query_both_00397DF8();
    return result;
}
/* localdecomp:end func_00397DF8 */

/* From the NTSC decomp's func_00393580. */


/* localdecomp:start func_00397EA8 */
extern u8 memory_regions[];
extern u8 D_3F33BF[];
extern u8 D_01FF8000[];
extern u8 D_01FFC000[];
/* Retail reaches `packet_buffer_size` with lui/lw in one register (the low half folded into the load
   offset), not through $gp: the assembler's expansion of a load from a global it does not know
   to be small (SN's single-pass Ps2EeAs had not seen its size yet). It is declared sized (gcc
   leaves the load to the assembler as one macro) with an `.extern X, 16` hint before its first use (docs/wiki/Matching-Patterns.md). */
extern u32 packet_buffer_size;
__asm__(".extern D_001DA058, 16");
extern s32 mem_set(s32, s32, s32);
/* Fills the table of memory region addresses: the areas after the program image (two level-sized
   buffers and a 1 MiB block) and the reservations counted down from the top of memory. */
void init_memory_slots(void) {
    struct InitMemorySlotsRecord2 *slots = (struct InitMemorySlotsRecord2 *)memory_regions;
    u32 high_end;
    mem_set((s32)slots, 0, 0xA0);
    high_end = (u32)D_01FFC000;
    slots->unk_00 = 0;
    slots->unk_04 = 0x100000;
    slots->unk_08 = (u32)D_3F33BF & 0xFFFFF000;
    slots->unk_0C = slots->unk_08;
    slots->unk_10 = slots->unk_0C + packet_buffer_size;
    slots->unk_14 = slots->unk_10 + packet_buffer_size;
    slots->unk_18 = slots->unk_14 + 0x100000;
    slots->unk_88 = (u32)D_01FF8000;
    slots->unk_84 = slots->unk_88 - 0x40000;
    slots->unk_80 = slots->unk_84 - 0x64000;
    slots->unk_7C = slots->unk_80;
    slots->unk_78 = slots->unk_7C - 0x2C000;
    slots->unk_74 = slots->unk_78 - 0x8000;
    slots->unk_70 = slots->unk_74 - 0x14000;
    slots->unk_68 = slots->unk_18;
    slots->high_end = high_end;
    slots->unk_6C = slots->unk_70;
    slots->unk_90 = 0x7000000;
    slots->unk_94 = 0x7100000;
    slots->unk_98 = 0x7180000;
    slots->unk_9C = 0x7200000;
}
/* localdecomp:end func_00397EA8 */

/* localdecomp:start func_00397FC8 */
extern void func_12BD50(s32);

/* Calls func_12BD50 with 2. */
void cd_set_dvd_media_mode(void) {
	func_12BD50(2);
}
/* localdecomp:end func_00397FC8 */

/* localdecomp:start func_00397FE8 */
typedef struct {
    /* 0x00 */ u8 pad[0x40];
    /* 0x40 */ s32 off;
    /* 0x44 */ s32 size;
} Img;
extern struct GameSettings game_settings;
extern struct DiscToc disc_toc;
extern struct FrontVramLayout front_vram_layout;
extern Cache D_0016C580;
extern u8 startup_vif0_chain[];
extern u8 D_01FEBEF8[];
extern s32 armor_buffer, D_001D4B60, wrench_current_look, clank_texture_state;
extern u8 front_vram_clear_buffer[];
extern u8 popup_queue[];
extern u8 boot_recognised_argument_count;
extern s32 display_wide_buffer_enabled;
extern u8 D_001D5F08[];
__asm__(".extern D_001D551D, 16");
__asm__(".extern D_001D5520, 16");
__asm__(".extern D_001D4B64, 16");
__asm__(".extern D_001D4B60, 16");
__asm__(".extern D_001D4B90, 16");
__asm__(".extern D_001D4BA0, 16");
/* One-time startup: resets DMA and video, reboots the IOP and loads its modules, reads the disc
   table of contents and the first data from disc, sets up memory and GS areas, and takes the
   language and display aspect from the console settings. */
void boot_init(void)
{
    extern void reset_vif1_gif(void);
    extern s32 func_0012D678(s32);
    extern void front_video_reset_gs_mode(void);
    extern void init_dma(void);
    extern void front_video_mode_setup(s32);
    extern void vblank_count_handler();
    extern void sceGsSyncVCallback(void *);
    extern void packet_buffers_set_size(void);
    extern void init_memory_slots(void);
    extern void packet_buffers_reset(void);
    extern void install_packet_dma_handlers(void);
    extern void queue_frame_setup(void);
    extern void func_0012B300(s32);
    extern void cd_disk_ready_with_fallback(s32);
    extern s32 sce_sif_reboot_iop(void *);
    extern s32 sif_iop_sync(void);
    extern void func_00121FE8(s32);
    extern void DIntr(void);
    extern void sce_sif_init_iop_heap(void);
    extern void EIntr(void);
    extern s32 sce_lf_reset(void);
    extern void cd_set_dvd_media_mode(void);
    extern s32 sce_fs_reset(void);
    extern s32 func_0013D290(s32, s32, void *);
    extern void flush_cache_syscall(s32);
    extern void save_card_build_names(void *);
    extern void vif0_send_chain(u32);
    extern void LoadDiscToc(void *);
    extern void wad_decompress(u8 *, u32);
    extern s32 sce_sif_alloc_sys_memory(s32, s32, s32);
    extern s32 iop_module_load_from_ee(s32, s32, s32, s32, s32);
    extern void init_iop_upload_ring(void);
    extern void pads_init(void);
    extern void memcard_library_init(void);
    extern void screen_params_init(void);
    extern void view_projection_setup();
    extern void sound_init(void);
    extern void iop_heap_query_both(void);
    extern void stream_state_init(void);
    extern void gadget_buffers_init(void);
    extern s32 sce_scf_get_language(void);
    extern s32 sce_scf_get_screen_type(void);
    extern void fill_words(void *, s32, s32);
    extern s32 WaitGsPathsIdle(s32, s32);
    extern void front_end_image_load(void);
    extern s32 fonts_init_and_return(s32);
    extern void *popup_queue_reset();
    u32 work_buffer[512];
    u32 sentinel;
    Img *image_header;
    u8 *load_buffer;
    s32 iop_address;
    s32 armor_heap;
    reset_vif1_gif();
    func_0012D678(1);
    if (!boot_recognised_argument_count) { display_wide_buffer_enabled=0; game_settings.unk_AD=0; }
    front_video_reset_gs_mode();
    init_dma();
    front_video_mode_setup(1);
    sceGsSyncVCallback(vblank_count_handler);
    packet_buffers_set_size(); init_memory_slots(); packet_buffers_set_size();
    packet_buffers_reset(); install_packet_dma_handlers(); queue_frame_setup();
    func_0012B300(0); cd_disk_ready_with_fallback(0);
    while (!sce_sif_reboot_iop(D_001D5F08)) {}
    while (!sif_iop_sync()) {}
    func_00121FE8(0); DIntr(); sce_sif_init_iop_heap(); EIntr();
    sce_lf_reset(); func_0012B300(0); cd_disk_ready_with_fallback(0); cd_set_dvd_media_mode(); sce_fs_reset();
    func_0013D290(1000, 1, &work_buffer);
    flush_cache_syscall(0);
    game_settings.pal=1;
    save_card_build_names(&work_buffer);
    vif0_send_chain((u32)startup_vif0_chain);
    LoadDiscToc(D_01FEBEF8);
    load_buffer=D_01FF8000-(disc_toc.sectors<<11);
    func_0013D290(disc_toc.offset+disc_toc.base_64C, disc_toc.sectors, load_buffer);
    flush_cache_syscall(0);
    image_header=(Img *)IMAGE_HEADER_ADDRESS;
    wad_decompress(load_buffer, (u32)image_header);
    iop_address=sce_sif_alloc_sys_memory(0,0x78000,0);
    sentinel=0x8012FC00;
    iop_module_load_from_ee(image_header->off+(s32)image_header,image_header->size,iop_address,0x51,(s32)&sentinel-1);
    init_iop_upload_ring(); cd_disk_ready_with_fallback(0); pads_init();
    armor_heap=((Heap *)memory_regions)->heap;
    front_vram_layout.clut=0;
    front_vram_layout.unk_28=0x60000; front_vram_layout.unk_2C=0x70000; front_vram_layout.unk_30=0xB0000;
    front_vram_layout.high_vram=0xF0000; front_vram_layout.unk_38=0x160000; front_vram_layout.unk_3C=0x1D0000; front_vram_layout.unk_40=0x1E0000;
    armor_buffer=armor_heap;
    D_001D4B60=-1; wrench_current_look=-1; clank_texture_state=-1;
    D_0016C580.b=-1; D_0016C580.a=-1;
    cd_disk_ready_with_fallback(0); memcard_library_init(); screen_params_init(); view_projection_setup(); packet_buffers_reset();
    iop_heap_query_both(); cd_disk_ready_with_fallback(0); sound_init(); iop_heap_query_both();
    stream_state_init(); iop_heap_query_both(); gadget_buffers_init();
    if (!boot_recognised_argument_count) {
        switch(sce_scf_get_language()) {
        case 2: game_settings.language=2;break;
        case 3: game_settings.language=4;break;
        case 4: game_settings.language=3;break;
        case 5: game_settings.language=5;break;
        case 1: default: game_settings.language=0;break;
        }
    }
    if (!boot_recognised_argument_count) {
        switch(sce_scf_get_screen_type()) {
        case 1: game_settings.unk_AD=1;break;
        case 0: case 2: game_settings.unk_AD=0;break;
        }
    }
    fill_words(front_vram_clear_buffer,0x80808080,0x100);
    sceGsSetDefLoadImage(&work_buffer,0x3FFB,1,0,0,0,8,8);
    flush_cache_syscall(0);
    sceGsExecLoadImage(&work_buffer,front_vram_clear_buffer);
    WaitGsPathsIdle(0,0); front_end_image_load(); fonts_init_and_return(0);
    *(volatile u32 *)0x10000810 = 0x82;
    *(volatile u32 *)0x10000800 = 0;
    popup_queue_reset(popup_queue);
    iop_heap_query_both();
}
/* localdecomp:end func_00397FE8 */

/* localdecomp:start func_00398470 */
extern void fonts_init();
/* Calls `fonts_init` with p and returns p unchanged. */
s32 fonts_init_and_return(s32 value) {
    fonts_init(value);
    return value;
}
/* localdecomp:end func_00398470 */

extern u8 resource_block[];
extern s32 resource_block_pointers[];
extern InitMemorySlotsView D_002FC840[];
extern s32 D_001DA5D4;
extern void copy_memory_aligned();
/* localdecomp:start func_00398498 */
#include "vu0.h"
/*
 * Copies the data block of header to a fixed buffer, turning its directory of offsets into
 * pointers (zero means the start of the buffer). Then converts count four-word entries of source
 * into pairs of packed addresses relative to base.
 */
void particle_textures_init(struct ParticleTexturesHeader2 *header, s32 base, s32 *source, s32 count) {
    s32 *offsets = header->unk_10;
    s32 entry_count = header->entry_count;
    s32 data_offset = header->data_offset;
    s32 data_size = header->data_size;
    s32 i;
    for (i = 0; i < entry_count; i++, offsets++) {
        s32 offset = *offsets;
        if (offset == 0) resource_block_pointers[i] = (s32)resource_block;
        else resource_block_pointers[i] = offset - (data_offset - (s32)resource_block);
    }
    copy_memory_aligned(resource_block, (u8 *)header + data_offset, data_size);
    for (D_001DA5D4 = 0; D_001DA5D4 < count; D_001DA5D4++) {
        s32 first_page = *source++;
        s32 low_bits = *source++;
        s32 second_page = *source++;
        s32 extent = *source++;
        s32 log_extent;
        log_extent = plzcw_asm(extent);
        log_extent = 30 - log_extent;
        D_002FC840[D_001DA5D4].a = ((base + first_page) << 4) + low_bits;
        D_002FC840[D_001DA5D4].b = ((base + second_page) << 4) + log_extent;
    }
}
/* localdecomp:end func_00398498 */

ASM_FUNC("asm/handwritten", func_003985B8);

extern struct SkyData *sky_data;
/* localdecomp:start func_00398668 */
/*
 * Prepares a loaded sky: turns its offsets into pointers, rewrites each 16-byte texture entry (two
 * words shifted down by 4, then the log2 of two sizes) with its cached TEX0 cleared, and relocates
 * every layer and the layer's batches.
 */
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
/* localdecomp:end func_00398668 */

extern struct DiscToc disc_toc_00398808;
extern struct FrontVramLayout front_vram_layout_00398808;
extern s32 disc_read_update(s32);
extern s32 disc_read(s32, s32, s32);
extern s32 skin_get(void);
extern void sceGsSetDefLoadImage_short(void *, s16, s16, s32, s32, s32, s16, s16);
extern void flush_cache_syscall_short(s32);
extern void sceGsExecLoadImage_short(void *, void *);
extern s32 WaitGsPathsIdle_short(s32, s32);
/* localdecomp:start func_00398808 */
#include "vu0.h"
/* from boot_elf's `armor_load` (src/boot_elf/text/398A48.c), its twin */
typedef struct { s32 unk_00; u8 *buf; s32 count; s32 unk_0C; unsigned long regs[1]; } ArmorTextureState;
extern ArmorTextureState D_001D4B60_00398808 __attribute__((section(".sdata")));
extern void packet_wait_flags(s32);
/* Loads an armor: reads its textures from disc into the armor buffer, sends each one's palette
   and pixels to the GS and records its TEX0 value, then reads the armor's model over them. A
   positive `skin_get` (the worn skin) overrides the armor asked for. */
void armor_load(s32 requested_armor) {
    s32 armor;
    u8 buf[0x60];
    u8 *buffer;
    s32 *texture_offset;
    struct DiscToc *toc;
    struct FrontVramLayout *vram;
    s32 tex_index, tex_addr, clut_addr;
    packet_wait_flags(1);
    armor = requested_armor;
    buffer = D_001D4B60_00398808.buf;
    disc_read_update(1);
    if (skin_get() > 0) armor = skin_get();
    toc = &disc_toc_00398808;
    disc_read((s32)buffer, toc->unk_1EB8[armor].unk_08 + toc->base_1EB4, toc->unk_1EB8[armor].count2);
    texture_offset = (s32 *)(buffer + 4);
    vram = &front_vram_layout_00398808;
    clut_addr = vram->clut;
    tex_addr = vram->tex;
    D_001D4B60_00398808.count = *(s32 *)buffer;
    for (tex_index = 0; tex_index < D_001D4B60_00398808.count; tex_index++) {
        {
            s32 tex_block = tex_addr >> 8;
            struct ArmorLoadImage *image = buffer + *texture_offset;
            u8 *q20 = image->unk_20;
            s32 clut_block, width, buffer_width, width_log2, lz;
            sceGsSetDefLoadImage_short(buf, tex_block, 1, 0, 0, 0, 0x10, 0x10);
            clut_block = clut_addr >> 8;
            tex_addr += 0x400;
            flush_cache_syscall_short(0);
            texture_offset++;
            sceGsExecLoadImage_short(buf, q20);
            WaitGsPathsIdle_short(0, 0);
            width = image->width;
            lz = plzcw_asm(width);
            width_log2 = 30 - lz;
            buffer_width = width >> 6;
            if (buffer_width <= 0) buffer_width = 1;
            sceGsSetDefLoadImage_short(buf, clut_block, buffer_width, 0x1B, 0, 0, ((ArmorImageHeader *)image)->unk_08, ((ArmorImageHeader *)image)->unk_0C);
            flush_cache_syscall_short(0);
            sceGsExecLoadImage_short(buf, image->unk_420);
            WaitGsPathsIdle_short(0, 0);
            D_001D4B60_00398808.regs[tex_index] = (unsigned long)clut_block | ((unsigned long)buffer_width << 14) | ((unsigned long)0x1B << 20)
                | ((unsigned long)width_log2 << 26) | ((unsigned long)width_log2 << 30) | ((unsigned long)1 << 34)
                | ((unsigned long)tex_block << 37) | ((unsigned long)4 << 61);
            clut_addr += image->width * image->unk_0C * 4;
        }
    }
    disc_read((s32)buffer, disc_toc_00398808.unk_1EB8[armor].unk_00 + disc_toc_00398808.base_1EB4, disc_toc_00398808.unk_1EB8[armor].count);
}
/* localdecomp:end func_00398808 */

extern unsigned long preset_texture_table[3];
extern s32 armor_buffer;
extern s32 skin_get();
/* localdecomp:start func_00398A88 */
extern unsigned long preset_texture_table_f[3];
extern s32 D_002DDC30_f[];
extern s32 moby_class_table[];
extern s32 armor_buffer_f;
extern s32 armor_texture_count;
extern unsigned long armor_texture_tex0[1];
__asm__(".extern D_001D5F40_f, 4");
extern s32 D_001D5F40_f;
extern s32 moby_class_texture_remaps[];
typedef struct {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u8 pa[5];
    /* 0x0F */ u8 unk_0F;
    /* 0x10 */ u8 unk_10[4];
    /* 0x14 */ s32 unk_14;
} S_393C98_f;
extern struct ArmorPatchBlocks armor_patch_blocks[];
extern void armor_relocate();
extern void fill_words_f();
extern s32 skin_get_ff();
extern void copy_qwords();
/*
 * Installs the loaded armor: copies its textures' TEX0 values into the preset texture table,
 * relocates the model, sets up class 0's texture remap and copies the armor's `armor_patch_blocks`
 * block in front of the class's data.
 */
void armor_install(s32 armor) {
    s32 tex_index, texture_count;
    S_393C98_f *p;
    texture_count = armor_texture_count;
    for (tex_index = 0; tex_index < texture_count; tex_index++) {
        preset_texture_table_f[tex_index * 3] = armor_texture_tex0[tex_index];
        preset_texture_table_f[tex_index * 3 + 1] = 0xFFA0000000E0;
        preset_texture_table_f[tex_index * 3 + 2] = 0x40000400004000;
    }
    armor_relocate(armor_buffer_f, 0, &D_001D5F40_f);
    D_002DDC30_f[0] = 0xFFFC0000;
    fill_words_f(moby_class_texture_remaps, -1, 0x10);
    {
        S_393C98_f *p1 = ((S_393C98_f **)moby_class_table)[0];
        p1->unk_09 = p1->unk_08;
    }
    if (skin_get_ff() > 0) armor = skin_get_ff();
    p = ((S_393C98_f **)moby_class_table)[0];
    copy_qwords(p->unk_14 - (p->unk_0F << 4), armor_patch_blocks[armor].unk_00, armor_patch_blocks[armor].unk_04);
}
/* localdecomp:end func_00398A88 */

LINKER_REMNANT("asm/remnants", func_00398BA0);

extern s32 ship_model_buffer[];
extern s32 D_001D5F30;
/* localdecomp:start func_00398BB8 */
typedef struct {
    u8 unk_00[0x1284 + DISC_TOC_SHIFT];
    s32 base;
    u8 p3e28[0x1D60 - 0x1288];
    struct {
        s32 a;
        s32 b;
    } e[1];
} SelectTable;
extern HullScreenState D_0016C580_00398BB8;
extern SelectTable disc_toc_00398BB8;
__asm__(".extern D_001D5F30, 4");
extern void moby_class_relocate(s32, s32, void *, s32);

/* Loads ship hull n: reads its moby class from disc, gives it the current paint's TEX0 as its
   preset texture and relocates it. The number is kept in D_0016C580. */
void ship_load(s32 hull) {
    SelectTable *toc;
    s32 buffer;
    D_0016C580_00398BB8.hull = hull;
    packet_wait_flags(1);
    toc = &disc_toc_00398BB8;
    buffer = ship_model_buffer[0];
    disc_read(buffer, toc->e[hull].a + toc->base, toc->e[hull].b);
    preset_texture_table[0] = D_0016C580_00398BB8.unk_38;
    preset_texture_table[1] = 0xFFA0000000E0;
    preset_texture_table[2] = 0x40000400004000;
    moby_class_relocate(buffer, 0, &D_001D5F30, -1);
}
/* localdecomp:end func_00398BB8 */

extern PaintScreenState D_16C580_00398C80;
extern InitMemSlotsView disc_toc_00398C80;
extern struct FrontVramLayout front_vram_layout_00398C80;
extern s32 packet_buffer_index;
extern s32 packet_buffers[];
/* localdecomp:start func_00398C80 */
#include "vu0.h"
/* log `texture_slot_load`: from boot_elf twin `texture_slot_load` (398A48.c), callees renamed via frontend_pairs (3A96A8->3A92F0, 3A2B50->3A2750, 3A2AF0->3A26F0), aliases _00398C80. */
/* MATCH */
__asm__(".extern D_001DA05C, 16");

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ s32 width;
} InitMemSlotsBuffer;

/* Loads ship paint job n: reads the image from disc into the spare buffer, sends its palette and
   pixels to the paint's GS slot and keeps its TEX0 value. The number is kept in D_0016C580. */
void texture_slot_load(s32 paint_job) {
    u8 buf[0x60];
    PaintScreenState *ship = &D_16C580_00398C80;
    InitMemSlotsView *toc;
    struct FrontVramLayout *vram;
    u8 *buffer;
    u8 *pixels;
    s32 width, buffer_width, width_log2, lz;
    ship->paint_job = paint_job;
    packet_wait_flags(1);
    buffer = (u8 *)packet_buffers[1 - packet_buffer_index];
    disc_read_update(1);
    toc = &disc_toc_00398C80;
    pixels = buffer + 0x20;
    disc_read((s32)buffer, toc->e[paint_job].a + toc->unk_1284, toc->e[paint_job].b);
    vram = &front_vram_layout_00398C80;
    sceGsSetDefLoadImage_short(buf, vram->unk_18 >> 8, 1, 0, 0, 0, 0x10, 0x10);
    flush_cache_syscall_short(0);
    sceGsExecLoadImage_short(buf, pixels);
    WaitGsPathsIdle_short(0, 0);
    width = ((InitMemSlotsBuffer *)buffer)->width;
    lz = plzcw_asm(width);
    width_log2 = 30 - lz;
    buffer_width = width >> 6;
    if (buffer_width <= 0) buffer_width = 1;
    sceGsSetDefLoadImage_short(buf, vram->unk_2C >> 8, buffer_width, 0x1B, 0, 0, ((ArmorImageHeader *)buffer)->unk_08, ((ArmorImageHeader *)buffer)->unk_0C);
    flush_cache_syscall_short(0);
    sceGsExecLoadImage_short(buf, buffer + 0x420);
    WaitGsPathsIdle_short(0, 0);
    ship->unk_38 = (unsigned long)(vram->unk_2C >> 8) | ((unsigned long)buffer_width << 14) | ((unsigned long)0x1B << 20)
           | ((unsigned long)width_log2 << 26) | ((unsigned long)width_log2 << 30) | ((unsigned long)1 << 34)
           | ((unsigned long)(vram->unk_18 >> 8) << 37) | ((unsigned long)4 << 61);
}
/* localdecomp:end func_00398C80 */

extern void flush_cache_syscall_short();
