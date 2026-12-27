#include "common.h"
#include "names/boot_elf.h"
#include "names/boot_elf/single/d_00160c40.h"
#include "names/variants/boot_elf/text/system/init_memory_slots.h"
#include "enums/image_header.h"
#include "structs/boot_elf_records.h"
#include "vu0.h"
#include "structs/globals_render.h"
#include "structs/globals_save.h"
#include "structs/globals_system.h"
#include "structs/globals_ui.h"
#include "structs/hero.h"
#include "structs/system_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void boot_init(void);
/* --- end of declarations from other files --- */

/* declarations of 398040.c's earlier functions (tools/port_from_us.py) */

LINKER_REMNANT("asm/boot_elf/remnants", func_00398190);

LINKER_REMNANT("asm/boot_elf/remnants", func_003981AC);

/* localdecomp:start func_003981B0 */
extern void func_00123C90(void);
extern void func_00123C20(void);

/* Calls func_00123C90 and then func_00123C20. */
void iop_heap_query_both(void) {
    func_00123C90();
    func_00123C20();
}
/* localdecomp:end func_003981B0 */

/* localdecomp:start func_003981D8 */
extern s32 sif_set_dma_syscall();
extern s32 sif_dma_status_syscall();
extern s32 boot_iop_load_module_buffer_no_result();
extern void iop_heap_query_both(void);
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
    iop_heap_query_both();
    return result;
}
/* localdecomp:end func_003981D8 */

extern u8 D_01FF8000[];
/* localdecomp:start func_00398288 */
/* From the NTSC decomp's func_00393580. */


extern u8 packet_buffer_info_00398288_00398288[];
extern u8 D_003F3777[];
extern u8 D_01FF8000_00398288[];
extern u8 D_01FFC000_00398288[];
/* Retail reaches `packet_buffer_size` with lui/lw in one register (the low half folded into the load
   offset), not through $gp: the assembler's expansion of a load from a global it does not know
   to be small (SN's single-pass Ps2EeAs had not seen its size yet). It is declared sized (gcc
   leaves the load to the assembler as one macro) with an `.extern X, 16` hint before its first use (docs/wiki/Matching-Patterns.md). */
extern u32 packet_buffer_size;
__asm__(".extern D_001DA058_00398288, 16");
extern s32 mem_set(s32, s32, s32);
/* Fills the table of memory region addresses: the areas after the program image (two level-sized
   buffers and a 1 MiB block) and the reservations counted down from the top of memory. */
void init_memory_slots(void) {
    struct InitMemorySlotsRecord *slots = (struct InitMemorySlotsRecord *)packet_buffer_info_00398288_00398288;
    u32 high_end;
    mem_set((s32)slots, 0, 0xA0);
    high_end = (u32)D_01FFC000_00398288;
    slots->unk_00 = 0;
    slots->unk_04 = 0x100000;
    slots->unk_08 = (u32)D_003F3777 & 0xFFFFF000;
    slots->unk_0C = slots->unk_08;
    slots->unk_10 = slots->unk_0C + packet_buffer_size;
    slots->unk_14 = slots->unk_10 + packet_buffer_size;
    slots->unk_18 = slots->unk_14 + 0x100000;
    slots->unk_88 = (u32)D_01FF8000_00398288;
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
/* localdecomp:end func_00398288 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003983A8);

/* localdecomp:start func_003983C8 */
typedef struct {
    /* 0x00 */ u8 pad[0x24];
    /* 0x24 */ s32 a;
    /* 0x28 */ s32 b;
    /* 0x2C */ s32 c;
    /* 0x30 */ s32 d;
    /* 0x34 */ s32 e;
    /* 0x38 */ s32 f;
    /* 0x3C */ s32 g;
    /* 0x40 */ s32 h;
} GsBufferLayout;
extern struct DisplayIs50hz display_is_50hz;
extern struct DiscToc disc_toc;
extern Heap packet_buffer_info;
extern GsBufferLayout gs_buffer_addresses;
extern Cache D_0016C580;
extern u8 D_0010F1A0[];
extern u8 D_01FEBEF8[];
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
extern s32 sce_dma_reset_boot(s32);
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
extern void sce_cd_init(s32);
extern void cd_disk_ready_with_fallback(s32);
extern s32 sce_sif_reboot_iop(void *);
extern s32 sif_iop_sync(void);
extern void sif_init_rpc(s32);
extern void DIntr(void);
extern void sce_sif_init_iop_heap(void);
extern void EIntr(void);
extern s32 sce_lf_reset(void);
extern void cd_set_dvd_media_mode(void);
extern s32 sce_fs_reset(void);
extern s32 wad_get_sectors(s32, s32, void *);
extern void flush_cache_syscall(s32);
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
extern void stream_state_init(void);
extern void gadget_buffers_init(void);
extern s32 sce_scf_get_language(void);
extern s32 sce_scf_get_screen_type(void);
extern void fill_words(void *, s32, s32);
extern void sceGsSetDefLoadImage(void *, s16, s16, s32, s32, s32, s16, s16);
extern void sceGsExecLoadImage(void *, void *);
extern s32 WaitGsPathsIdle(s32, s32);
extern void front_end_image_load(void);
extern s32 fonts_init_and_return(s32);
extern void popup_queue_reset(void *);
/* One-time startup: resets DMA and video, reboots the IOP and loads its modules, reads the disc
   table of contents and the first data from disc, sets up memory and GS areas, and takes the
   language and display aspect from the console settings. */
void boot_init(void)
{
    extern void save_card_build_names(void *);
    u32 work_buffer[512];
    u32 sentinel;
    ImgHdr *image_header;
    u8 *load_buffer;
    s32 iop_address;
    s32 armor_heap;
    reset_vif1_gif();
    sce_dma_reset_boot(1);
    if (!boot_recognised_argument_count) { video_wide_buffer = 0; display_is_50hz.unk_AD = 0; }
    front_video_reset_gs_mode();
    init_dma();
    front_video_mode_setup(1);
    sceGsSyncVCallback(vblank_count_handler);
    packet_buffers_set_size(); init_memory_slots(); packet_buffers_set_size();
    packet_buffers_reset(); install_packet_dma_handlers(); queue_frame_setup();
    sce_cd_init(0); cd_disk_ready_with_fallback(0);
    while (!sce_sif_reboot_iop(D_001D5F08)) {}
    while (!sif_iop_sync()) {}
    sif_init_rpc(0); DIntr(); sce_sif_init_iop_heap(); EIntr();
    sce_lf_reset(); sce_cd_init(0); cd_disk_ready_with_fallback(0); cd_set_dvd_media_mode(); sce_fs_reset();
    wad_get_sectors(1000, 1, &work_buffer);
    flush_cache_syscall(0);
    display_is_50hz.state = 1;
    save_card_build_names(&work_buffer);
    vif0_send_chain((u32)D_0010F1A0);
    LoadDiscToc(D_01FEBEF8);
    load_buffer = D_01FF8000 - (disc_toc.sectors << 11);
    wad_get_sectors(disc_toc.offset + disc_toc.base_64C, disc_toc.sectors, load_buffer);
    flush_cache_syscall(0);
    image_header = (ImgHdr *)IMAGE_HEADER_ADDRESS;
    wad_decompress(load_buffer, (u32)image_header);
    iop_address = sce_sif_alloc_sys_memory(0, 0x78000, 0);
    sentinel = 0x8012FC00;
    iop_module_load_from_ee(image_header->off + (s32)image_header, image_header->size, iop_address, 0x51, (s32)&sentinel - 1);
    init_iop_upload_ring(); cd_disk_ready_with_fallback(0); pads_init();
    armor_heap = packet_buffer_info.heap;
    gs_buffer_addresses.a = 0;
    gs_buffer_addresses.b = 0x60000; gs_buffer_addresses.c = 0x70000; gs_buffer_addresses.d = 0xB0000;
    gs_buffer_addresses.e = 0xF0000; gs_buffer_addresses.f = 0x160000; gs_buffer_addresses.g = 0x1D0000; gs_buffer_addresses.h = 0x1E0000;
    armor_buffer = armor_heap;
    D_001D4B60 = -1; wrench_current_look = -1; clank_texture_state = -1;
    D_0016C580.b = -1; D_0016C580.a = -1;
    cd_disk_ready_with_fallback(0); memcard_library_init(); screen_params_init(); view_projection_setup(); packet_buffers_reset();
    iop_heap_query_both(); cd_disk_ready_with_fallback(0); sound_init(); iop_heap_query_both();
    stream_state_init(); iop_heap_query_both(); gadget_buffers_init();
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
        case 1: display_is_50hz.unk_AD = 1; break;
        case 0: case 2: display_is_50hz.unk_AD = 0; break;
        }
    }
    fill_words(front_vram_clear_buffer, 0x80808080, 0x100);
    sceGsSetDefLoadImage(&work_buffer, 0x3FFB, 1, 0, 0, 0, 8, 8);
    flush_cache_syscall(0);
    sceGsExecLoadImage(&work_buffer, front_vram_clear_buffer);
    WaitGsPathsIdle(0, 0); front_end_image_load(); fonts_init_and_return(0);
    *(volatile u32 *)0x10000810 = 0x82;
    *(volatile u32 *)0x10000800 = 0;
    popup_queue_reset(boot_movie_queue);
    iop_heap_query_both();
}
/* localdecomp:end func_003983C8 */


/* localdecomp:start func_00398850 */
extern void fonts_init();
/* Calls `fonts_init` and returns p unchanged. */
s32 fonts_init_and_return(s32 value) {
    fonts_init(value);
    return value;
}
/* localdecomp:end func_00398850 */

extern u8 relocated_asset_data[];
extern s32 relocated_asset_pointers[];
extern InitMemorySlotsView D_002FC840[];
extern s32 D_001DA5D4;
extern void copy_memory_aligned();
/* localdecomp:start func_00398878 */
/* MATCH */
void particle_textures_init(struct ParticleTexturesHeader *header, s32 base, s32 *source, s32 count) {
    s32 *offsets = (s32 *)header + 4;
    s32 entry_count = header->entry_count;
    s32 data_offset = header->data_offset;
    s32 data_size = header->data_size;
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
