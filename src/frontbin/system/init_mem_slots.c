#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/init_mem_slots.h"
#include "enums/image_header.h"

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
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void fill_words();
typedef struct { u8 b[0x60]; } LoadImagePacket;
extern void flush_cache_syscall(s32);
extern s32 WaitGsPathsIdle(s32, s32);
extern void sceGsSetDefLoadImage(LoadImagePacket *, s16, s16, s16, s16, s16, s16, s16);
extern void sceGsExecLoadImage(LoadImagePacket *, u8 *);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void reset_vif1_gif(void), sceGsResetGraph(s32, s32, s32, s32);
extern void *popup_queue_reset();
/* --- end of declarations from other files --- */

extern s32 exec_boot_option[];
extern s32 exec_program_path[];
extern s32 D_001D9F4C;
extern s32 exec_argv;
extern void encode_boot_options();
extern void shutdown_and_exec();
typedef struct { u8 pad[0x10]; s32 a; u16 b; u8 pad2[0x1A]; } S_3934E8;
/* localdecomp:start func_00397D48 */
__asm__(".extern D_001D9F48_f, 4");
extern s32 exec_boot_option_f[];
extern s32 exec_program_path_f[];
extern s32 D_001D9F4C_f;
extern s32 exec_argv_f;
extern void encode_boot_options_f();
extern void shutdown_and_exec_f();
typedef struct { u8 pad[0x10]; s32 a; u16 b; u8 pad2[0x1A]; } S_3934E8_f;
/* Builds a two-entry argument list (a buffer, and a copy of the 6 bytes at `exec_boot_option` that
   `encode_boot_options` extends from offset 5) and hands it with the path `exec_program_path` to `shutdown_and_exec`,
   probably to launch another executable. Both arguments are unused. */
void exec_disc_program(s32 x, s32 y) {
    S_3934E8_f arg_buffer;
    s32 *path;
    s32 *second_arg;
    path = exec_program_path_f;
    second_arg = &arg_buffer.a;
    D_001D9F4C_f = (s32)second_arg;
    arg_buffer.a = exec_boot_option_f[0];
    arg_buffer.b = ((u16 *)exec_boot_option_f)[2];
    exec_argv_f = (s32)&arg_buffer;
    encode_boot_options_f((u8 *)second_arg + 5);
    shutdown_and_exec_f(path, 2, &exec_argv_f);
}
/* localdecomp:end func_00397D48 */

LINKER_REMNANT("asm/remnants", func_00397DB0);

/* localdecomp:start func_00397DD0 */
extern void func_00123C90(void);
extern void func_00123C20(void);

/* Calls func_00123C90 and then func_00123C20. */
void func_00397DD0(void) {
    func_00123C90();
    func_00123C20();
}
/* localdecomp:end func_00397DD0 */

/* localdecomp:start func_00397DF8 */
extern s32 sif_set_dma_syscall();
extern s32 sif_dma_status_syscall();
extern s32 boot_iop_load_module_buffer_no_result();
extern void func_00397DD0_00397DF8(void);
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
    func_00397DD0_00397DF8();
    return result;
}
/* localdecomp:end func_00397DF8 */

/* `init_memory_slots`: from the US C of func_00393580 (rac3-uya-decomp, commit 13cf5c5), matched here with
   this file's flags. */


/* localdecomp:start func_00397EA8 */
extern u8 memory_regions_00397EA8[];
extern u8 D_3F33BF[];
extern u8 D_01FF8000[];
extern u8 D_01FFC000[];
/* Retail reaches `packet_buffer_size` with lui/lw in one register (the low half folded into the load
   offset), not through $gp: the assembler's expansion of a load from a global it does not know
   to be small (SN's single-pass Ps2EeAs had not seen its size yet). It is declared sized (gcc
   leaves the load to the assembler as one macro) with an `.extern X, 16` hint before its first use (docs/wiki/Matching-Patterns.md). */
extern u32 packet_buffer_size;
__asm__(".extern D_001DA058, 16");
extern s32 func_0011A264(s32, s32, s32);
/* Fills the table of memory region addresses: the areas after the program image (two level-sized
   buffers and a 1 MiB block) and the reservations counted down from the top of memory. */
void init_memory_slots(void) {
    u32 *slots = (u32 *)memory_regions_00397EA8;
    u32 high_end;
    func_0011A264((s32)slots, 0, 0xA0);
    high_end = (u32)D_01FFC000;
    slots[0] = 0;
    slots[1] = 0x100000;
    slots[2] = (u32)D_3F33BF & 0xFFFFF000;
    slots[3] = slots[2];
    slots[4] = slots[3] + packet_buffer_size;
    slots[5] = slots[4] + packet_buffer_size;
    slots[6] = slots[5] + 0x100000;
    slots[0x22] = (u32)D_01FF8000;
    slots[0x21] = slots[0x22] - 0x40000;
    slots[0x20] = slots[0x21] - 0x64000;
    slots[0x1F] = slots[0x20];
    slots[0x1E] = slots[0x1F] - 0x2C000;
    slots[0x1D] = slots[0x1E] - 0x8000;
    slots[0x1C] = slots[0x1D] - 0x14000;
    slots[0x1A] = slots[6];
    slots[0x23] = high_end;
    slots[0x1B] = slots[0x1C];
    slots[0x24] = 0x7000000;
    slots[0x25] = 0x7100000;
    slots[0x26] = 0x7180000;
    slots[0x27] = 0x7200000;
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
typedef struct { s32 state; u8 pad4[0xA9]; u8 mode; u8 padAE[9]; u8 language; } GameSettings;
typedef struct { u8 pad0[0x64C]; s32 base; u8 pad650[8]; s32 offset; s32 sectors; } StartupDiscToc;
typedef struct { u8 pad[0x78]; s32 heap; } Heap_00397FE8;
typedef struct { u8 pad[0x24]; s32 a,b,c,d,e,f,g,h; } StartupVramLayout;
typedef struct { u8 pad[0x18]; s32 a; u8 pad1C[0x14]; s32 b; } Cache_00397FE8;
typedef struct { u8 pad[0x40]; s32 off; s32 size; } Img_00397FE8;
extern GameSettings game_settings;
extern StartupDiscToc disc_toc;
extern u8 memory_regions_00397EA8[];
extern StartupVramLayout front_vram_layout;
extern Cache_00397FE8 D_0016C580;
extern u8 startup_vif0_chain[];
extern u8 D_01FEBEF8[];
extern u8 D_01FF8000[];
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
    extern void func_003A8500(void);
    extern void pads_init(void);
    extern void memcard_library_init(void);
    extern void screen_params_init(void);
    extern void view_projection_setup();
    extern void sound_init(void);
    extern void func_00397DD0(void);
    extern void stream_state_init(void);
    extern void gadget_buffers_init(void);
    extern s32 sce_scf_get_language(void);
    extern s32 sce_scf_get_screen_type(void);
    extern void fill_words(void *, s32, s32);
    extern s32 WaitGsPathsIdle(s32, s32);
    extern void front_end_image_load(void);
    extern s32 func_00398470(s32);
    extern void *popup_queue_reset();
    u32 work_buffer[512];
    u32 sentinel;
    Img_00397FE8 *image_header;
    u8 *load_buffer;
    s32 iop_address;
    s32 armor_heap;
    reset_vif1_gif();
    func_0012D678(1);
    if (!boot_recognised_argument_count) { display_wide_buffer_enabled=0; game_settings.mode=0; }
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
    game_settings.state=1;
    save_card_build_names(&work_buffer);
    vif0_send_chain((u32)startup_vif0_chain);
    LoadDiscToc(D_01FEBEF8);
    load_buffer=D_01FF8000-(disc_toc.sectors<<11);
    func_0013D290(disc_toc.offset+disc_toc.base, disc_toc.sectors, load_buffer);
    flush_cache_syscall(0);
    image_header=(Img_00397FE8 *)IMAGE_HEADER_ADDRESS;
    wad_decompress(load_buffer, (u32)image_header);
    iop_address=sce_sif_alloc_sys_memory(0,0x78000,0);
    sentinel=0x8012FC00;
    iop_module_load_from_ee(image_header->off+(s32)image_header,image_header->size,iop_address,0x51,(s32)&sentinel-1);
    func_003A8500(); cd_disk_ready_with_fallback(0); pads_init();
    armor_heap=((Heap_00397FE8 *)memory_regions_00397EA8)->heap;
    front_vram_layout.a=0;
    front_vram_layout.b=0x60000; front_vram_layout.c=0x70000; front_vram_layout.d=0xB0000;
    front_vram_layout.e=0xF0000; front_vram_layout.f=0x160000; front_vram_layout.g=0x1D0000; front_vram_layout.h=0x1E0000;
    armor_buffer=armor_heap;
    D_001D4B60=-1; wrench_current_look=-1; clank_texture_state=-1;
    D_0016C580.b=-1; D_0016C580.a=-1;
    cd_disk_ready_with_fallback(0); memcard_library_init(); screen_params_init(); view_projection_setup(); packet_buffers_reset();
    func_00397DD0(); cd_disk_ready_with_fallback(0); sound_init(); func_00397DD0();
    stream_state_init(); func_00397DD0(); gadget_buffers_init();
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
        case 1: game_settings.mode=1;break;
        case 0: case 2: game_settings.mode=0;break;
        }
    }
    fill_words(front_vram_clear_buffer,0x80808080,0x100);
    sceGsSetDefLoadImage(&work_buffer,0x3FFB,1,0,0,0,8,8);
    flush_cache_syscall(0);
    sceGsExecLoadImage(&work_buffer,front_vram_clear_buffer);
    WaitGsPathsIdle(0,0); front_end_image_load(); func_00398470(0);
    *(volatile u32 *)0x10000810 = 0x82;
    *(volatile u32 *)0x10000800 = 0;
    popup_queue_reset(popup_queue);
    func_00397DD0();
}
/* localdecomp:end func_00397FE8 */

/* localdecomp:start func_00398470 */
extern void fonts_init();
/* Calls `fonts_init` with p and returns p unchanged. */
s32 func_00398470(s32 value) {
    fonts_init(value);
    return value;
}
/* localdecomp:end func_00398470 */

extern u8 resource_block[];
extern s32 resource_block_pointers[];
typedef struct { s32 a, b; } P_3936A8;
extern P_3936A8 D_002FC840[];
extern s32 D_001DA5D4;
extern void copy_memory_aligned();
/* localdecomp:start func_00398498 */
#include "vu0.h"
/* Copies the data block of header to a fixed buffer, turning its directory of offsets into
   pointers (zero means the start of the buffer). Then converts count four-word entries of source
   into pairs of packed addresses relative to base. Twin of func_00398878 in boot_elf. */
void particle_textures_init(s32 *header, s32 base, s32 *source, s32 count) {
    s32 *offsets = header + 4;
    s32 entry_count = header[0];
    s32 data_offset = header[2];
    s32 data_size = header[3];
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

typedef struct { unsigned long z; s16 h8; s16 hA; s16 hC; s16 hE; } SkyTexture;
typedef struct { s16 h0; s16 h2; s16 h4; u8 p6[0x1A]; s32 f20; } SkyLayer;
typedef struct { u8 p0[4]; s16 h4; s16 h6; u8 p8[4]; s16 hC; u8 pE[2]; s32 f10; s32 f14; s32 f18; s32 f1C; s32 f20[1]; } SkyHeader;
extern SkyHeader *sky_data;
/* localdecomp:start func_00398668 */
/* Prepares a loaded sky: turns its offsets into pointers, rewrites each 16-byte texture entry
   (two words shifted down by 4, then the log2 of two sizes) with its cached TEX0 cleared, and
   relocates every layer and the layer's batches. Twin of func_00398A48 in boot_elf. */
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
/* localdecomp:end func_00398668 */

typedef struct { s32 a, b, c, d; } ArmorTocEntry;
typedef struct { u8 p0[0x1EB4]; s32 x1EB4; ArmorTocEntry e[1]; } ArmorDiscToc;
typedef struct { u8 p0[0x10]; s32 x10; u8 p14[0x10]; s32 x24; } ArmorVramLayout;
typedef struct { u8 p0[8]; s16 h8; u8 pA[2]; s16 hC; } ArmorImageHeader;
extern ArmorDiscToc disc_toc_00398808;
extern ArmorVramLayout front_vram_layout_00398808;
extern unsigned long armor_texture_tex0_short[1];
extern s32 disc_read_update(s32);
extern s32 disc_read(s32, s32, s32);
extern s32 skin_get(void);
extern void sceGsSetDefLoadImage_short(void *, s16, s16, s32, s32, s32, s16, s16);
extern void flush_cache_syscall_short(s32);
extern void sceGsExecLoadImage_short(void *, void *);
extern s32 WaitGsPathsIdle_short(s32, s32);
/* localdecomp:start func_00398808 */
#include "vu0.h"
/* from boot_elf's func_00398BE8 (src/boot_elf/text/398A48.c), its twin */
typedef struct { s32 x0; u8 *buf; s32 count; s32 xC; unsigned long regs[1]; } ArmorTextureState;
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
    ArmorDiscToc *toc;
    ArmorVramLayout *vram;
    s32 tex_index, tex_addr, clut_addr;
    packet_wait_flags(1);
    armor = requested_armor;
    buffer = D_001D4B60_00398808.buf;
    disc_read_update(1);
    if (skin_get() > 0) armor = skin_get();
    toc = &disc_toc_00398808;
    disc_read((s32)buffer, toc->e[armor].c + toc->x1EB4, toc->e[armor].d);
    texture_offset = (s32 *)(buffer + 4);
    vram = &front_vram_layout_00398808;
    clut_addr = vram->x24;
    tex_addr = vram->x10;
    D_001D4B60_00398808.count = *(s32 *)buffer;
    for (tex_index = 0; tex_index < D_001D4B60_00398808.count; tex_index++) {
        {
            s32 tex_block = tex_addr >> 8;
            u8 *image = buffer + *texture_offset;
            u8 *q20 = image + 0x20;
            s32 clut_block, width, buffer_width, width_log2, lz;
            sceGsSetDefLoadImage_short(buf, tex_block, 1, 0, 0, 0, 0x10, 0x10);
            clut_block = clut_addr >> 8;
            tex_addr += 0x400;
            flush_cache_syscall_short(0);
            texture_offset++;
            sceGsExecLoadImage_short(buf, q20);
            WaitGsPathsIdle_short(0, 0);
            width = *(s32 *)(image + 8);
            lz = plzcw_asm(width);
            width_log2 = 30 - lz;
            buffer_width = width >> 6;
            if (buffer_width <= 0) buffer_width = 1;
            sceGsSetDefLoadImage_short(buf, clut_block, buffer_width, 0x1B, 0, 0, ((ArmorImageHeader *)image)->h8, ((ArmorImageHeader *)image)->hC);
            flush_cache_syscall_short(0);
            sceGsExecLoadImage_short(buf, image + 0x420);
            WaitGsPathsIdle_short(0, 0);
            D_001D4B60_00398808.regs[tex_index] = (unsigned long)clut_block | ((unsigned long)buffer_width << 14) | ((unsigned long)0x1B << 20)
                | ((unsigned long)width_log2 << 26) | ((unsigned long)width_log2 << 30) | ((unsigned long)1 << 34)
                | ((unsigned long)tex_block << 37) | ((unsigned long)4 << 61);
            clut_addr += *(s32 *)(image + 8) * *(s32 *)(image + 0xC) * 4;
        }
    }
    disc_read((s32)buffer, disc_toc_00398808.e[armor].a + disc_toc_00398808.x1EB4, disc_toc_00398808.e[armor].b);
}
/* localdecomp:end func_00398808 */

extern unsigned long preset_texture_table[3];
extern s32 D_002DDC30[];
extern s32 moby_class_table[];
extern s32 armor_buffer;
extern s32 armor_texture_count;
extern unsigned long armor_texture_tex0[1];
extern s32 D_001D5F40;
extern s32 moby_class_texture_remaps[];
typedef struct { u8 p0[8]; u8 f8; u8 f9; u8 pa[5]; u8 fF; u8 p10[4]; s32 f14; } ArmorMobyClass;
typedef struct { s32 a; s32 b; } ArmorPatchBlock;
extern ArmorPatchBlock armor_patch_blocks[];
extern void fill_words();
extern s32 skin_get();
extern void copy_qwords();
/* localdecomp:start func_00398A88 */
extern unsigned long preset_texture_table_f[3];
extern s32 D_002DDC30_f[];
extern s32 moby_class_table_f[];
extern s32 armor_buffer_f;
extern s32 armor_texture_count_f;
extern unsigned long armor_texture_tex0_f[1];
__asm__(".extern D_001D5F40_f, 4");
extern s32 D_001D5F40_f;
extern s32 moby_class_texture_remaps_f[];
typedef struct { u8 p0[8]; u8 f8; u8 f9; u8 pa[5]; u8 fF; u8 p10[4]; s32 f14; } S_393C98_f;
typedef struct { s32 a; s32 b; } E_393C98_f;
extern E_393C98_f armor_patch_blocks_f[];
extern void armor_relocate();
extern void fill_words_f();
extern s32 skin_get_ff();
extern void copy_qwords_f();
/* Installs the loaded armor: copies its textures' TEX0 values into the preset texture table,
   relocates the model, sets up class 0's texture remap and copies the armor's `armor_patch_blocks` block
   in front of the class's data at +0x14. */
void armor_install(s32 armor) {
    s32 tex_index, texture_count;
    S_393C98_f *p;
    texture_count = armor_texture_count_f;
    for (tex_index = 0; tex_index < texture_count; tex_index++) {
        preset_texture_table_f[tex_index * 3] = armor_texture_tex0_f[tex_index];
        preset_texture_table_f[tex_index * 3 + 1] = 0xFFA0000000E0;
        preset_texture_table_f[tex_index * 3 + 2] = 0x40000400004000;
    }
    armor_relocate(armor_buffer_f, 0, &D_001D5F40_f);
    D_002DDC30_f[0] = 0xFFFC0000;
    fill_words_f(moby_class_texture_remaps_f, -1, 0x10);
    {
        S_393C98_f *p1 = ((S_393C98_f **)moby_class_table_f)[0];
        p1->f9 = p1->f8;
    }
    if (skin_get_ff() > 0) armor = skin_get_ff();
    p = ((S_393C98_f **)moby_class_table_f)[0];
    copy_qwords_f(p->f14 - (p->fF << 4), armor_patch_blocks_f[armor].a, armor_patch_blocks_f[armor].b);
}
/* localdecomp:end func_00398A88 */

LINKER_REMNANT("asm/remnants", func_00398BA0);

typedef struct { u8 p0[0x18]; s32 f18; u8 p1c[0x1C]; unsigned long f38; } HullScreenState;
typedef struct { u8 p0[0x1284]; s32 f1284; u8 p1[0xAD8]; struct { s32 a; s32 b; } e[1]; } S_160C40_00393DC8;
extern HullScreenState D_16C580;
extern S_160C40_00393DC8 disc_toc_short;
extern s32 ship_model_buffer[];
extern unsigned long preset_texture_table[3];
extern s32 D_001D5F30;
extern void packet_wait_flags(s32);
extern s32 disc_read(s32, s32, s32);
/* localdecomp:start func_00398BB8 */
typedef struct {
    u8 p0[0x18];
    s32 f18;
    u8 p1c[0x1C];
    unsigned long f38;
} SelectState;
typedef struct {
    u8 p0[0x1284];
    s32 base;
    u8 p3e28[0x1D60 - 0x1288];
    struct {
        s32 a;
        s32 b;
    } e[1];
} SelectTable;
extern SelectState D_0016C580_00398BB8;
extern SelectTable disc_toc_00398BB8;
extern s32 ship_model_buffer[];
extern unsigned long preset_texture_table[3];
__asm__(".extern D_001D5F30, 4");
extern s32 D_001D5F30;
extern void packet_wait_flags(s32);
extern s32 disc_read(s32, s32, s32);
extern void moby_class_relocate(s32, s32, void *, s32);

/* Loads ship hull n: reads its moby class from disc, gives it the current paint's TEX0 as its
   preset texture and relocates it. The number is kept in D_0016C580. */
void ship_load(s32 hull) {
    SelectTable *toc;
    s32 buffer;
    D_0016C580_00398BB8.f18 = hull;
    packet_wait_flags(1);
    toc = &disc_toc_00398BB8;
    buffer = ship_model_buffer[0];
    disc_read(buffer, toc->e[hull].a + toc->base, toc->e[hull].b);
    preset_texture_table[0] = D_0016C580_00398BB8.f38;
    preset_texture_table[1] = 0xFFA0000000E0;
    preset_texture_table[2] = 0x40000400004000;
    moby_class_relocate(buffer, 0, &D_001D5F30, -1);
}
/* localdecomp:end func_00398BB8 */

typedef struct { u8 p0[0x30]; s32 x30; u8 p34[4]; unsigned long x38; } PaintScreenState;
typedef struct { u8 p0[0x1284]; s32 f1284; u8 p1[0xAF0]; struct { s32 a; s32 b; } e[1]; } S_160C40_00393E90;
typedef struct { u8 p0[0x18]; s32 x18; u8 p1c[0x10]; s32 x2C; } PaintVramLayout;
typedef struct { u8 p0[8]; s16 h8; u8 pA[2]; s16 hC; } PaintImageHeader;
extern PaintScreenState D_16C580_00398C80;
extern S_160C40_00393E90 disc_toc_00398C80;
extern PaintVramLayout front_vram_layout_00398C80;
extern s32 packet_buffer_index;
extern s32 packet_buffers[];
extern s32 disc_read_update(s32);
extern s32 disc_read(s32, s32, s32);
extern void sceGsSetDefLoadImage_short(void *, s16, s16, s32, s32, s32, s16, s16);
extern void flush_cache_syscall_short(s32);
extern void sceGsExecLoadImage_short(void *, void *);
extern s32 WaitGsPathsIdle_short(s32, s32);
/* localdecomp:start func_00398C80 */
#include "vu0.h"
/* log `texture_slot_load`: from boot_elf twin func_00399060 (398A48.c), callees renamed via frontend_pairs (3A96A8->3A92F0, 3A2B50->3A2750, 3A2AF0->3A26F0), aliases _00398C80. */
/* MATCH */
__asm__(".extern D_001DA05C, 16");
extern s32 packet_buffer_index;
/* Loads ship paint job n: reads the image from disc into the spare buffer, sends its palette and
   pixels to the paint's GS slot and keeps its TEX0 value. The number is kept in D_0016C580. */
void texture_slot_load(s32 paint_job) {
    u8 buf[0x60];
    PaintScreenState *ship = &D_16C580_00398C80;
    S_160C40_00393E90 *toc;
    PaintVramLayout *vram;
    u8 *buffer;
    u8 *pixels;
    s32 width, buffer_width, width_log2, lz;
    ship->x30 = paint_job;
    packet_wait_flags(1);
    buffer = (u8 *)packet_buffers[1 - packet_buffer_index];
    disc_read_update(1);
    toc = &disc_toc_00398C80;
    pixels = buffer + 0x20;
    disc_read((s32)buffer, toc->e[paint_job].a + toc->f1284, toc->e[paint_job].b);
    vram = &front_vram_layout_00398C80;
    sceGsSetDefLoadImage_short(buf, vram->x18 >> 8, 1, 0, 0, 0, 0x10, 0x10);
    flush_cache_syscall_short(0);
    sceGsExecLoadImage_short(buf, pixels);
    WaitGsPathsIdle_short(0, 0);
    width = *(s32 *)(buffer + 8);
    lz = plzcw_asm(width);
    width_log2 = 30 - lz;
    buffer_width = width >> 6;
    if (buffer_width <= 0) buffer_width = 1;
    sceGsSetDefLoadImage_short(buf, vram->x2C >> 8, buffer_width, 0x1B, 0, 0, ((PaintImageHeader *)buffer)->h8, ((PaintImageHeader *)buffer)->hC);
    flush_cache_syscall_short(0);
    sceGsExecLoadImage_short(buf, buffer + 0x420);
    WaitGsPathsIdle_short(0, 0);
    ship->x38 = (unsigned long)(vram->x2C >> 8) | ((unsigned long)buffer_width << 14) | ((unsigned long)0x1B << 20)
           | ((unsigned long)width_log2 << 26) | ((unsigned long)width_log2 << 30) | ((unsigned long)1 << 34)
           | ((unsigned long)(vram->x18 >> 8) << 37) | ((unsigned long)4 << 61);
}
/* localdecomp:end func_00398C80 */

typedef struct { s32 off; s32 size; } E_94060;
typedef struct { u8 p0[0x18]; s32 f18; s32 f1C; E_94060 e[5]; } B_94060;
typedef struct { u8 p0[4]; s32 f4; s32 f8; s32 fC; s32 f10; u8 p14[0x40]; s32 f54; s32 f58; s32 f5C; s32 f60; s32 f64; u8 p68[0x2C]; s32 f94; u8 p98[4]; s32 f9C; s32 fA0; s32 fA4; } G_94060;
typedef struct { u8 p0[0x10]; s32 f10; } Q_94060;
extern B_94060 *front_level_archive;
extern int D_001D9EA0_00398E50;
extern s32 hud_bank_sizes[5];
extern u8 D_001D5F50[];
extern u8 D_001D5F60[];
extern u8 D_001D5F70[];
extern u8 D_001D5F80[];
extern u8 D_001D5F90[];
extern s32 hud_anim_defs;
extern s32 hud_frame_refs;
extern s32 hud_image_pages;
extern s32 hud_palette_pages;
extern Q_94060 memory_regions[];
extern s32 hud_heap_alloc();
extern void copy_qwords();
extern void archive_chunk_decompress();
extern s32 queue_buffer_upload();
extern void hud_upload_bank();
extern void flush_cache_syscall_short();
extern void hud_link_bank();
extern void hud_vram_free();
