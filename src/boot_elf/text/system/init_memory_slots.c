#include "common.h"
#include "names/boot_elf.h"
#include "names/boot_elf/single/d_00160c40.h"
#include "names/variants/boot_elf/text/system/init_memory_slots.h"
#include "enums/image_header.h"
#include "vu0.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void boot_init(void);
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

LINKER_REMNANT("asm/boot_elf/remnants", func_00398190);

LINKER_REMNANT("asm/boot_elf/remnants", func_003981AC);

/* localdecomp:start func_003981B0 */
extern void func_00123C90(void);
extern void func_00123C20(void);

/* Calls func_00123C90 and then func_00123C20. */
void func_003981B0(void) {
    func_00123C90();
    func_00123C20();
}
/* localdecomp:end func_003981B0 */

/* localdecomp:start func_003981D8 */
extern s32 sif_set_dma_syscall();
extern s32 sif_dma_status_syscall();
extern s32 boot_iop_load_module_buffer_no_result();
extern void func_003981B0(void);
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
    func_003981B0();
    return result;
}
/* localdecomp:end func_003981D8 */

extern u8 packet_buffer_info_00398288[];
extern u8 D_3F3777[];
extern u8 D_01FF8000[];
extern u8 D_01FFC000[];
extern u32 packet_buffer_size;
extern s32 func_0011A264(s32, s32, s32);
/* localdecomp:start func_00398288 */
/* `init_memory_slots`: from the US C of func_00393580 (rac3-uya-decomp, commit 13cf5c5), matched here with
   this file's flags. */


extern u8 packet_buffer_info_00398288_00398288[];
extern u8 D_003F3777[];
extern u8 D_01FF8000_00398288[];
extern u8 D_01FFC000_00398288[];
/* Retail reaches `packet_buffer_size_00398288` with lui/lw in one register (the low half folded into the load
   offset), not through $gp: the assembler's expansion of a load from a global it does not know
   to be small (SN's single-pass Ps2EeAs had not seen its size yet). It is declared sized (gcc
   leaves the load to the assembler as one macro) with an `.extern X, 16` hint before its first use (docs/wiki/Matching-Patterns.md). */
extern u32 packet_buffer_size_00398288;
__asm__(".extern D_001DA058_00398288, 16");
extern s32 func_0011A264_00398288(s32, s32, s32);
/* Fills the table of memory region addresses: the areas after the program image (two level-sized
   buffers and a 1 MiB block) and the reservations counted down from the top of memory. */
void init_memory_slots(void) {
    u32 *slots = (u32 *)packet_buffer_info_00398288_00398288;
    u32 high_end;
    func_0011A264_00398288((s32)slots, 0, 0xA0);
    high_end = (u32)D_01FFC000_00398288;
    slots[0] = 0;
    slots[1] = 0x100000;
    slots[2] = (u32)D_003F3777 & 0xFFFFF000;
    slots[3] = slots[2];
    slots[4] = slots[3] + packet_buffer_size_00398288;
    slots[5] = slots[4] + packet_buffer_size_00398288;
    slots[6] = slots[5] + 0x100000;
    slots[0x22] = (u32)D_01FF8000_00398288;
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
/* localdecomp:end func_00398288 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003983A8);

/* localdecomp:start func_003983C8 */
typedef struct { s32 state; u8 pad4[0xA9]; u8 mode; u8 padAE[9]; u8 language; } BootSettings;
typedef struct { u8 pad0[0x64C]; s32 base; u8 pad650[8]; s32 offset; s32 sectors; } DiscTocBootView;
typedef struct { u8 pad[0x78]; s32 heap; } Heap_003983C8;
typedef struct { u8 pad[0x24]; s32 a, b, c, d, e, f, g, h; } GsBufferLayout;
typedef struct { u8 pad[0x18]; s32 a; u8 pad1C[0x14]; s32 b; } Cache_003983C8;
typedef struct { u8 pad[0x40]; s32 off; s32 size; } ImgHdr_003983C8;
extern BootSettings display_is_50hz;
extern DiscTocBootView disc_toc;
extern Heap_003983C8 packet_buffer_info;
extern GsBufferLayout gs_buffer_addresses;
extern Cache_003983C8 D_0016C580;
extern u8 D_0010F1A0[];
extern u8 D_01FEBEF8[];
extern u8 D_01FF8000[];
extern s32 armor_buffer, D_001D4B60, wrench_current_look, clank_texture_state;
extern u8 front_vram_clear_buffer[];
extern u8 boot_movie_queue[];
extern u8 boot_recognised_argument_count;
extern s32 video_wide_buffer;
extern u8 D_001D5F08[];
__asm__(".extern D_001D551D, 16");
__asm__(".extern D_001D5520, 16");
__asm__(".extern D_001D4B64, 16");
__asm__(".extern D_001D4B60, 16");
__asm__(".extern D_001D4B90, 16");
__asm__(".extern D_001D4BA0, 16");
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
extern void vif0_send_chain(u32);
extern void LoadDiscToc(void *);
extern void wad_decompress(u8 *, u32);
extern s32 sce_sif_alloc_sys_memory(s32, s32, s32);
extern s32 iop_module_load_from_ee(s32, s32, s32, s32, s32);
extern void func_003A8900(void);
extern void pads_init(void);
extern void memcard_library_init(void);
extern void screen_params_init(void);
extern void view_projection_setup();
extern void sound_init(void);
extern void func_003981B0(void);
extern void stream_state_init(void);
extern void gadget_buffers_init(void);
extern s32 sce_scf_get_language(void);
extern s32 sce_scf_get_screen_type(void);
extern void fill_words(void *, s32, s32);
extern void sceGsSetDefLoadImage(void *, s16, s16, s32, s32, s32, s16, s16);
extern void sceGsExecLoadImage(void *, void *);
extern s32 WaitGsPathsIdle(s32, s32);
extern void front_end_image_load(void);
extern s32 func_00398850(s32);
extern void popup_queue_reset(void *);
/* One-time startup: resets DMA and video, reboots the IOP and loads its modules, reads the disc
   table of contents and the first data from disc, sets up memory and GS areas, and takes the
   language and display aspect from the console settings. */
void boot_init(void)
{
    extern void save_card_build_names(void *);
    u32 work_buffer[512];
    u32 sentinel;
    ImgHdr_003983C8 *image_header;
    u8 *load_buffer;
    s32 iop_address;
    s32 armor_heap;
    reset_vif1_gif();
    func_0012D678(1);
    if (!boot_recognised_argument_count) { video_wide_buffer = 0; display_is_50hz.mode = 0; }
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
    display_is_50hz.state = 1;
    save_card_build_names(&work_buffer);
    vif0_send_chain((u32)D_0010F1A0);
    LoadDiscToc(D_01FEBEF8);
    load_buffer = D_01FF8000 - (disc_toc.sectors << 11);
    func_0013D290(disc_toc.offset + disc_toc.base, disc_toc.sectors, load_buffer);
    flush_cache_syscall(0);
    image_header = (ImgHdr_003983C8 *)IMAGE_HEADER_ADDRESS;
    wad_decompress(load_buffer, (u32)image_header);
    iop_address = sce_sif_alloc_sys_memory(0, 0x78000, 0);
    sentinel = 0x8012FC00;
    iop_module_load_from_ee(image_header->off + (s32)image_header, image_header->size, iop_address, 0x51, (s32)&sentinel - 1);
    func_003A8900(); cd_disk_ready_with_fallback(0); pads_init();
    armor_heap = packet_buffer_info.heap;
    gs_buffer_addresses.a = 0;
    gs_buffer_addresses.b = 0x60000; gs_buffer_addresses.c = 0x70000; gs_buffer_addresses.d = 0xB0000;
    gs_buffer_addresses.e = 0xF0000; gs_buffer_addresses.f = 0x160000; gs_buffer_addresses.g = 0x1D0000; gs_buffer_addresses.h = 0x1E0000;
    armor_buffer = armor_heap;
    D_001D4B60 = -1; wrench_current_look = -1; clank_texture_state = -1;
    D_0016C580.b = -1; D_0016C580.a = -1;
    cd_disk_ready_with_fallback(0); memcard_library_init(); screen_params_init(); view_projection_setup(); packet_buffers_reset();
    func_003981B0(); cd_disk_ready_with_fallback(0); sound_init(); func_003981B0();
    stream_state_init(); func_003981B0(); gadget_buffers_init();
    if (!boot_recognised_argument_count) {
        switch (sce_scf_get_language()) {
        case 2: display_is_50hz.language = 2; break;
        case 3: display_is_50hz.language = 4; break;
        case 4: display_is_50hz.language = 3; break;
        case 5: display_is_50hz.language = 5; break;
        case 1: default: display_is_50hz.language = 0; break;
        }
    }
    if (!boot_recognised_argument_count) {
        switch (sce_scf_get_screen_type()) {
        case 1: display_is_50hz.mode = 1; break;
        case 0: case 2: display_is_50hz.mode = 0; break;
        }
    }
    fill_words(front_vram_clear_buffer, 0x80808080, 0x100);
    sceGsSetDefLoadImage(&work_buffer, 0x3FFB, 1, 0, 0, 0, 8, 8);
    flush_cache_syscall(0);
    sceGsExecLoadImage(&work_buffer, front_vram_clear_buffer);
    WaitGsPathsIdle(0, 0); front_end_image_load(); func_00398850(0);
    *(volatile u32 *)0x10000810 = 0x82;
    *(volatile u32 *)0x10000800 = 0;
    popup_queue_reset(boot_movie_queue);
    func_003981B0();
}
/* localdecomp:end func_003983C8 */

typedef struct { s32 f0; u8 p4[0xA9]; u8 fAD; u8 pAE[9]; u8 fB7; } S_143950_3982E0;
typedef struct { u8 p0[0x64C]; s32 f64C; u8 p650[8]; s32 f658; s32 f65C; } S_160C40_3982E0;
typedef struct { u8 p0[0x78]; s32 f78; } S_227600_3982E0;
typedef struct { u8 p0[0x24]; s32 f24; s32 f28; s32 f2C; s32 f30; s32 f34; s32 f38; s32 f3C; s32 f40; } S_1A1ED0_3982E0;
typedef struct { u8 p0[0x18]; s32 f18; u8 p1C[0x14]; s32 f30; } S_16C580_3982E0;
extern S_143950_3982E0 display_is_50hz_003982E0;
extern S_160C40_3982E0 disc_toc_003982E0;
extern S_227600_3982E0 packet_buffer_info_003982E0;
extern S_1A1ED0_3982E0 gs_buffer_addresses_003982E0;
extern S_16C580_3982E0 D_16C580_003982E0;
extern u8 boot_recognised_argument_count;
extern s32 video_wide_buffer;
extern u8 D_001D5F08[];
extern u8 D_1FF8000[];
extern u8 front_vram_clear_buffer_short[];
extern u8 boot_movie_queue_short[];
extern s32 armor_buffer_short;
extern s32 D_1D4B60;
extern s32 wrench_current_look_short;
extern s32 clank_texture_state_short;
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
extern void flush_cache_syscall_short(s32);
extern void save_card_build_names_003982E0(void *);
extern void vif0_send_chain(u32);
extern void LoadDiscToc_003982E0(void *);
extern void wad_decompress(u8 *, u32);
extern s32 sce_sif_alloc_sys_memory(s32, s32, s32);
extern void func_003A8900(void);
extern void pads_init(void);
extern void memcard_library_init(void);
extern void screen_params_init(void);
extern void view_projection_setup();
extern void sound_init(void);
extern void stream_state_init(void);
extern void gadget_buffers_init(void);
extern s32 sce_scf_get_language(void);
extern s32 sce_scf_get_screen_type(void);
extern void fill_words(void *, s32, s32);
extern void sceGsSetDefLoadImage_short(void *, s16, s16, s32, s32, s32, s16, s16);
extern void sceGsExecLoadImage_short(void *, void *);
extern s32 WaitGsPathsIdle_short(s32, s32);
extern void front_end_image_load(void);
extern void popup_queue_reset(void *);

/* localdecomp:start func_00398850 */
extern void fonts_init();
/* Calls `fonts_init` and returns p unchanged. */
s32 func_00398850(s32 value) {
    fonts_init(value);
    return value;
}
/* localdecomp:end func_00398850 */

extern u8 relocated_asset_data[];
extern s32 relocated_asset_pointers[];
typedef struct { s32 a, b; } P_3936A8;
extern P_3936A8 D_002FC840[];
extern s32 D_001DA5D4;
extern void copy_memory_aligned();
/* localdecomp:start func_00398878 */
/* MATCH */
void particle_textures_init(s32 *header, s32 base, s32 *source, s32 count) {
    s32 *offsets = header + 4;
    s32 entry_count = header[0];
    s32 data_offset = header[2];
    s32 data_size = header[3];
    s32 i;
    for (i = 0; i < entry_count; i++, offsets++) {
        s32 offset = *offsets;
        if (offset == 0) relocated_asset_pointers[i] = (s32)relocated_asset_data;
        else relocated_asset_pointers[i] = offset - (data_offset - (s32)relocated_asset_data);
    }
    copy_memory_aligned(relocated_asset_data, (u8 *)header + data_offset, data_size);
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
/* localdecomp:end func_00398878 */

ASM_FUNC("asm/boot_elf/handwritten", func_00398998);
