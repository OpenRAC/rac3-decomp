#include "common.h"
#include "enums/image_header.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void mp_initialize_front_end(void);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_initialize_front_end */
typedef struct { s32 pal; u8 pad4[0xA9]; u8 widescreen; u8 padAE[9]; u8 language; } BootOptions;
typedef struct { u8 pad0[0x64C]; s32 base; u8 pad650[8]; s32 offset; s32 sectors; } BootDisc;
typedef struct { u8 pad[0x24]; s32 region0, region1, region2, region3, region4, region5, region6, region7; } TextureRegions;
typedef struct { u8 pad[0x18]; s32 firstSlot; u8 pad1C[0x14]; s32 secondSlot; } TextureCache;
typedef struct { s32 offset; s32 length; } ImagePart;
typedef struct { u8 pad[0x40]; s32 moduleOffset; s32 moduleSize; ImagePart parts[13]; } ImageDirectory;
typedef struct { u16 characters[15]; } ServerText15;
typedef struct { u16 characters[16]; } ServerText16;
typedef struct { u16 characters[17]; } ServerText17;
typedef struct {
    u8 pad0[0x18];
    s32 team;
    s32 skin;
    u8 pad20[0x5E - 0x20];
    u8 name[0x17C - 0x5E];
    s32 startupId;
    u8 enabled;
    u8 pad181[0x1A2 - 0x181];
    ServerText15 serverName0;
    u8 pad1C0[0x202 - 0x1C0];
    ServerText16 serverName1;
    u8 pad222[0x262 - 0x222];
    ServerText17 serverName2;
    u8 pad284[0x2C4 - 0x284];
    s32 defaultValue;
    u8 defaultsReady;
} StartupNetworkState;

extern BootOptions mp_player_settings;
extern u8 mp_launch_flag_count;
__asm__(".extern mp_launch_flag_count, 16");
extern s32 mp_video_mode_flag;
__asm__(".extern mp_video_mode_flag, 16");
extern u8 mp_iop_reset_argument[];
extern BootDisc mp_disc_directory;
extern u8 mp_startup_dma_chain[];
extern u8 D_01F2BEF8[];
extern u8 mp_high_memory_base[];

extern StartupNetworkState mp_network_state;
extern ServerText15 mp_startup_server_name_0;
extern ServerText16 mp_startup_server_name_1;
extern ServerText17 mp_startup_server_name_2;
extern TextureRegions mp_vram_layout;
extern TextureCache mp_transition_state;
extern s32 D_002402A0;
__asm__(".extern D_002402A0, 16");
extern s32 D_002402A4;
__asm__(".extern D_002402A4, 16");
extern s32 D_002402D0;
__asm__(".extern D_002402D0, 16");
extern s32 D_002402E0;
__asm__(".extern D_002402E0, 16");
extern u8 mp_blank_tile[];
extern u8 mp_movie_event_ring[];

extern void func_00133100(void);
extern void mp_sync_iop_services(void);
extern void mp_init_memory_slots(void);
extern void func_00285A48(void);
extern void mp_transfer_iop_module(s32, s32, s32, s32, s32);
extern void mp_sync_iop_services(void);
extern void mp_init_memory_slots(void);
extern void func_00285A48(void);
extern void mp_transfer_iop_module(s32, s32, s32, s32, s32);
extern s32 sce_dma_reset(s32);
extern void mp_configure_video_mode(void);
extern void func_0028B918(void);
extern void mp_init_video_buffers(s32);
extern void func_00194E50();
extern void sce_gs_sync_v_callback(void *);
extern void mp_select_packet_buffer_size(void);
extern void mp_reset_packet_buffers(void);
extern void mp_install_draw_dma_handlers(void);
extern void mp_emit_draw_environment(void);
extern void mp_sce_cd_init(s32);
extern void cd_disk_ready_extended(s32);
extern s32 mp_sce_sif_reboot_iop(void *);
extern s32 sce_sif_sync_iop(void);
extern void sce_sif_init_rpc(s32);
extern void func_0012CD60(void);
extern void mp_sce_sif_init_iop_heap(void);
extern void func_0012CDB0(void);
extern s32 module_loader_reset(void);
extern s32 mp_sce_fs_reset(void);
extern s32 mp_read_sectors(s32, s32, void *);
extern void func_001264E0(s32);
extern void mp_build_card_paths(unsigned char *);
extern void mp_kick_vif0_chain(u32);
extern void mp_read_directory(void *);
extern void func_0028BBE0(u8 *, u32);
extern s32 sce_sif_alloc_iop_heap(s32, s32, s32);
extern void mp_reset_profiles(void);
extern s32 mp_get_string(s32);
extern void func_001206F4(void *, s32);
extern void mp_bind_front_end_rpc(void);
extern void mp_init_controllers(void);
extern void mp_init_card_service(void);
extern void mp_init_viewport(void);
extern void mp_rebuild_projection(void);
extern void mp_init_sound_slots(void);
extern void mp_init_streams(void);
extern void mp_startup_hook_stub(void);
extern s32 console_get_language(void);
extern s32 console_get_display_mode(void);
extern void func_00280130(void *, s32, s32);
extern void sce_gs_set_def_load_image(void *, s16, s16, s16, s16, s16, s16, s16);
extern void sce_gs_exec_load_image(void *, u8 *);
extern s32 sce_gs_sync_path(s32, s32);
extern void mp_load_boot_texture(void);
extern s32 mp_init_font_stage(s32);
extern void mp_init_event_ring(void *);
/* mp_initialize_front_end: Start video, disc, IOP and frame services. Load the startup image,
   seed the network state and prepare textures, fonts and timing for the first screen. */
void mp_initialize_front_end(void) {
    u32 workspace[512];
    u32 moduleArg;
    ImageDirectory *image;
    ImageDirectory *directory;
    StartupNetworkState *network;
    u8 *archive;
    s32 moduleAddress;

    func_00133100();
    sce_dma_reset(1);
    if (!mp_launch_flag_count) {
        mp_video_mode_flag = 0;
        mp_player_settings.widescreen = 0;
    }
    mp_configure_video_mode();
    func_0028B918();
    mp_init_video_buffers(1);
    sce_gs_sync_v_callback(func_00194E50);
    mp_select_packet_buffer_size();
    mp_init_memory_slots();
    mp_select_packet_buffer_size();
    mp_reset_packet_buffers();
    mp_install_draw_dma_handlers();
    mp_emit_draw_environment();
    mp_sce_cd_init(0);
    cd_disk_ready_extended(0);
    while (!mp_sce_sif_reboot_iop(mp_iop_reset_argument)) {}
    while (!sce_sif_sync_iop()) {}
    sce_sif_init_rpc(0);
    func_0012CD60();
    mp_sce_sif_init_iop_heap();
    func_0012CDB0();
    module_loader_reset();
    mp_sce_cd_init(0);
    cd_disk_ready_extended(0);
    func_00285A48();
    mp_sce_fs_reset();
    mp_read_sectors(1000, 1, &workspace);
    func_001264E0(0);
    mp_player_settings.pal = 1;
    mp_build_card_paths(&workspace);
    mp_kick_vif0_chain((u32)mp_startup_dma_chain);
    mp_read_directory(D_01F2BEF8);
    archive = mp_high_memory_base - (mp_disc_directory.sectors << 11);
    mp_read_sectors(mp_disc_directory.offset + mp_disc_directory.base, mp_disc_directory.sectors, archive);
    func_001264E0(0);
    image = (ImageDirectory *)IMAGE_HEADER_ADDRESS;
    func_0028BBE0(archive, (u32)image);
    moduleAddress = sce_sif_alloc_iop_heap(0, 0x4E900, 0);
    moduleArg = 0x132400;
    mp_transfer_iop_module(image->moduleOffset + (s32)image, image->moduleSize, moduleAddress, 0x51, (s32)&moduleArg - 1);
    mp_sync_iop_services();
    network = &mp_network_state;
    network->team = 0;
    network->skin = 1;
    network->name[0] = 0;
    network->startupId = 0;
    network->serverName0 = mp_startup_server_name_0;
    network->serverName1 = mp_startup_server_name_1;
    network->serverName2 = mp_startup_server_name_2;
    network->defaultValue = 0x275B;
    network->skin = network->skin % 22;
    network->team = network->team % 2;
    network->defaultsReady = 1;
    network->enabled = 1;
    if (network->name[0] == 0) {
        func_001206F4(network->name, mp_get_string(0x14BE));
    }
    mp_sync_iop_services();
    mp_reset_profiles();
    directory = (ImageDirectory *)mp_high_memory_base;
    /* Rebase the thirteen segment offsets to the copy retained in high memory. */
    directory->parts[0] = image->parts[0];
    directory->parts[0].offset -= (s32)directory - (s32)archive;
    directory->parts[1] = image->parts[1];
    directory->parts[1].offset -= (s32)directory - (s32)archive;
    directory->parts[2] = image->parts[2];
    directory->parts[2].offset -= (s32)directory - (s32)archive;
    directory->parts[3] = image->parts[3];
    directory->parts[3].offset -= (s32)directory - (s32)archive;
    directory->parts[4] = image->parts[4];
    directory->parts[4].offset -= (s32)directory - (s32)archive;
    directory->parts[5] = image->parts[5];
    directory->parts[5].offset -= (s32)directory - (s32)archive;
    directory->parts[6] = image->parts[6];
    directory->parts[6].offset -= (s32)directory - (s32)archive;
    directory->parts[7] = image->parts[7];
    directory->parts[7].offset -= (s32)directory - (s32)archive;
    directory->parts[8] = image->parts[8];
    directory->parts[8].offset -= (s32)directory - (s32)archive;
    directory->parts[9] = image->parts[9];
    directory->parts[9].offset -= (s32)directory - (s32)archive;
    directory->parts[10] = image->parts[10];
    directory->parts[10].offset -= (s32)directory - (s32)archive;
    directory->parts[11] = image->parts[11];
    directory->parts[11].offset -= (s32)directory - (s32)archive;
    directory->parts[12] = image->parts[12];
    directory->parts[12].offset -= (s32)directory - (s32)archive;
    mp_bind_front_end_rpc();
    cd_disk_ready_extended(0);
    mp_init_controllers();
    mp_vram_layout.region0 = 0;
    mp_vram_layout.region1 = 0x60000;
    mp_vram_layout.region2 = 0x70000;
    mp_vram_layout.region3 = 0xB0000;
    mp_vram_layout.region4 = 0xF0000;
    mp_vram_layout.region5 = 0x160000;
    mp_vram_layout.region6 = 0x1D0000;
    mp_vram_layout.region7 = 0x1E0000;
    D_002402A4 = 0;
    D_002402A0 = -1;
    D_002402D0 = -1;
    D_002402E0 = -1;
    mp_transition_state.secondSlot = -1;
    mp_transition_state.firstSlot = -1;
    cd_disk_ready_extended(0);
    mp_init_card_service();
    mp_init_viewport();
    mp_rebuild_projection();
    mp_reset_packet_buffers();
    mp_sync_iop_services();
    cd_disk_ready_extended(0);
    mp_init_sound_slots();
    mp_sync_iop_services();
    mp_init_streams();
    mp_sync_iop_services();
    mp_startup_hook_stub();
    if (!mp_launch_flag_count) {
        switch (console_get_language()) {
        case 2: mp_player_settings.language = 2; break;
        case 3: mp_player_settings.language = 4; break;
        case 4: mp_player_settings.language = 3; break;
        case 5: mp_player_settings.language = 5; break;
        case 1: default: mp_player_settings.language = 0; break;
        }
    }
    if (!mp_launch_flag_count) {
        switch (console_get_display_mode()) {
        case 1: mp_player_settings.widescreen = 1; break;
        case 0: case 2: mp_player_settings.widescreen = 0; break;
        }
    }
    func_00280130(mp_blank_tile, 0x80808080, 0x100);
    sce_gs_set_def_load_image(&workspace, 0x3FFB, 1, 0, 0, 0, 8, 8);
    func_001264E0(0);
    sce_gs_exec_load_image(&workspace, mp_blank_tile);
    sce_gs_sync_path(0, 0);
    mp_load_boot_texture();
    mp_init_font_stage(0);
    /* Start timer 1 before the front end begins counting frames. */
    *(volatile u32 *)0x10000810 = 0x82;
    *(volatile u32 *)0x10000800 = 0;
    mp_init_event_ring(mp_movie_event_ring);
    mp_sync_iop_services();
}
/* localdecomp:end mp_initialize_front_end */

/* localdecomp:start mp_init_font_stage */
#include "vu0.h"
extern void mp_init_fonts();
/* mp_init_font_stage: Initialize the built-in fonts and return the incoming stage value
   unchanged. */
s32 mp_init_font_stage(s32 stage) {
    mp_init_fonts(stage);
    return stage;
}
/* localdecomp:end mp_init_font_stage */

LINKER_REMNANT("asm/mp_core/remnants", func_00286268);
