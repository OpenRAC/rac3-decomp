#include "common.h"
#include "version.h"
#include "names/us/boot_elf.h"
#include "structs/ui_types.h"
#include "structs/globals_ui.h"
#include "structs/moby.h"
#include "structs/system_types.h"

/*
 * NTSC-U version of `boot_init` in src/boot_elf/text/system/init_memory_slots.c: (boot_elf): the
 * boot state starts at 0, and only languages 2 and 3 have a case. The loaded image header is read
 * at its fixed load address 0x01000000, as in func_003983C8.
 */

/* localdecomp:start func_U_003982E0 */
typedef struct {
    /* 0x000 */ u8 pad0[0x64C];
    /* 0x64C */ s32 base;
    /* 0x650 */ u8 pad650[8];
    /* 0x658 */ s32 offset;
    /* 0x65C */ s32 sectors;
} DiscTocBootView;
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
extern struct DisplayIs50hz display_is_50hz_us;
extern DiscTocBootView D_00160C40;
extern FrontEndBuffers D_U_00227600;
extern GsBufferLayout gs_buffer_addresses_us;
extern Cache D_0016C580;
extern u8 mp_startup_dma_chain_us[];
extern u8 D_U_01FEBEF8[];
extern u8 D_U_01FF8000[];
extern s32 armor_buffer_us, D_001D4B60, wrench_current_look_us, clank_texture_state_us;
extern u8 front_vram_clear_buffer_us[];
extern u8 boot_movie_queue_us[];
extern u8 boot_recognised_argument_count_us;
extern s32 video_wide_buffer_us;
extern u8 D_001D5F08[];
__asm__(".extern D_001D551D, 16");
__asm__(".extern D_001D5520, 16");
__asm__(".extern D_001D4B64, 16");
__asm__(".extern D_001D4B60, 16");
__asm__(".extern D_001D4B90, 16");
__asm__(".extern D_001D4BA0, 16");

/*
 * Starts the console for the game: restarts the IOP, loads its modules, sets up video, DMA, the
 * packet buffers and the interrupt handlers.
 */
void boot_system_init_us(void)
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
    extern void sceGsSetDefLoadImage(void *, s16, s16, s32, s32, s32, s16, s16);
    extern void sceGsExecLoadImage(void *, void *);
    extern s32 WaitGsPathsIdle(s32, s32);
    extern void front_end_image_load(void);
    extern s32 fonts_init_and_return(s32);
    extern void popup_queue_reset(void *);
    u32 work[512];
    u32 sentinel;
    ImgHdr *image;
    u8 *heap;
    s32 result;
    s32 savedHeap;
    s32 off;
    s32 size;
    reset_vif1_gif();
    func_0012D678(1);
    if (!boot_recognised_argument_count_us) { video_wide_buffer_us=0; display_is_50hz_us.unk_AD=0; }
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
    func_0013D290(1000, 1, &work);
    flush_cache_syscall(0);
    display_is_50hz_us.state=0;
    save_card_build_names(&work);
    vif0_send_chain((u32)mp_startup_dma_chain_us);
    LoadDiscToc(D_U_01FEBEF8);
    heap=D_U_01FF8000-(D_00160C40.sectors<<11);
    func_0013D290(D_00160C40.offset+D_00160C40.base, D_00160C40.sectors, heap);
    flush_cache_syscall(0);
    image=(ImgHdr *)0x01000000;
    wad_decompress(heap, (u32)image);
    result=sce_sif_alloc_sys_memory(0,0x78000,0);
    off=image->off+(s32)image;
    size=image->size;
    sentinel=0x8012FC00;
    iop_module_load_from_ee(off,size,result,0x51,(s32)&sentinel-1);
    init_iop_upload_ring(); cd_disk_ready_with_fallback(0); pads_init();
    savedHeap=D_U_00227600.unk_78;
    gs_buffer_addresses_us.a=0;
    gs_buffer_addresses_us.b=0x60000; gs_buffer_addresses_us.c=0x70000; gs_buffer_addresses_us.d=0xB0000;
    gs_buffer_addresses_us.e=0xF0000; gs_buffer_addresses_us.f=0x160000; gs_buffer_addresses_us.g=0x1D0000; gs_buffer_addresses_us.h=0x1E0000;
    armor_buffer_us=savedHeap;
    D_001D4B60=-1; wrench_current_look_us=-1; clank_texture_state_us=-1;
    D_0016C580.b=-1; D_0016C580.a=-1;
    cd_disk_ready_with_fallback(0); memcard_library_init(); screen_params_init(); view_projection_setup(); packet_buffers_reset();
    iop_heap_query_both(); cd_disk_ready_with_fallback(0); sound_init(); iop_heap_query_both();
    stream_state_init(); iop_heap_query_both(); gadget_buffers_init();
#ifndef VERSION_ASIA
    if (!boot_recognised_argument_count_us) {
        switch(sce_scf_get_language()) {
        case 2: display_is_50hz_us.language=2;break;
        case 3: display_is_50hz_us.language=4;break;
                case 1: default: display_is_50hz_us.language=0;break;
        }
    }
#endif
#ifdef VERSION_KR
    display_is_50hz_us.language = 2;
#endif
    if (!boot_recognised_argument_count_us) {
#ifdef VERSION_ASIA
        switch(sce_scf_get_screen_type()) {
        case 1: display_is_50hz_us.unk_AD=1;break;
        case 0: display_is_50hz_us.unk_AD=0;break;
        case 2: display_is_50hz_us.unk_AD=0;break;
        }
#else
        switch(sce_scf_get_screen_type()) {
        case 1: display_is_50hz_us.unk_AD=1;break;
        case 0: case 2: display_is_50hz_us.unk_AD=0;break;
        }
#endif
    }
    fill_words(front_vram_clear_buffer_us,0x80808080,0x100);
    sceGsSetDefLoadImage(&work,0x3FFB,1,0,0,0,8,8);
    flush_cache_syscall(0);
    sceGsExecLoadImage(&work,front_vram_clear_buffer_us);
    WaitGsPathsIdle(0,0); front_end_image_load(); fonts_init_and_return(0);
    *(volatile u32 *)0x10000810 = 0x82;
    *(volatile u32 *)0x10000800 = 0;
    popup_queue_reset(boot_movie_queue_us);
    iop_heap_query_both();
}

/* localdecomp:end func_U_003982E0 */
