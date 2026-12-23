#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/system/iop_module_load_buffer_mp.h"

/* localdecomp:start func_L39_0059DCD8 */
void mp_iop_heap_query_6();
void mp_iop_heap_query_7();

/* Calls `mp_iop_heap_query_7` and then `mp_iop_heap_query_6`, two IOP heap queries, and ignores their results. */
void iop_heap_poll_mp(void) {
    mp_iop_heap_query_7();
    mp_iop_heap_query_6();
}
/* localdecomp:end func_L39_0059DCD8 */

/* localdecomp:start func_L39_0059DD00 */
extern s32 mp_sif_set_dma(s32 *, s32);
extern s32 mp_sif_dma_status(s32);
extern s32 sce_sif_load_module_buffer(s32, s32, s32);
extern void iop_heap_poll_mp(void);

/* Copies an IOP module of size bytes from EE memory at ee_data to IOP memory at iop_address,
   waits for the transfer and starts it with the argument block args of length args_length.
   Returns the load result, or -1 if the transfer could not be queued. */
s32 iop_module_load_buffer_mp(s32 ee_data, s32 size, s32 iop_address, s32 args_length, s32 args) {
    s32 dma[4];
    s32 id;
    s32 result;
    result = -1;
    dma[0] = ee_data;
    dma[1] = iop_address;
    dma[2] = size;
    dma[3] = 0;
    id = mp_sif_set_dma(dma, 1);
    if (id != 0) {
        while (mp_sif_dma_status(id) >= 0) {
        }
        result = sce_sif_load_module_buffer(iop_address, args_length, args);
    }
    iop_heap_poll_mp();
    return result;
}
/* localdecomp:end func_L39_0059DD00 */

/* localdecomp:start func_L39_0059DDB0 */
/* from rac1-decomp's InitMemSlots (initonce.c), the slot table and its sizes adapted */
extern void mp_memset(void *, s32, s32);
extern s32 memory_slots_mp[];
extern u8 program_end_rounding_mp[];
extern u8 mp_high_memory_base[];
extern u8 mp_high_memory_end[];
extern s32 display_list_size_limit_mp;
__asm__(".extern D_L39_0024CAD8, 16");

/* Clears and fills the table of memory areas at `memory_slots_mp`: the start address of each
   buffer, stacked up from just past the program and down from the top of memory, and fixed
   scratch addresses. */
void mem_slots_init_mp(void) {
    s32 base;
    s32 size;
    s32 a, b, c;
    s32 e, f, g;
    s32 h;

    mp_memset(memory_slots_mp, 0, 0xA0);
    memory_slots_mp[0] = 0;
    base = (s32)program_end_rounding_mp & 0xFFFFF000;
    size = display_list_size_limit_mp;
    memory_slots_mp[3] = base;
    a = base + size;
    memory_slots_mp[4] = a;
    b = a + size;
    memory_slots_mp[5] = b;
    c = b + 0x100000;
    memory_slots_mp[6] = c;
    e = (s32)mp_high_memory_base;
    h = (s32)mp_high_memory_end;
    memory_slots_mp[34] = e;
    f = e - 0x40000;
    memory_slots_mp[33] = f;
    g = f - 0x64000;
    memory_slots_mp[32] = g;
    memory_slots_mp[31] = g;
    memory_slots_mp[26] = c;
    memory_slots_mp[35] = h;
    memory_slots_mp[27] = g;
    memory_slots_mp[36] = 0x7000000;
    memory_slots_mp[37] = 0x7100000;
    memory_slots_mp[38] = 0x7180000;
    memory_slots_mp[1] = 0x100000;
    memory_slots_mp[2] = base;
    memory_slots_mp[39] = 0x7200000;
}
/* localdecomp:end func_L39_0059DDB0 */

/* localdecomp:start func_L39_0059DE98 */
void mp_sce_cd_mmode(s32);

/* Sets the disc drive's media mode to 2, probably DVD. */
void disc_set_media_mode_mp(void) {
    mp_sce_cd_mmode(2);
}
/* localdecomp:end func_L39_0059DE98 */

/* localdecomp:start func_L39_0059DEB8 */
/* The multiplayer levels' boot initialisation, the level copy of frontbin's `boot_init`
 * (src/frontbin/397D48.c) and boot_elf's func_003983C8 (src/boot_elf/text/398190.c). As in both
 * matched twins, the loaded image header is read at its fixed load address 0x01000000: retail
 * builds it with a lone `lui $s0, 0x100`, which a named extern cannot give (its %lo adds an addiu). */
typedef struct { s32 state; u8 pad4[0xA9]; u8 mode; u8 padAE[9]; u8 language; } PlayerSettingsBootMp;
typedef struct { u8 pad0[0x64C]; s32 base; u8 pad650[8]; s32 offset; s32 sectors; } DiscDirectoryBootMp;
typedef struct { u8 pad[0x24]; s32 a, b, c, d, e, f, g, h; } VramLayoutBootMp;
typedef struct { u8 pad[0x18]; s32 a; u8 pad1C[0x14]; s32 b; } TransitionStateBootMp;
typedef struct { s32 a; s32 b; } StartupImageSectionMp;
typedef struct { u8 pad[0x40]; s32 off; s32 size; StartupImageSectionMp seg[13]; } StartupImageHeaderMp;
typedef struct { u16 c[15]; } N30_0059DEB8;
typedef struct { u16 c[16]; } N32_0059DEB8;
typedef struct { u16 c[17]; } N34_0059DEB8;
typedef struct {
    u8 pad0[0x18];
    s32 f18;
    s32 f1C;
    u8 pad20[0x5E - 0x20];
    u8 name5E[0x17C - 0x5E];
    s32 f17C;
    u8 b180;
    u8 pad181[0x1A2 - 0x181];
    N30_0059DEB8 n1A2;
    u8 pad1C0[0x202 - 0x1C0];
    N32_0059DEB8 n202;
    u8 pad222[0x262 - 0x222];
    N34_0059DEB8 n262;
    u8 pad284[0x2C4 - 0x284];
    s32 f2C4;
    u8 b2C8;
} Prof_0059DEB8;

extern PlayerSettingsBootMp mp_player_settings;
extern u8 launch_flag_count_mp;
__asm__(".extern D_L39_0024139D, 16");
extern s32 video_mode_flag_mp;
__asm__(".extern D_L39_002413A0, 16");
extern u8 iop_reboot_image_path_mp[];
extern DiscDirectoryBootMp mp_disc_directory;
extern u8 mp_startup_dma_chain[];
extern u8 startup_directory_buffer_mp[];
extern u8 mp_high_memory_base[];

extern Prof_0059DEB8 mp_network_state;
extern N30_0059DEB8 D_L39_00242BB0;
extern N32_0059DEB8 D_L39_00242BD0;
extern N34_0059DEB8 D_L39_00242BF0;
extern VramLayoutBootMp mp_vram_layout;
extern TransitionStateBootMp mp_transition_state;
extern s32 D_L39_002402A0;
__asm__(".extern D_L39_002402A0, 16");
extern s32 D_L39_002402A4;
__asm__(".extern D_L39_002402A4, 16");
extern s32 D_L39_002402D0;
__asm__(".extern D_L39_002402D0, 16");
extern s32 D_L39_002402E0;
__asm__(".extern D_L39_002402E0, 16");
extern u8 vram_upload_buffer_mp[];
extern u8 movie_queue_mp[];

void boot_init_mp(void) {
    extern void mp_sce_gs_reset_path(void);
    extern s32 sce_dma_reset(s32);
    extern void video_mode_apply_mp(void);
    extern void init_dma(void);
    extern void video_setup_mp(s32);
    extern void mp_vblank_handler();
    extern void sce_gs_sync_v_callback(void *);
    extern void mp_video_buffers_init(void);
    extern void packet_buffers_reset(void);
    extern void func_L39_005FD668(void);
    extern void draw_environment_emit_mp(void);
    extern void mp_sce_cd_init(s32);
    extern void cd_disk_ready_extended(s32);
    extern s32 mp_sce_sif_reboot_iop(void *);
    extern s32 sce_sif_sync_iop(void);
    extern void sce_sif_init_rpc(s32);
    extern void mp_disable_interrupts(void);
    extern void mp_sce_sif_init_iop_heap(void);
    extern void mp_enable_interrupts(void);
    extern s32 module_loader_reset(void);
    extern s32 mp_sce_fs_reset(void);
    extern s32 mp_read_sectors(s32, s32, void *);
    extern void mp_flush_cache(s32);
    extern void save_card_names_init(void *);
    extern void vif0_send_chain(u32);
    extern void mp_read_directory(void *);
    extern void wad_decompress(u8 *, u32);
    extern s32 sce_sif_alloc_iop_heap(s32, s32, s32);
    extern void mp_reset_profiles(void);
    extern s32 text_get(s32);
    extern void mp_strcpy(void *, s32);
    extern void front_end_rpc_init(void);
    extern void controllers_init_mp(void);
    extern void memcard_init(void);
    extern void screen_params_init(void);
    extern void view_projection_setup_mp(void);
    extern void sound_init_mp(void);
    extern void stream_state_init(void);
    extern void camera_fixed_init(void);
    extern s32 console_get_language(void);
    extern s32 console_get_display_mode(void);
    extern void fill_words(void *, s32, s32);
    extern void sce_gs_set_def_load_image(void *, s16, s16, s16, s16, s16, s16, s16);
    extern void sce_gs_exec_load_image(void *, u8 *);
    extern s32 sce_gs_sync_path(s32, s32);
    extern void mp_boot_image_load(void);
    extern s32 func_00398470(s32);
    extern void movie_queue_reset_mp(void *);
    u32 work_buffer[512];
    u32 sentinel;
    StartupImageHeaderMp *image_header;
    StartupImageHeaderMp *header_copy;
    Prof_0059DEB8 *network_state;
    u8 *load_buffer;
    s32 iop_address;

    mp_sce_gs_reset_path();
    sce_dma_reset(1);
    if (!launch_flag_count_mp) {
        video_mode_flag_mp = 0;
        mp_player_settings.mode = 0;
    }
    video_mode_apply_mp();
    init_dma();
    video_setup_mp(1);
    sce_gs_sync_v_callback(mp_vblank_handler);
    mp_video_buffers_init();
    mem_slots_init_mp();
    mp_video_buffers_init();
    packet_buffers_reset();
    func_L39_005FD668();
    draw_environment_emit_mp();
    mp_sce_cd_init(0);
    cd_disk_ready_extended(0);
    while (!mp_sce_sif_reboot_iop(iop_reboot_image_path_mp)) {}
    while (!sce_sif_sync_iop()) {}
    sce_sif_init_rpc(0);
    mp_disable_interrupts();
    mp_sce_sif_init_iop_heap();
    mp_enable_interrupts();
    module_loader_reset();
    mp_sce_cd_init(0);
    cd_disk_ready_extended(0);
    disc_set_media_mode_mp();
    mp_sce_fs_reset();
    mp_read_sectors(1000, 1, &work_buffer);
    mp_flush_cache(0);
    mp_player_settings.state = 1;
    save_card_names_init(&work_buffer);
    vif0_send_chain((u32)mp_startup_dma_chain);
    mp_read_directory(startup_directory_buffer_mp);
    load_buffer = mp_high_memory_base - (mp_disc_directory.sectors << 11);
    mp_read_sectors(mp_disc_directory.offset + mp_disc_directory.base, mp_disc_directory.sectors, load_buffer);
    mp_flush_cache(0);
    image_header = (StartupImageHeaderMp *)0x01000000;
    wad_decompress(load_buffer, (u32)image_header);
    iop_address = sce_sif_alloc_iop_heap(0, 0x4E900, 0);
    sentinel = 0x132400;
    iop_module_load_buffer_mp(image_header->off + (s32)image_header, image_header->size, iop_address, 0x51, (s32)&sentinel - 1);
    iop_heap_poll_mp();
    network_state = &mp_network_state;
    network_state->f18 = 0;
    network_state->f1C = 1;
    network_state->name5E[0] = 0;
    network_state->f17C = 0;
    network_state->n1A2 = D_L39_00242BB0;
    network_state->n202 = D_L39_00242BD0;
    network_state->n262 = D_L39_00242BF0;
    network_state->f2C4 = 0x275B;
    network_state->f1C = network_state->f1C % 22;
    network_state->f18 = network_state->f18 % 2;
    network_state->b2C8 = 1;
    network_state->b180 = 1;
    if (network_state->name5E[0] == 0) {
        mp_strcpy(network_state->name5E, text_get(0x14BE));
    }
    iop_heap_poll_mp();
    mp_reset_profiles();
    header_copy = (StartupImageHeaderMp *)mp_high_memory_base;
    header_copy->seg[0] = image_header->seg[0];
    header_copy->seg[0].a -= (s32)header_copy - (s32)load_buffer;
    header_copy->seg[1] = image_header->seg[1];
    header_copy->seg[1].a -= (s32)header_copy - (s32)load_buffer;
    header_copy->seg[2] = image_header->seg[2];
    header_copy->seg[2].a -= (s32)header_copy - (s32)load_buffer;
    header_copy->seg[3] = image_header->seg[3];
    header_copy->seg[3].a -= (s32)header_copy - (s32)load_buffer;
    header_copy->seg[4] = image_header->seg[4];
    header_copy->seg[4].a -= (s32)header_copy - (s32)load_buffer;
    header_copy->seg[5] = image_header->seg[5];
    header_copy->seg[5].a -= (s32)header_copy - (s32)load_buffer;
    header_copy->seg[6] = image_header->seg[6];
    header_copy->seg[6].a -= (s32)header_copy - (s32)load_buffer;
    header_copy->seg[7] = image_header->seg[7];
    header_copy->seg[7].a -= (s32)header_copy - (s32)load_buffer;
    header_copy->seg[8] = image_header->seg[8];
    header_copy->seg[8].a -= (s32)header_copy - (s32)load_buffer;
    header_copy->seg[9] = image_header->seg[9];
    header_copy->seg[9].a -= (s32)header_copy - (s32)load_buffer;
    header_copy->seg[10] = image_header->seg[10];
    header_copy->seg[10].a -= (s32)header_copy - (s32)load_buffer;
    header_copy->seg[11] = image_header->seg[11];
    header_copy->seg[11].a -= (s32)header_copy - (s32)load_buffer;
    header_copy->seg[12] = image_header->seg[12];
    header_copy->seg[12].a -= (s32)header_copy - (s32)load_buffer;
    front_end_rpc_init();
    cd_disk_ready_extended(0);
    controllers_init_mp();
    mp_vram_layout.a = 0;
    mp_vram_layout.b = 0x60000;
    mp_vram_layout.c = 0x70000;
    mp_vram_layout.d = 0xB0000;
    mp_vram_layout.e = 0xF0000;
    mp_vram_layout.f = 0x160000;
    mp_vram_layout.g = 0x1D0000;
    mp_vram_layout.h = 0x1E0000;
    D_L39_002402A4 = 0;
    D_L39_002402A0 = -1;
    D_L39_002402D0 = -1;
    D_L39_002402E0 = -1;
    mp_transition_state.b = -1;
    mp_transition_state.a = -1;
    cd_disk_ready_extended(0);
    memcard_init();
    screen_params_init();
    view_projection_setup_mp();
    packet_buffers_reset();
    iop_heap_poll_mp();
    cd_disk_ready_extended(0);
    sound_init_mp();
    iop_heap_poll_mp();
    stream_state_init();
    iop_heap_poll_mp();
    camera_fixed_init();
    if (!launch_flag_count_mp) {
        switch (console_get_language()) {
        case 2: mp_player_settings.language = 2; break;
        case 3: mp_player_settings.language = 4; break;
        case 4: mp_player_settings.language = 3; break;
        case 5: mp_player_settings.language = 5; break;
        case 1: default: mp_player_settings.language = 0; break;
        }
    }
    if (!launch_flag_count_mp) {
        switch (console_get_display_mode()) {
        case 1: mp_player_settings.mode = 1; break;
        case 0: case 2: mp_player_settings.mode = 0; break;
        }
    }
    fill_words(vram_upload_buffer_mp, 0x80808080, 0x100);
    sce_gs_set_def_load_image(&work_buffer, 0x3FFB, 1, 0, 0, 0, 8, 8);
    mp_flush_cache(0);
    sce_gs_exec_load_image(&work_buffer, vram_upload_buffer_mp);
    sce_gs_sync_path(0, 0);
    mp_boot_image_load();
    func_00398470(0);
    *(volatile u32 *)0x10000810 = 0x82;
    *(volatile u32 *)0x10000800 = 0;
    movie_queue_reset_mp(movie_queue_mp);
    iop_heap_poll_mp();
}
/* localdecomp:end func_L39_0059DEB8 */
