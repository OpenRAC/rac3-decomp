#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/memcard_update.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void memcard_update(void);
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 39A9A8.c's earlier functions (tools/port_from_us.py) */
extern void fill_words(void *, s32, s32);
extern u8 gadget_buffer_area[];
extern s32 gadget_next_slot;
typedef struct { u8 pad[0x34]; s32 arr[8]; } GadgetResidentSlots;
extern GadgetResidentSlots gadget_buffer_area_0039AB28;
typedef struct { s32 f0; s32 f4; } GadgetReadJob;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; } GadgetDiscEntry;
typedef struct { u8 pad[0x458C]; s32 g458C; GadgetDiscEntry el[0x30]; } GadgetDiscToc;
typedef struct { s32 w0; s32 w4; s32 w8; s32 wC; } SifDmaData;
typedef struct { s32 f0; s32 f4; u8 *f8; } GadgetReadRequest;
extern GadgetDiscToc disc_toc_0039AB78;
extern void gadget_read_done();
extern void flush_cache_syscall();
extern s32 sif_set_dma_syscall();
extern s32 sif_dma_status_syscall();
extern s32 disc_read_start_callback();
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; } GadgetReadTocEntry;
typedef struct { u8 pad[0x458C]; s32 g458C; GadgetReadTocEntry el[0x30]; } GadgetReadTocView;
extern GadgetReadTocView disc_toc_0039AC98;
typedef struct { u8 pad[0x34]; s32 f34[3]; } GadgetReadSlots;
extern GadgetReadSlots gadget_buffer_area_0039AC98;
extern s32 D_001D6000_0039AC98;
extern u8 D_001D6004_0039AC98;
extern u8 D_001D6008_0039AC98;
extern s32 disc_read_start_callback();
extern void gadget_read_done();
extern void gadget_sounds_read();
typedef struct { s32 k; u8 pad[0x10]; } GadgetPreloadTocEntry;
typedef struct { u8 pad[0x4590]; GadgetPreloadTocEntry e[0x30]; } GadgetPreloadTocView;
typedef struct { u8 d[0xC800]; } GadgetBuffer;
typedef struct { u8 pad[0x34]; s32 f34[3]; GadgetBuffer blk[1]; } GadgetSlots;
extern GadgetPreloadTocView disc_toc_0039AD90;
extern GadgetSlots gadget_buffer_area_0039AD90;
typedef struct { u8 pad[0x10]; s32 f10; u8 pad2[0xDC]; } ItemInfoRow;
typedef struct { s32 id; s32 pad[4]; } GadgetPrefetchTocEntry;
typedef struct { u8 pad[0x4590]; GadgetPrefetchTocEntry e[0x30]; } GadgetPrefetchTocView;
typedef struct { u8 pad[0x34]; s32 v[3]; } GadgetPrefetchSlots;
typedef struct { u8 pad[0x25F8]; s32 f25F8; u8 pad2[0x18]; s32 f2614; } HeroGadgetView;
extern HeroGadgetView hero;
extern u8 item_weapon_rows[];
extern s32 recent_gun_second[];
extern s16 disc_read_state[];
extern ItemInfoRow weapon_table[];
extern GadgetPrefetchTocView disc_toc_0039AE18;
extern GadgetPrefetchSlots gadget_buffer_area_0039AE18;
extern s32 gadget_is_ready(s32);
typedef struct { s32 id; s32 pad[4]; } GadgetReadyTocEntry;
typedef struct { u8 pad[0x4590]; GadgetReadyTocEntry e[0x30]; } GadgetReadyTocView;
typedef struct { u8 pad[0x34]; s32 v[3]; } GadgetReadySlots;
extern GadgetReadyTocView disc_toc[];
extern GadgetReadySlots gadget_buffer_area_short[];
typedef struct { u8 *data; u8 *clut; u8 pad8[0xC]; s32 f14; u8 pad18[0x34]; s32 tw; s32 th; u8 pad54[4]; } TextureUploadSource;
typedef struct { u8 *data; s16 f4; s16 f6; u8 *clut; u8 tw; u8 th; s16 fE; } TextureUploadEntry;
extern s32 vram_alloc_ptr;
extern s32 texture_upload_count;
extern TextureUploadEntry texture_upload_queue[];
typedef struct { u8 p0[8]; s32 f8; u8 pC[4]; s32 f10; u8 p14[0x10]; s32 f24; u8 p28[0x144]; s32 f16C; } SaveScreenRunCardView;
extern SaveScreenRunCardView memory_card_state_0039B1C0[];
extern u8 save_card_trouble_0039B1C0;
extern s32 save_card_step_g_00395FF0;
extern s32 save_card_step_0039B1C0;
extern volatile s32 save_screen_flags_0039B1C0;
extern s32 save_screen_state_frames_g_00395FF0;
extern s32 save_screen_state_frames;
extern void (*save_card_state_handlers[])(void);
typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad1[0x150];
    s32 f164;
    s32 f168;
    u8 pad2[0x10];
    s32 f17c;
} SaveCardJobView;
extern SaveCardJobView memory_card_state;
extern s32 save_card_step[];
typedef struct { 
    u8 pad[0x10]; 
    s32 f10; 
    u8 pad2[0x150]; 
    s32 f164; 
    s32 f168; 
    u8 pad3[0x10]; 
    s32 f17C; 
} S_142430x;
extern S_142430x memory_card_state_short;
extern s32 save_card_step_g;
typedef struct { u8 p0[8]; s32 f8; u8 pC[4]; s32 f10; u8 p14[0x168]; s32 f17C; } SaveScreenGoodSaveCardView;
extern SaveScreenGoodSaveCardView memory_card_state_0039B2F0;
extern s32 save_card_step_00396122;
extern s32 save_screen_flags_00396122;
extern s32 save_card_step_0039B2F0;
extern s32 save_screen_flags_0039B2F0;
extern s32 save_card_step_0039B418;
extern s32 (*save_card_load_done_callback_0039B418)();
typedef struct { u8 pad0[0x16C]; s32 f16C; u8 pad170[0xC]; s32 f17C; } SaveScreenAfterLoadCardView;
extern SaveScreenAfterLoadCardView memory_card_state_0039B418[];
extern u8 save_screen_flags_0039B468;
extern s32 save_card_step_0039B468;
extern S_142430x memory_card_state_short;
extern s32 save_card_step_g;
extern S_142430x memory_card_state_short;
extern s32 save_card_step_g;
extern s32 memory_card_state_0039B4E0[];
extern s32 save_card_step_0039B4E0;
extern s32 save_screen_flags_0039B4E0;
typedef struct { u32 b0:1, b1:1, b2:1, b3:1, b4:1, b5:1, b6:1, b7:1, b8:1, b9:1, b10:1, b11:1, b12:1, b13:1, b14:1, rest:17; } SaveScreenFlags;
extern SaveScreenFlags save_screen_flags_f;
extern s32 memory_card_type[];
extern u8 D_001D5BDD;
extern s32 save_card_step_g;
extern s32 memory_card_state_0039B598[];
extern s32 save_card_step_0039B598;
extern s32 save_screen_flags_0039B598;
extern u8 front_end_active;
extern void save_card_clear_answers(void);
extern S_142430x memory_card_state_short;
extern s32 save_card_step_g;
typedef struct { u8 pad[0x15C]; s32 x15C; s32 x160; s32 x164; s32 x168; s32 x16C; } SaveScreenFormatWaitCardView;
extern SaveScreenFormatWaitCardView memory_card_state_0039B658[];
extern s32 save_screen_flags_0039B658;
extern s32 save_card_step_0039B658;
extern s32 memory_card_type[];
extern s32 save_screen_flags_0039B6B8;
extern s32 save_card_step_0039B6B8;
typedef struct { u32 b0:11; u32 f11:1; u32 rest:20; } SaveScreenSearchFlagBits;
extern s32 memory_card_state_0039B708[];
extern s32 save_card_step_0039B708;
extern union { s32 i; SaveScreenSearchFlagBits b; } D_001D4CEC_0039B708;
typedef struct { u8 p0[8]; s32 f8; s32 fC; u8 p10[8]; s16 h18; u8 p1A[6]; s32 f20; u8 p24[0x15C - 0x24]; s32 f15C; u8 p160[4]; s32 f164; u8 p168[4]; s32 f16C; } SaveScreenSearchResultCardView;
extern SaveScreenSearchResultCardView memory_card_state_0039B760[];
extern s32 save_card_step_0039B760;
typedef struct { u8 pad0[0x10]; s32 x10; u8 pad[0x15C-0x14]; s32 x15C; s32 x160; s32 x164; s32 x168; s32 x16C; } SaveScreenResearchCardView;
extern SaveScreenResearchCardView memory_card_state_0039B7F8[];
extern s32 save_screen_flags_0039B7F8;
extern s32 save_card_step_0039B7F8;
typedef struct { u8 p0[8]; s32 f8; s32 fC; u8 p10[8]; s16 f18; u8 p1A[2]; s32 f1C; s32 f20; u8 p24[0x138]; s32 f15C; u8 p160[4]; s32 f164; u8 p168[4]; s32 f16C; } SaveScreenCreatedCardView;
extern SaveScreenCreatedCardView memory_card_state_0039B850;
extern s32 save_screen_flags_00396682;
extern s32 save_screen_flags_0039B850;
extern s32 save_card_step_0039B850;
extern void (*save_card_create_done_callback_0039B850)(void);
extern s32 save_card_chosen_slot_0039B850;
extern s32 memory_card_type[];
extern s32 save_card_step_g;
extern s32 save_screen_flags_g;
extern s32 memory_card_type[];
extern s32 save_screen_flags_0039B990;
extern s32 save_card_step_0039B990;
extern u8 front_end_active;
typedef struct { u8 pad[0x15C]; s32 x15C; s32 x160; s32 x164; s32 x168; s32 x16C; } SaveScreenCreateOrderCardView;
extern SaveScreenCreateOrderCardView memory_card_state_0039BA00[];
extern s32 save_screen_flags_0039BA00;
extern s32 save_card_step_0039BA00;
typedef struct { u8 pad[0x18]; s16 f18; u8 padA[0x12E]; s32 f148; u8 padB[0x10]; s32 f15C; u8 pad2[4]; s32 f164; u8 pad3[4]; s32 f16C; } SaveScreenCreateWaitCardView;
extern SaveScreenCreateWaitCardView memory_card_state_0039BA60;
extern s32 save_screen_flags_0039BA60;
extern s32 save_card_step_0039BA60;
typedef struct { u8 pad[0x18]; u16 h18; u8 pad2[0x15C - 0x1A]; s32 x15C; s32 pad4; s32 x164; } SaveScreenSaveStartCardView;
extern SaveScreenSaveStartCardView memory_card_state_0039BAC8[];
extern void (*save_card_save_start_callback_0039BAC8)(void);
extern u16 save_card_request_slot;
extern s32 save_card_step_0039BAC8;
extern s32 save_screen_flags_0039BAC8;
extern void save_card_clear_answers(void);
typedef struct { u8 pad[0x18]; u16 h18; u8 pad2[0x148 - 0x1A]; s32 x148; u8 pad3[0x10]; s32 x15C; s32 pad4; s32 x164; } SaveScreenLoadStartCardView;
extern SaveScreenLoadStartCardView memory_card_state_0039BB88[];
extern void (*save_card_load_start_callback)(void);
extern u16 save_card_request_slot;
extern s32 save_card_step_0039BB88;
typedef struct { u8 pad[8]; s32 f8; u8 pad2[0x170]; s32 f17C; } SaveScreenHasSaveCardView;
extern SaveScreenHasSaveCardView memory_card_state_0039BBF8;
extern s32 save_card_step_0039BBF8;
extern s32 save_screen_flags_0039BBF8;
extern s32 save_screen_flags[];
extern s32 save_card_step[];
extern void (*save_card_create_done_callback)(void);
extern s32 save_screen_flags[];
extern s32 save_card_step[];
extern s32 memory_card_type[];
extern s32 save_card_step_0039BD20;
extern void (*save_card_load_done_callback)(void);
extern s32 save_screen_flags[];
extern s32 save_card_step[];
typedef struct { u8 pad[0x15C]; s32 f15C; u8 pad2[4]; s32 f164; u8 pad3[4]; s32 f16C; } SaveCardLoadingView;
extern SaveCardLoadingView memory_card_state_0039BD90;
extern s32 save_screen_flags_0039BD90;
extern s32 save_card_step_0039BD90;
extern s32 save_screen_flags[];
extern s32 save_card_step[];
typedef struct { u8 pad0[0x24]; s32 f24; u8 pad28[0x15C - 0x28]; s32 f15C; s32 pad160; s32 f164; s32 pad168; s32 f16C; u8 pad170[0xC]; s32 f17C; } SaveCardWaitView;
extern SaveCardWaitView memory_card_state_0039BE18[];
extern void (*save_card_save_done_callback)();
extern s32 save_card_step_0039BE18;
extern s32 save_screen_flags_0039BE18;
typedef struct { u8 p0[8]; s32 f8; u8 p1[4]; s32 f10; u8 p2[0x15C-0x14]; s32 f15C; u8 p3[4]; s32 f164; u8 p4[4]; s32 f16C; u8 p5[0x17C-0x170]; s32 f17C; } SaveCardStatusView;
extern SaveCardStatusView memory_card_state_0039BEB8[];
extern s32 save_card_step_0039BEB8;
extern s32 save_screen_flags_0039BEB8;
#define P D_142430_0039BEB8[0]
typedef struct { u32 b0:5; u32 f5:1; u32 b6:7; u32 f13:1; u32 rest:18; } SaveCardAnswerBits;
extern s32 memory_card_type[];
extern s32 save_card_step_0039BF40;
extern union { s32 i; SaveCardAnswerBits b; } D_001D4CEC_0039BF40;
typedef struct { char pad0[8]; s32 x8; } SaveCardTypeView;
extern SaveCardTypeView memory_card_state_0039BF98;
extern s32 save_card_step_0039BF98;
extern s32 save_screen_flags_0039BF98;
extern s32 memory_card_type[];
extern u32 save_screen_flags_0039BFF0;
extern s32 save_card_step_0039BFF0;
extern void save_card_clear_answers(void);
typedef struct { u8 pad0[0x10]; s32 f10; u8 pad14[0x148 - 0x14]; s32 f148; } SaveCardCreateView;
typedef struct { u32 b0:1, b1:1, b2:1, b3:1, b4:1, b5:1, b6:1, b7:1, b8:1, b9:1, b10:1, b11:1, b12:1, b13:1, b14:1, rest:17; } SaveCardSelectFlagBits;
extern SaveCardCreateView memory_card_state_0039C050[];
extern s32 save_card_load_start_callback_0039C050;
extern s32 save_card_load_done_callback_0039C050;
extern s32 save_card_save_start_callback;
extern s32 save_card_save_done_callback_0039C050;
extern s32 save_card_create_done_callback_0039C050;
extern s8 save_card_is_load;
extern SaveCardSelectFlagBits save_screen_flags_f_396E80;
extern s8 save_card_trouble;
extern s32 save_card_select_slot();
extern void save_card_clear_answers(void);
typedef struct { u8 pad[0x10]; s32 x10; u8 padA[0x134]; s32 x148; } S_a;
extern void save_card_clear_answers(void);
extern s32 save_card_save_start_callback;
extern s32 save_card_save_done_callback_0039C0E8;
extern s32 save_card_request_slot_0039C0E8;
extern s32 save_card_load_start_callback_0039C0E8;
extern s32 save_card_load_done_callback_0039C0E8;
extern s32 save_card_create_done_callback_0039C0E8;
extern s8 save_card_is_load;
extern s32 save_screen_flags_0039C0E8;
extern s8 save_card_trouble;
extern S_a memory_card_state_0039C0E8[];
extern void save_card_request_save();
extern s32 save_screen_flags_g;
typedef struct { u8 pad0[0x10]; s32 f10; u8 pad14[0x148 - 0x14]; s32 f148; } SaveCardLoadView;
typedef struct { u32 b0:1, b1:1, b2:1, b3:1, b4:1, b5:1, b6:1, b7:1, b8:1, b9:1, b10:1, b11:1, b12:1, b13:1, b14:1, rest:17; } SaveCardLoadFlagBits;
extern SaveCardLoadView memory_card_state_0039C1A0[];
extern s32 save_card_load_start_callback_0039C1A0;
extern s32 save_card_load_done_callback_0039C1A0;
extern s32 save_card_request_slot_0039C1A0;
extern s32 save_card_save_start_callback;
extern s32 save_card_save_done_callback_0039C1A0;
extern s32 save_card_create_done_callback_0039C1A0;
extern s8 save_card_trouble;
extern SaveCardLoadFlagBits save_screen_flags_f_396FD0;
extern s8 save_card_is_load;
extern void save_card_clear_answers(void);
extern s32 save_screen_flags_g;
extern s32 save_card_chosen_slot;
extern s32 save_screen_flags[];
extern s32 D_00142578[];
extern s32 save_screen_flags_0039C250;
extern s32 D_00142578[];
extern s32 save_screen_flags_0039C270;
extern u8 save_card_trouble_g;
extern SaveCardJobView memory_card_state;
typedef struct { u8 pad[0x18]; u16 h18; u8 pad2[0x148 - 0x1A]; s32 f148; u8 p14C[0x18]; s32 f164; s32 f168; u8 p16C[8]; s32 f174; } SaveCardWriteView;
extern SaveCardWriteView memory_card_state_0039C2D0[];
extern u16 save_card_request_slot;
extern s32 level_current_0039C2D0;
extern s32 memcard_save_clock;
extern u8 map_record_buffers[];
extern void boot_sce_cd_read_clock();
extern void sce_scf_get_local_time_from_rtc();
extern void map_mask_store();
extern void save_data_build();
extern SaveScreenFlags save_screen_flags_f;
extern SaveScreenFlags save_screen_flags_f;
extern SaveScreenFlags save_screen_flags_f;
extern s32 save_screen_flags[];
extern SaveScreenFlags save_screen_flags_f;
extern char save_card_exe_path[];
extern char save_card_dir_name[], save_card_dir_pattern[], save_card_icon_sys_path[], save_card_icon_path[], save_card_padding_path[];
extern char save_card_net_path[], save_card_slot_path_format[];
extern void func_0011BB58(char *, void *, s32);
extern u8 save_global_section_table[];
extern u8 save_level_section_table[];
extern s32 savegame_block_size();
extern s32 save_block_unpack();
extern void hero_gear_invalidate();
typedef struct { u8 pad[0x64C]; s32 f64C; u8 p650[0x10]; s32 f660; s32 f664; } DefaultSaveDiscToc;
typedef struct { u8 pad[0x18]; s16 f18; u8 p1A[0x162]; s32 f17C; } SaveCardResetView;
typedef struct { u8 pad[0x18]; s32 f18; u8 p1C[0x14]; s32 f30; } NewGameShipReset;
extern DefaultSaveDiscToc disc_toc_0039C6E0;
extern SaveCardResetView memory_card_state_0039C6E0;
extern NewGameShipReset D_16C580_0039C6E0;
extern u8 display_is_50hz[];
extern s32 level_current_0039C6E0;
extern s32 D_001D4B60_0039C6E0, save_screen_flags_0039C6E0, wrench_current_look, clank_texture_state;
extern void temp_buffer_get();
extern s32 disc_read_update();
extern s32 disc_read();
extern void copy_memory_aligned();
extern void save_data_restore();

/* localdecomp:start func_0039C7F0 */
typedef struct {
    s32 port;  s32 slot;  s32 type;  s32 free;
    s32 info_result;   s32 formatted;   s16 save_file;   s16 summary_file;   s32 old_save_bonus_count;
    s32 used_kb;   s32 load_errors;   s32 global_block_size;   s32 level_block_size;   s32 f30;
    u8 p34[0x18]; s32 f4C; u8 p50[0x18]; s32 f68; u8 p6C[0x18]; s32 f84; u8 p88[0x18];
} MemcardSlot;
typedef struct {
    MemcardSlot card[2];
    s32 sync_command, sync_result, f148, active_card, level_index, waiting, file, state, step, request, request_card, message, message_card, io_buffer, io_size, f17C, poll_card, poll_delay, written_kb;
} MemcardWork;
typedef struct { u8 p0[0x10]; s32 size; u8 p14[0xC]; u8 name[0x20]; } MemcardDirEntry;
typedef struct { s32 type; s32 size; u8 d[0x40]; } SaveChunk;
typedef struct { u8 p0[0x48]; s32 f48; } OldSaveBonusView;
extern MemcardWork memory_card_state_0039C7F0;
extern OldSaveBonusView player_bolts;
extern MemcardDirEntry save_card_dir_entries[];
extern u8 save_card_dir_entry_name[];
extern char save_card_dir_name[], save_card_dir_pattern[], save_card_icon_sys_path[], save_card_icon_sys_name[], save_card_icon_path[], save_card_icon_name[], save_card_padding_path[];
extern char save_card_padding_name[], save_card_net_path[], save_card_net_name[], save_card_slot_path_format[];
extern u32 level_current;
extern char memcard_save_file_prefix[], memcard_save_file_extension[], save_card_delete_path_format[], rac1_save_path_us[], rac1_save_path_eu[], rac1_save_path_jp[];
extern char rac2_save_path_us[], rac2_save_path_eu[], rac2_save_path_jp[], rac2_save_path_kr[];
__asm__(".extern D_001D6318, 4");
extern s32 save_net_section_table;
extern s16 disc_read_state[];
extern u8 save_global_image[], save_global_image_chunks[], save_level_image[];
extern s32 mc_sync(s32, s32 *, s32 *);
extern s32 sce_mc_get_info(s32, s32, s32 *, s32 *, s32 *);
extern s32 mc_format(s32, s32);
extern s32 mc_unformat(s32, s32);
extern s32 mc_get_dir(s32, s32, char *, s32, s32, void *);
extern s32 func_0011A264(s32, s32, s32);
extern s32 libc_strcmp(u8 *, char *);
extern s32 libc_strncmp(u8 *, char *, s32);
extern void libc_strcpy();
extern s32 libc_sprintf();
extern s32 func_12DCA0(s32, s32, char *, s32);
extern s32 func_12E050(s32, void *, s32);
extern s32 func_12E168(s32, void *, s32);
extern s32 func_12DE00(s32);
extern s32 sce_mc_mkdir(s32, s32, char *);
extern s32 mc_delete(s32, s32, char *);
extern s32 func_12DEC0(s32, s32, s32);
extern s32 disc_read_start(s32, s32, s32);
extern s32 save_section_pack();
extern s32 save_checksum_ok();
extern void memcard_read_slot_summary();

/* Per-frame update of the memory card worker. Each call either waits for the outstanding card
   command or advances one step of the current state: polling both ports, formatting, checking,
   creating, deleting, loading and saving the game's files, and looking for saves of earlier
   games. Errors are reported as a message code with the card they belong to. */
void memcard_update(void) {
    s32 found[4];
    char path[0x40];
    s32 image_size;

    if (memory_card_state_0039C7F0.waiting != 0) {
        memory_card_state_0039C7F0.waiting = mc_sync(1, &memory_card_state_0039C7F0.sync_command, &memory_card_state_0039C7F0.sync_result) == 0;
        return;
    }
    memory_card_state_0039C7F0.waiting = 1;
    switch (memory_card_state_0039C7F0.state) {
    case 0:
        if ((u32)memory_card_state_0039C7F0.poll_card >= 2) memory_card_state_0039C7F0.poll_card = 0;
        if (sce_mc_get_info(memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.poll_card].port, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.poll_card].slot, &memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.poll_card].type, &memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.poll_card].free, &memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.poll_card].formatted) == 0) memory_card_state_0039C7F0.state = 1;
        break;
    case 1:
        if (memory_card_state_0039C7F0.sync_result != 0) {
            memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.poll_card].save_file = -4;
            memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.poll_card].info_result = memory_card_state_0039C7F0.sync_result;
            memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.poll_card].load_errors = -1;
            memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.poll_card].used_kb = 0;
            memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.poll_card].f30 = -1;
            memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.poll_card].f4C = -1;
            memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.poll_card].f68 = -1;
            memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.poll_card].f84 = -1;
            memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.poll_card].old_save_bonus_count = 0;
        }
        memory_card_state_0039C7F0.poll_card++;
        if (memory_card_state_0039C7F0.request_card < memory_card_state_0039C7F0.poll_card && memory_card_state_0039C7F0.request >= 0) {
            memory_card_state_0039C7F0.state = 2;
            if (memory_card_state_0039C7F0.request_card >= 0) {
                if (memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.request_card].info_result == 0 || memory_card_state_0039C7F0.request == 0x18) {
                    memory_card_state_0039C7F0.active_card = memory_card_state_0039C7F0.request_card;
                    memory_card_state_0039C7F0.state = memory_card_state_0039C7F0.request;
                    memory_card_state_0039C7F0.message = 0;
                } else {
                    memory_card_state_0039C7F0.message = 0x271A;
                }
            } else {
                memory_card_state_0039C7F0.message = 0x271A;
            }
            memory_card_state_0039C7F0.request = -1;
            memory_card_state_0039C7F0.request_card = -1;
        } else {
            if (memory_card_state_0039C7F0.poll_card < 2) memory_card_state_0039C7F0.state = 0; else memory_card_state_0039C7F0.state = 2;
            memory_card_state_0039C7F0.waiting = 0;
        }
        break;
    case 2:
        memory_card_state_0039C7F0.poll_delay++;
        if (memory_card_state_0039C7F0.request >= 0 || memory_card_state_0039C7F0.poll_delay > 10) {
            memory_card_state_0039C7F0.poll_delay = 0;
            memory_card_state_0039C7F0.poll_card = 0;
            memory_card_state_0039C7F0.state = 0;
        }
        memory_card_state_0039C7F0.waiting = 0;
        break;
    /* State 3 formats the card. */
    case 3:
        if (memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].formatted == 0) {
            if (mc_format(memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].port, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].slot) == 0) memory_card_state_0039C7F0.state = 4;
        } else {
            memory_card_state_0039C7F0.waiting = 0;
            memory_card_state_0039C7F0.state = 2;
        }
        break;
    case 4:
        if (memory_card_state_0039C7F0.sync_result != 0) {
            memory_card_state_0039C7F0.message = 1;
            memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
            memory_card_state_0039C7F0.state = 0;
            memory_card_state_0039C7F0.active_card = 0;
            memory_card_state_0039C7F0.waiting = 0;
            break;
        }
        memory_card_state_0039C7F0.state = 0;
        memory_card_state_0039C7F0.active_card = 0;
        memory_card_state_0039C7F0.waiting = 0;
        break;
    case 5:
        if (memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].formatted == 0) {
            if (mc_unformat(memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].port, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].slot) == 0) memory_card_state_0039C7F0.state = 6;
        } else {
            memory_card_state_0039C7F0.waiting = 0;
            memory_card_state_0039C7F0.state = 2;
        }
        break;
    case 6:
        if (memory_card_state_0039C7F0.sync_result != 0) {
            memory_card_state_0039C7F0.message = 2;
            memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
            memory_card_state_0039C7F0.state = 0;
            memory_card_state_0039C7F0.active_card = 0;
            memory_card_state_0039C7F0.waiting = 0;
            break;
        }
        memory_card_state_0039C7F0.state = 0;
        memory_card_state_0039C7F0.active_card = 0;
        memory_card_state_0039C7F0.waiting = 0;
        break;
    /* States 7 and 8 check that the save directory is complete and read the block sizes of the
       first save. */
    case 7:
        if (mc_get_dir(memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].port, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].slot, save_card_dir_pattern, 0, 0xB, save_card_dir_entries) == 0) {
            memory_card_state_0039C7F0.step = 0;
            memory_card_state_0039C7F0.state = 8;
        }
        break;
    case 8:
        switch (memory_card_state_0039C7F0.step) {
        case 0:
            if (memory_card_state_0039C7F0.sync_result > 0) {
                s32 i, used_kb, has_file_a, has_file_b, has_file_c, has_file_d, n, used_kb_plus_one;
                has_file_a = 0;
                func_0011A264((s32)found, 0, 0x10);
                has_file_b = 0;
                has_file_c = 0;
                has_file_d = 0;
                i = 0;
                used_kb = 0;
                for (; i < memory_card_state_0039C7F0.sync_result; i++) {
                    MemcardDirEntry *entry = &save_card_dir_entries[i];
                    used_kb += (u32)(entry->size + 0x3FF) >> 10;
                    if (libc_strcmp(save_card_dir_entries[i].name, save_card_icon_sys_name) == 0) has_file_a = 1;
                    if (libc_strcmp(save_card_dir_entries[i].name, save_card_icon_name) == 0) has_file_b = 1;
                    if (libc_strcmp(save_card_dir_entries[i].name, save_card_padding_name) == 0) has_file_c = 1;
                    if (libc_strcmp(save_card_dir_entries[i].name, save_card_net_name) == 0) has_file_d = 1;
                    if (libc_strncmp(save_card_dir_entries[i].name, memcard_save_file_prefix, 4) == 0 && libc_strncmp(save_card_dir_entries[i].name + 5, memcard_save_file_extension, 4) == 0) {
                        n = entry->name[4] - '0';
                        if (n >= 0) {
                            if (n < 4) found[n] = 1;
                        }
                    }
                }
                used_kb_plus_one = used_kb + 1;
                used_kb = used_kb_plus_one + (memory_card_state_0039C7F0.sync_result + 1) / 2;
                if ((used_kb == 0x257 || used_kb == 0x258) && memory_card_state_0039C7F0.sync_result == 10 && has_file_a && has_file_b && has_file_c && has_file_d
                    && found[0] && found[1] && found[2] && found[3]) {
                    memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].used_kb = 0;
                    memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].save_file = -1;
                    memory_card_state_0039C7F0.step = 1;
                    memory_card_state_0039C7F0.waiting = 0;
                    break;
                }
                memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].used_kb = used_kb;
                memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].save_file = -2;
            } else {
                memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].save_file = -2;
                if (memory_card_state_0039C7F0.sync_result == -2) {
                    memory_card_state_0039C7F0.message = 3;
                    memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
                } else if (memory_card_state_0039C7F0.sync_result >= 0) {
                    memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].save_file = -2;
                } else if (memory_card_state_0039C7F0.sync_result != -4) {
                    memory_card_state_0039C7F0.message = 4;
                    memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
                }
            }
            memory_card_state_0039C7F0.state = 0;
            memory_card_state_0039C7F0.active_card = 0;
            memory_card_state_0039C7F0.waiting = 0;
            break;
        case 1:
            libc_sprintf(path, save_card_slot_path_format, 0);
            if (func_12DCA0(memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].port, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].slot, path, 1) == 0) memory_card_state_0039C7F0.step++;
            break;
        case 2:
            if (memory_card_state_0039C7F0.sync_result >= 0) {
                memory_card_state_0039C7F0.file = memory_card_state_0039C7F0.sync_result;
                memory_card_state_0039C7F0.step = 3;
            } else {
                memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].save_file = -2;
                memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
                if (memory_card_state_0039C7F0.sync_result == -7) memory_card_state_0039C7F0.message = 0x2710;
                else if (memory_card_state_0039C7F0.sync_result == -5) memory_card_state_0039C7F0.message = 0x2711;
                else if (memory_card_state_0039C7F0.sync_result == -4) memory_card_state_0039C7F0.message = 0x2712;
                else if (memory_card_state_0039C7F0.sync_result == -3) memory_card_state_0039C7F0.message = 0x2713;
                else if (memory_card_state_0039C7F0.sync_result == -2) memory_card_state_0039C7F0.message = 3;
                else memory_card_state_0039C7F0.message = 4;
                memory_card_state_0039C7F0.state = 0;
                memory_card_state_0039C7F0.active_card = 0;
            }
            memory_card_state_0039C7F0.waiting = 0;
            break;
        case 3:
            memory_card_state_0039C7F0.io_size = 8;
            if (func_12E050(memory_card_state_0039C7F0.file, &memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].global_block_size, 8) == 0) memory_card_state_0039C7F0.step = 4;
            break;
        case 4:
            if (memory_card_state_0039C7F0.sync_result == memory_card_state_0039C7F0.io_size) {
                memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].load_errors = 0;
                if (memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].global_block_size != savegame_block_size(save_global_section_table)) memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].load_errors++;
                if (memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].level_block_size != savegame_block_size(save_level_section_table)) memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].load_errors++;
                memory_card_state_0039C7F0.waiting = 0;
                memory_card_state_0039C7F0.step = 5;
            } else {
                memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].save_file = -2;
                memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
                if (memory_card_state_0039C7F0.sync_result >= 0) {
                    memory_card_state_0039C7F0.message = 0x2716;
                    if (func_12DE00(memory_card_state_0039C7F0.file) == 0) {
                        memory_card_state_0039C7F0.state = 0;
                        memory_card_state_0039C7F0.active_card = 0;
                        memory_card_state_0039C7F0.waiting = 0;
                    }
                } else {
                    if (memory_card_state_0039C7F0.sync_result == -5) memory_card_state_0039C7F0.message = 0x2711;
                    else if (memory_card_state_0039C7F0.sync_result == -4) memory_card_state_0039C7F0.message = 0x2714;
                    else if (memory_card_state_0039C7F0.sync_result == -3) memory_card_state_0039C7F0.message = 0x2715;
                    else if (memory_card_state_0039C7F0.sync_result == -2) memory_card_state_0039C7F0.message = 3;
                    else memory_card_state_0039C7F0.message = 4;
                    memory_card_state_0039C7F0.state = 0;
                    memory_card_state_0039C7F0.active_card = 0;
                    memory_card_state_0039C7F0.waiting = 0;
                }
            }
            break;
        case 5:
            if (func_12DE00(memory_card_state_0039C7F0.file) == 0) {
                memory_card_state_0039C7F0.waiting = 0;
                memory_card_state_0039C7F0.state = 0x15;
            }
            break;
        }
        break;
    /* States 9 and 10 create the save directory and its files, 600 KB in all. */
    case 9:
        memory_card_state_0039C7F0.state = 10;
        memory_card_state_0039C7F0.written_kb = 6;
        memory_card_state_0039C7F0.step = 0;
        memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].save_file = 0;
    case 10:
        switch (memory_card_state_0039C7F0.step) {
        case 0:
            if (memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].free + memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].used_kb >= 0x258) {
                memory_card_state_0039C7F0.step = 1;
            } else {
                memory_card_state_0039C7F0.message = 7;
                memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
                memory_card_state_0039C7F0.state = 0;
                memory_card_state_0039C7F0.active_card = 0;
            }
            memory_card_state_0039C7F0.waiting = 0;
            break;
        case 1:
            if (sce_mc_mkdir(memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].port, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].slot, save_card_dir_name) == 0) memory_card_state_0039C7F0.step = 2;
            break;
        case 2:
            if (memory_card_state_0039C7F0.sync_result == 0 || memory_card_state_0039C7F0.sync_result == -4) {
                memory_card_state_0039C7F0.step = 3;
            } else {
                memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
                if (memory_card_state_0039C7F0.sync_result == -3) memory_card_state_0039C7F0.message = 7;
                else if (memory_card_state_0039C7F0.sync_result == -2) memory_card_state_0039C7F0.message = 6;
                else memory_card_state_0039C7F0.message = 0xD;
                memory_card_state_0039C7F0.state = 0;
                memory_card_state_0039C7F0.active_card = 0;
                memory_card_state_0039C7F0.waiting = 0;
            }
            break;
        case 3: {
            s32 *disc_data;
            ((s32 (*)())temp_buffer_get)(disc_toc_0039C6E0.f664 << 11, &disc_data);
            ((void (*)(s32, s32, s32))disc_read_start)((s32)disc_data, disc_toc_0039C6E0.f660 + disc_toc_0039C6E0.f64C, disc_toc_0039C6E0.f664);
            memory_card_state_0039C7F0.step = 4;
            memory_card_state_0039C7F0.waiting = 0;
            break;
        }
        case 4:
            if (disc_read_state[0] == 0) memory_card_state_0039C7F0.step = 5;
            memory_card_state_0039C7F0.waiting = 0;
            break;
        case 5: case 9: case 13: case 17: case 22:
            switch (memory_card_state_0039C7F0.step) {
            case 5: libc_strcpy(found, save_card_icon_sys_path); break;
            case 9: libc_strcpy(found, save_card_icon_path); break;
            case 22: libc_strcpy(found, save_card_padding_path); break;
            case 13: libc_strcpy(found, save_card_net_path); break;
            case 17: libc_sprintf(found, save_card_slot_path_format, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].save_file); break;
            }
            if (func_12DCA0(memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].port, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].slot, (char *)found, 0x203) == 0) {
                memory_card_state_0039C7F0.file = -1;
                memory_card_state_0039C7F0.step++;
            }
            break;
        case 6: case 10: case 14: case 18: case 23:
            if (memory_card_state_0039C7F0.sync_result >= 0) {
                s32 *disc_data;
                if (memory_card_state_0039C7F0.file < 0) memory_card_state_0039C7F0.file = memory_card_state_0039C7F0.sync_result;
                ((s32 (*)())temp_buffer_get)(disc_toc_0039C6E0.f664 << 11, &disc_data);
                switch (memory_card_state_0039C7F0.step) {
                case 6:
                    memory_card_state_0039C7F0.io_size = 0x3C4;
                    memory_card_state_0039C7F0.io_buffer = (s32)disc_data + disc_data[0];
                    memory_card_state_0039C7F0.written_kb++;
                    break;
                case 10:
                    memory_card_state_0039C7F0.io_size = disc_data[3];
                    memory_card_state_0039C7F0.io_buffer = (s32)disc_data + disc_data[2];
                    memory_card_state_0039C7F0.written_kb += (memory_card_state_0039C7F0.io_size + 0x3FF) >> 10;
                    break;
                case 23:
                    memory_card_state_0039C7F0.io_buffer = (s32)&level_current;
                    memory_card_state_0039C7F0.io_size = (0x258 - memory_card_state_0039C7F0.written_kb) << 10;
                    break;
                case 14: {
                    s32 n = save_section_pack(save_global_image, 0, &save_net_section_table);
                    memory_card_state_0039C7F0.io_buffer = (s32)save_global_image;
                    memory_card_state_0039C7F0.io_size = n;
                    memory_card_state_0039C7F0.written_kb += (memory_card_state_0039C7F0.io_size + 0x3FF) >> 10;
                    break;
                }
                case 18: {
                    s32 n = savegame_block_size(save_global_section_table);
                    n += savegame_block_size(save_level_section_table) * 0x25;
                    memory_card_state_0039C7F0.io_size = n + 8;
                    memory_card_state_0039C7F0.io_buffer = (s32)disc_data + disc_data[4];
                    memory_card_state_0039C7F0.written_kb += (memory_card_state_0039C7F0.io_size + 0x3FF) >> 10;
                    break;
                }
                }
                if (func_12E168(memory_card_state_0039C7F0.file, (void *)memory_card_state_0039C7F0.io_buffer, memory_card_state_0039C7F0.io_size) == 0) memory_card_state_0039C7F0.step++;
            } else {
                memory_card_state_0039C7F0.message = 0xA;
                memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
                memory_card_state_0039C7F0.state = 0;
                memory_card_state_0039C7F0.active_card = 0;
                memory_card_state_0039C7F0.waiting = 0;
            }
            break;
        case 7: case 11: case 15: case 19: case 24:
            if (memory_card_state_0039C7F0.sync_result == memory_card_state_0039C7F0.io_size) {
                if (func_12DE00(memory_card_state_0039C7F0.file) == 0) memory_card_state_0039C7F0.step++;
            } else {
                memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
                if (memory_card_state_0039C7F0.sync_result >= 0) {
                    memory_card_state_0039C7F0.message = 0xB;
                    if (func_12DE00(memory_card_state_0039C7F0.file) == 0) {
                        memory_card_state_0039C7F0.state = 0;
                        memory_card_state_0039C7F0.active_card = 0;
                        memory_card_state_0039C7F0.waiting = 0;
                    }
                } else {
                    if (memory_card_state_0039C7F0.sync_result == -4) memory_card_state_0039C7F0.message = 8;
                    else if (memory_card_state_0039C7F0.sync_result == -3) memory_card_state_0039C7F0.message = 7;
                    else if (memory_card_state_0039C7F0.sync_result == -2) memory_card_state_0039C7F0.message = 6;
                    else memory_card_state_0039C7F0.message = 0xD;
                    memory_card_state_0039C7F0.state = 0;
                    memory_card_state_0039C7F0.active_card = 0;
                    memory_card_state_0039C7F0.waiting = 0;
                }
            }
            break;
        case 8: case 12: case 16: case 20:
            if (memory_card_state_0039C7F0.sync_result == 0) {
                memory_card_state_0039C7F0.step++;
            } else {
                memory_card_state_0039C7F0.message = 0xC;
                memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
                memory_card_state_0039C7F0.state = 0;
                memory_card_state_0039C7F0.active_card = 0;
            }
            memory_card_state_0039C7F0.waiting = 0;
            break;
        case 21:
            if (++memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].save_file < 4) memory_card_state_0039C7F0.step = 0x11;
            else memory_card_state_0039C7F0.step++;
            memory_card_state_0039C7F0.waiting = 0;
            break;
        case 25:
            memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].global_block_size = savegame_block_size(save_global_section_table);
            memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].level_block_size = savegame_block_size(save_level_section_table);
            memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].save_file = -1;
            memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].load_errors = 0;
            memory_card_state_0039C7F0.state = 0;
            memory_card_state_0039C7F0.active_card = 0;
            break;
        }
        break;
    /* States 11 and 12 delete the save directory. */
    case 11:
        memory_card_state_0039C7F0.state = 12;
        memory_card_state_0039C7F0.step = 0;
        memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].save_file = -2;
    case 12:
        switch (memory_card_state_0039C7F0.step) {
        case 0:
            if (mc_get_dir(memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].port, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].slot, save_card_dir_pattern, 0, 1, save_card_dir_entries) == 0) memory_card_state_0039C7F0.step = 1;
            break;
        case 1:
            if (memory_card_state_0039C7F0.sync_result == 1) {
                libc_sprintf(found, save_card_delete_path_format, save_card_dir_name, save_card_dir_entry_name);
                if (mc_delete(memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].port, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].slot, (char *)found) == 0) memory_card_state_0039C7F0.step = 2;
                break;
            }
            if (memory_card_state_0039C7F0.sync_result == 0) {
                memory_card_state_0039C7F0.step = 3;
            } else {
                memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
                if (memory_card_state_0039C7F0.sync_result == -5) memory_card_state_0039C7F0.message = 0x10;
                else if (memory_card_state_0039C7F0.sync_result == -4) memory_card_state_0039C7F0.message = 0xF;
                else if (memory_card_state_0039C7F0.sync_result == -2) memory_card_state_0039C7F0.message = 0xE;
                else memory_card_state_0039C7F0.message = 0x12;
                memory_card_state_0039C7F0.state = 0;
                memory_card_state_0039C7F0.active_card = 0;
            }
            memory_card_state_0039C7F0.waiting = 0;
            break;
        case 2:
            if (mc_get_dir(memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].port, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].slot, save_card_dir_pattern, 1, 1, save_card_dir_entries) == 0) memory_card_state_0039C7F0.step = 1;
            break;
        case 3:
            if (mc_delete(memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].port, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].slot, save_card_dir_name) == 0) memory_card_state_0039C7F0.step = 4;
            break;
        case 4:
            if (memory_card_state_0039C7F0.sync_result != 0) {
                memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
                if (memory_card_state_0039C7F0.sync_result == -6) memory_card_state_0039C7F0.message = 0x11;
                else if (memory_card_state_0039C7F0.sync_result == -5) memory_card_state_0039C7F0.message = 0x10;
                else if (memory_card_state_0039C7F0.sync_result == -4) memory_card_state_0039C7F0.message = 0xF;
                else if (memory_card_state_0039C7F0.sync_result == -2) memory_card_state_0039C7F0.message = 0xE;
                else memory_card_state_0039C7F0.message = 0x12;
            }
            memory_card_state_0039C7F0.state = 0;
            memory_card_state_0039C7F0.active_card = 0;
            memory_card_state_0039C7F0.waiting = 0;
            break;
        }
        break;
    case 21:
        memory_card_state_0039C7F0.state = 0x16;
        memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].summary_file = -1;
        memory_card_state_0039C7F0.level_index = 0;
        break;
    case 22:
        memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].summary_file++;
        if (memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].summary_file < 4) {
            memory_card_state_0039C7F0.step = 0;
            memory_card_state_0039C7F0.state = 0x17;
        } else {
            memory_card_state_0039C7F0.state = 0;
            memory_card_state_0039C7F0.active_card = 0;
            memory_card_state_0039C7F0.waiting = 0;
        }
        break;
    /* States 13 and 14 load the selected save file; 21 to 23 use the same steps to read the
       summary of each of the four files. */
    case 13:
        if (memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].save_file < 0) {
            memory_card_state_0039C7F0.message = 0x13;
            memory_card_state_0039C7F0.state = 0;
            memory_card_state_0039C7F0.active_card = 0;
            memory_card_state_0039C7F0.waiting = 0;
            break;
        }
        memory_card_state_0039C7F0.level_index = 0;
        memory_card_state_0039C7F0.step = 0;
        memory_card_state_0039C7F0.state = 14;
    case 14:
    case 23:
        switch (memory_card_state_0039C7F0.step) {
        case 0:
            if (memory_card_state_0039C7F0.state == 0x17) libc_sprintf(found, save_card_slot_path_format, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].summary_file);
            else libc_sprintf(found, save_card_slot_path_format, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].save_file);
            if (func_12DCA0(memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].port, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].slot, (char *)found, 1) == 0) memory_card_state_0039C7F0.step++;
            break;
        case 1:
            if (memory_card_state_0039C7F0.sync_result >= 0) {
                memory_card_state_0039C7F0.file = memory_card_state_0039C7F0.sync_result;
                memory_card_state_0039C7F0.step = 2;
            } else {
                memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
                if (memory_card_state_0039C7F0.sync_result == -7) memory_card_state_0039C7F0.message = 0x14;
                else if (memory_card_state_0039C7F0.sync_result == -5) memory_card_state_0039C7F0.message = 0x15;
                else if (memory_card_state_0039C7F0.sync_result == -4) memory_card_state_0039C7F0.message = 0x16;
                else if (memory_card_state_0039C7F0.sync_result == -3) memory_card_state_0039C7F0.message = 0x17;
                else if (memory_card_state_0039C7F0.sync_result == -2) memory_card_state_0039C7F0.message = 0x18;
                else memory_card_state_0039C7F0.message = 0x1C;
                memory_card_state_0039C7F0.state = 0;
                memory_card_state_0039C7F0.active_card = 0;
            }
            memory_card_state_0039C7F0.waiting = 0;
            break;
        case 2:
            memory_card_state_0039C7F0.io_size = 8;
            if (func_12E050(memory_card_state_0039C7F0.file, &memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].global_block_size, 8) == 0) memory_card_state_0039C7F0.step = 3;
            break;
        case 3:
            if (memory_card_state_0039C7F0.sync_result == memory_card_state_0039C7F0.io_size) {
                memory_card_state_0039C7F0.waiting = 0;
                memory_card_state_0039C7F0.step = 4;
            } else {
                memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
                if (memory_card_state_0039C7F0.sync_result >= 0) {
                    memory_card_state_0039C7F0.message = 0x1B;
                    if (func_12DE00(memory_card_state_0039C7F0.file) == 0) {
                        memory_card_state_0039C7F0.state = 0;
                        memory_card_state_0039C7F0.active_card = 0;
                        memory_card_state_0039C7F0.waiting = 0;
                    }
                } else {
                    if (memory_card_state_0039C7F0.sync_result == -5) memory_card_state_0039C7F0.message = 0x15;
                    else if (memory_card_state_0039C7F0.sync_result == -4) memory_card_state_0039C7F0.message = 0x19;
                    else if (memory_card_state_0039C7F0.sync_result == -3) memory_card_state_0039C7F0.message = 0x1A;
                    else if (memory_card_state_0039C7F0.sync_result == -2) memory_card_state_0039C7F0.message = 0x18;
                    else memory_card_state_0039C7F0.message = 0x1C;
                    memory_card_state_0039C7F0.state = 0;
                    memory_card_state_0039C7F0.active_card = 0;
                    memory_card_state_0039C7F0.waiting = 0;
                }
            }
            break;
        case 4:
            memory_card_state_0039C7F0.io_size = memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].global_block_size;
            if (func_12E050(memory_card_state_0039C7F0.file, save_global_image, memory_card_state_0039C7F0.io_size) == 0) memory_card_state_0039C7F0.step = 5;
            break;
        case 5:
            if (memory_card_state_0039C7F0.sync_result == memory_card_state_0039C7F0.io_size) {
                if (memory_card_state_0039C7F0.state == 0x17) {
                    memcard_read_slot_summary(save_global_image, memory_card_state_0039C7F0.active_card, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].summary_file);
                    memory_card_state_0039C7F0.step = 8;
                } else {
                    memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].load_errors = ((s32 (*)())save_block_unpack)(save_global_image, save_global_image + memory_card_state_0039C7F0.sync_result, 0, save_global_section_table);
                    memory_card_state_0039C7F0.step = 6;
                }
                memory_card_state_0039C7F0.waiting = 0;
            } else {
                memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
                if (memory_card_state_0039C7F0.sync_result >= 0) {
                    memory_card_state_0039C7F0.message = 0x1B;
                    if (func_12DE00(memory_card_state_0039C7F0.file) == 0) {
                        memory_card_state_0039C7F0.state = 0;
                        memory_card_state_0039C7F0.active_card = 0;
                        memory_card_state_0039C7F0.waiting = 0;
                    }
                } else {
                    if (memory_card_state_0039C7F0.sync_result == -5) memory_card_state_0039C7F0.message = 0x15;
                    else if (memory_card_state_0039C7F0.sync_result == -4) memory_card_state_0039C7F0.message = 0x19;
                    else if (memory_card_state_0039C7F0.sync_result == -3) memory_card_state_0039C7F0.message = 0x1A;
                    else if (memory_card_state_0039C7F0.sync_result == -2) memory_card_state_0039C7F0.message = 0x18;
                    else memory_card_state_0039C7F0.message = 0x1C;
                    memory_card_state_0039C7F0.state = 0;
                    memory_card_state_0039C7F0.active_card = 0;
                    memory_card_state_0039C7F0.waiting = 0;
                }
            }
            break;
        case 6:
            memory_card_state_0039C7F0.io_size = memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].level_block_size;
            if (func_12E050(memory_card_state_0039C7F0.file, save_level_image, memory_card_state_0039C7F0.io_size) == 0) memory_card_state_0039C7F0.step = 7;
            break;
        case 7:
            if (memory_card_state_0039C7F0.sync_result == memory_card_state_0039C7F0.io_size) {
                memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].load_errors += ((s32 (*)())save_block_unpack)(save_level_image, save_level_image + memory_card_state_0039C7F0.sync_result, memory_card_state_0039C7F0.level_index, save_level_section_table);
                memory_card_state_0039C7F0.level_index++;
                if (memory_card_state_0039C7F0.level_index < 0x25) memory_card_state_0039C7F0.step = 6;
                else memory_card_state_0039C7F0.step = 8;
                memory_card_state_0039C7F0.waiting = 0;
            } else {
                memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
                if (memory_card_state_0039C7F0.sync_result >= 0) {
                    memory_card_state_0039C7F0.message = 0x1B;
                    if (func_12DE00(memory_card_state_0039C7F0.file) == 0) {
                        memory_card_state_0039C7F0.state = 0;
                        memory_card_state_0039C7F0.active_card = 0;
                        memory_card_state_0039C7F0.waiting = 0;
                    }
                } else {
                    if (memory_card_state_0039C7F0.sync_result == -5) memory_card_state_0039C7F0.message = 0x15;
                    else if (memory_card_state_0039C7F0.sync_result == -4) memory_card_state_0039C7F0.message = 0x19;
                    else if (memory_card_state_0039C7F0.sync_result == -3) memory_card_state_0039C7F0.message = 0x1A;
                    else if (memory_card_state_0039C7F0.sync_result == -2) memory_card_state_0039C7F0.message = 0x18;
                    else memory_card_state_0039C7F0.message = 0x1C;
                    memory_card_state_0039C7F0.state = 0;
                    memory_card_state_0039C7F0.active_card = 0;
                    memory_card_state_0039C7F0.waiting = 0;
                }
            }
            break;
        case 8:
            if (func_12DE00(memory_card_state_0039C7F0.file) == 0) {
                if (memory_card_state_0039C7F0.state == 0x17) {
                    memory_card_state_0039C7F0.waiting = 0;
                    memory_card_state_0039C7F0.state = 0x16;
                } else {
                    hero_gear_invalidate();
                    if (memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].load_errors != 0) memory_card_state_0039C7F0.message = 0x1C;
                    memory_card_state_0039C7F0.state = 0;
                    memory_card_state_0039C7F0.active_card = 0;
                }
            }
            break;
        }
        break;
    /* States 15 and 16 save only the global block and the block of one level. */
    case 15:
        if (memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].load_errors != 0) {
            memory_card_state_0039C7F0.message = 0x2717;
            memory_card_state_0039C7F0.state = 0;
            memory_card_state_0039C7F0.active_card = 0;
            memory_card_state_0039C7F0.waiting = 0;
            break;
        }
        if (memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].save_file < 0) {
            memory_card_state_0039C7F0.message = 0x1D;
            memory_card_state_0039C7F0.state = 0;
            memory_card_state_0039C7F0.active_card = 0;
            memory_card_state_0039C7F0.waiting = 0;
            break;
        }
        memory_card_state_0039C7F0.step = 0;
        memory_card_state_0039C7F0.state = 0x10;
    case 16:
        switch (memory_card_state_0039C7F0.step) {
        case 0:
            libc_sprintf(found, save_card_slot_path_format, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].save_file);
            if (func_12DCA0(memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].port, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].slot, (char *)found, 2) == 0) memory_card_state_0039C7F0.step = 1;
            break;
        case 1:
            if (memory_card_state_0039C7F0.sync_result >= 0) {
                memory_card_state_0039C7F0.file = memory_card_state_0039C7F0.sync_result;
                memory_card_state_0039C7F0.step = 2;
            } else {
                memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
                if (memory_card_state_0039C7F0.sync_result == -7) memory_card_state_0039C7F0.message = 0x1E;
                else if (memory_card_state_0039C7F0.sync_result == -5) memory_card_state_0039C7F0.message = 0x1F;
                else if (memory_card_state_0039C7F0.sync_result == -4) memory_card_state_0039C7F0.message = 0x20;
                else if (memory_card_state_0039C7F0.sync_result == -3) memory_card_state_0039C7F0.message = 0x21;
                else if (memory_card_state_0039C7F0.sync_result == -2) memory_card_state_0039C7F0.message = 0x22;
                else memory_card_state_0039C7F0.message = 0x26;
                memory_card_state_0039C7F0.state = 0;
                memory_card_state_0039C7F0.active_card = 0;
            }
            memory_card_state_0039C7F0.waiting = 0;
            break;
        case 2:
            if (func_12DEC0(memory_card_state_0039C7F0.file, 8, 0) == 0) memory_card_state_0039C7F0.step = 3;
            break;
        case 3:
            if (memory_card_state_0039C7F0.sync_result >= 0) {
                memory_card_state_0039C7F0.step = 4;
            } else if (func_12DE00(memory_card_state_0039C7F0.file) == 0) {
                memory_card_state_0039C7F0.message = 0x26;
                memory_card_state_0039C7F0.state = 0;
                memory_card_state_0039C7F0.active_card = 0;
                memory_card_state_0039C7F0.waiting = 0;
            }
            break;
        case 4:
            if (func_12E168(memory_card_state_0039C7F0.file, save_global_image, savegame_block_size(save_global_section_table)) == 0) memory_card_state_0039C7F0.step = 5;
            break;
        case 5:
            if (memory_card_state_0039C7F0.sync_result == savegame_block_size(save_global_section_table)) {
                memory_card_state_0039C7F0.step = 6;
            } else {
                memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
                if (memory_card_state_0039C7F0.sync_result >= 0) {
                    memory_card_state_0039C7F0.message = 0x25;
                    if (func_12DE00(memory_card_state_0039C7F0.file) == 0) {
                        memory_card_state_0039C7F0.state = 0;
                        memory_card_state_0039C7F0.active_card = 0;
                        memory_card_state_0039C7F0.waiting = 0;
                    }
                } else {
                    if (memory_card_state_0039C7F0.sync_result == -5) memory_card_state_0039C7F0.message = 0x1F;
                    else if (memory_card_state_0039C7F0.sync_result == -4) memory_card_state_0039C7F0.message = 0x23;
                    else if (memory_card_state_0039C7F0.sync_result == -3) memory_card_state_0039C7F0.message = 0x24;
                    else if (memory_card_state_0039C7F0.sync_result == -2) memory_card_state_0039C7F0.message = 0x22;
                    else memory_card_state_0039C7F0.message = 0x26;
                    memory_card_state_0039C7F0.state = 0;
                    memory_card_state_0039C7F0.active_card = 0;
                    memory_card_state_0039C7F0.waiting = 0;
                }
            }
            break;
        case 6:
            if (func_12DEC0(memory_card_state_0039C7F0.file, memory_card_state_0039C7F0.card[0].global_block_size + 8 + memory_card_state_0039C7F0.level_index * memory_card_state_0039C7F0.card[0].level_block_size, 0) == 0) memory_card_state_0039C7F0.step = 7;
            break;
        case 7:
            if (memory_card_state_0039C7F0.sync_result == memory_card_state_0039C7F0.card[0].global_block_size + 8 + memory_card_state_0039C7F0.level_index * memory_card_state_0039C7F0.card[0].level_block_size) {
                memory_card_state_0039C7F0.step = 8;
            } else if (func_12DE00(memory_card_state_0039C7F0.file) == 0) {
                memory_card_state_0039C7F0.state = 0;
                memory_card_state_0039C7F0.active_card = 0;
                memory_card_state_0039C7F0.waiting = 0;
            }
            break;
        case 8:
            if (func_12E168(memory_card_state_0039C7F0.file, save_level_image, savegame_block_size(save_level_section_table)) == 0) memory_card_state_0039C7F0.step = 9;
            break;
        case 9:
            if (memory_card_state_0039C7F0.sync_result == savegame_block_size(save_level_section_table)) {
                memory_card_state_0039C7F0.step = 0xA;
            } else {
                memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
                if (memory_card_state_0039C7F0.sync_result >= 0) {
                    memory_card_state_0039C7F0.message = 0x25;
                    if (func_12DE00(memory_card_state_0039C7F0.file) == 0) {
                        memory_card_state_0039C7F0.state = 0;
                        memory_card_state_0039C7F0.active_card = 0;
                        memory_card_state_0039C7F0.waiting = 0;
                    }
                } else {
                    if (memory_card_state_0039C7F0.sync_result == -5) memory_card_state_0039C7F0.message = 0x1F;
                    else if (memory_card_state_0039C7F0.sync_result == -4) memory_card_state_0039C7F0.message = 0x23;
                    else if (memory_card_state_0039C7F0.sync_result == -3) memory_card_state_0039C7F0.message = 0x24;
                    else if (memory_card_state_0039C7F0.sync_result == -2) memory_card_state_0039C7F0.message = 0x18;
                    else memory_card_state_0039C7F0.message = 0x1C;
                    memory_card_state_0039C7F0.state = 0;
                    memory_card_state_0039C7F0.active_card = 0;
                    memory_card_state_0039C7F0.waiting = 0;
                }
            }
            break;
        case 10:
            if (func_12DE00(memory_card_state_0039C7F0.file) == 0) {
                memory_card_state_0039C7F0.state = 0;
                memory_card_state_0039C7F0.active_card = 0;
            }
            break;
        }
        break;
    /* States 17 to 20 write a whole save file; 17 and 18 first fetch the initial save image from
       disc. */
    case 17: {
        s32 *disc_data;
        ((s32 (*)())temp_buffer_get)(disc_toc_0039C6E0.f664 << 11, &disc_data);
        ((void (*)(s32, s32, s32))disc_read_start)((s32)disc_data, disc_toc_0039C6E0.f660 + disc_toc_0039C6E0.f64C, disc_toc_0039C6E0.f664);
        memory_card_state_0039C7F0.step = 0x12;
        memory_card_state_0039C7F0.waiting = 0;
        break;
    }
    case 18:
        if (disc_read_state[0] == 0) {
            s32 *disc_data;
            ((s32 (*)())temp_buffer_get)(disc_toc_0039C6E0.f664 << 11, &disc_data);
            memory_card_state_0039C7F0.step = 0x13;
            memory_card_state_0039C7F0.io_buffer = (s32)disc_data + disc_data[4];
        }
        memory_card_state_0039C7F0.waiting = 0;
        break;
    case 19:
        if (memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].load_errors != 0) {
            memory_card_state_0039C7F0.message = 0x2718;
            memory_card_state_0039C7F0.state = 0;
            memory_card_state_0039C7F0.active_card = 0;
            memory_card_state_0039C7F0.waiting = 0;
            break;
        }
        if (memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].save_file < 0) {
            memory_card_state_0039C7F0.message = 0x27;
            memory_card_state_0039C7F0.state = 0;
            memory_card_state_0039C7F0.active_card = 0;
            memory_card_state_0039C7F0.waiting = 0;
            break;
        }
        memory_card_state_0039C7F0.level_index = 0;
        memory_card_state_0039C7F0.step = 0;
        memory_card_state_0039C7F0.state = 0x14;
    case 20:
        switch (memory_card_state_0039C7F0.step) {
        case 0:
            libc_sprintf(found, save_card_slot_path_format, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].save_file);
            if (func_12DCA0(memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].port, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].slot, (char *)found, 2) == 0) memory_card_state_0039C7F0.step = 1;
            break;
        case 1:
            if (memory_card_state_0039C7F0.sync_result >= 0) {
                memory_card_state_0039C7F0.file = memory_card_state_0039C7F0.sync_result;
                image_size = savegame_block_size(save_global_section_table);
                image_size += savegame_block_size(save_level_section_table) * 0x25;
                memory_card_state_0039C7F0.io_size = image_size + 8;
                if (func_12E168(memory_card_state_0039C7F0.file, (void *)memory_card_state_0039C7F0.io_buffer, memory_card_state_0039C7F0.io_size) == 0) memory_card_state_0039C7F0.step = 2;
            } else {
                memory_card_state_0039C7F0.message = 0x2B;
                memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
                memory_card_state_0039C7F0.state = 0;
                memory_card_state_0039C7F0.active_card = 0;
                memory_card_state_0039C7F0.waiting = 0;
            }
            break;
        case 2:
            if (memory_card_state_0039C7F0.sync_result == memory_card_state_0039C7F0.io_size) {
                if (func_12DE00(memory_card_state_0039C7F0.file) == 0) memory_card_state_0039C7F0.step = 3;
            } else {
                memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
                if (memory_card_state_0039C7F0.sync_result >= 0) {
                    memory_card_state_0039C7F0.message = 0xB;
                    if (func_12DE00(memory_card_state_0039C7F0.file) == 0) {
                        memory_card_state_0039C7F0.state = 0;
                        memory_card_state_0039C7F0.active_card = 0;
                        memory_card_state_0039C7F0.waiting = 0;
                    }
                } else {
                    if (memory_card_state_0039C7F0.sync_result == -4) memory_card_state_0039C7F0.message = 0x28;
                    else if (memory_card_state_0039C7F0.sync_result == -3) memory_card_state_0039C7F0.message = 0x29;
                    else if (memory_card_state_0039C7F0.sync_result == -2) memory_card_state_0039C7F0.message = 0x2A;
                    else memory_card_state_0039C7F0.message = 0x2D;
                    memory_card_state_0039C7F0.state = 0;
                    memory_card_state_0039C7F0.active_card = 0;
                    memory_card_state_0039C7F0.waiting = 0;
                }
            }
            break;
        case 3:
            if (memory_card_state_0039C7F0.sync_result != 0) {
                memory_card_state_0039C7F0.message = 0x2C;
                memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
            }
            memory_card_state_0039C7F0.state = 0;
            memory_card_state_0039C7F0.active_card = 0;
            memory_card_state_0039C7F0.waiting = 0;
            break;
        }
        break;
    /* States 24 to 31 look for saves of two earlier games and set flags in `player_bolts`.f48 for what
       they contain. */
    case 24:
        memory_card_state_0039C7F0.state = 0x19;
        memory_card_state_0039C7F0.step = 0;
        memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].old_save_bonus_count = 1;
    case 25: {
        s32 name_group = memory_card_state_0039C7F0.step / 5;
        s32 name_index = memory_card_state_0039C7F0.step % 5;
        switch (name_group) {
        case 0: libc_sprintf(found, rac1_save_path_us, name_index); break;
        case 1: libc_sprintf(found, rac1_save_path_eu, name_index); break;
        case 2: libc_sprintf(found, rac1_save_path_jp, name_index); break;
        case 3: *(u8 *)found = 0; break;
        }
        if (*(u8 *)found == 0) {
            memory_card_state_0039C7F0.state = 0x1C;
            memory_card_state_0039C7F0.waiting = 0;
        } else if (func_12DCA0(memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].port, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].slot, (char *)found, 1) == 0) {
            memory_card_state_0039C7F0.state = 0x1A;
        }
        break;
    }
    case 26:
        if (memory_card_state_0039C7F0.sync_result >= 0) {
            memory_card_state_0039C7F0.file = memory_card_state_0039C7F0.sync_result;
            if (func_12E050(memory_card_state_0039C7F0.file, save_global_image, 0x2800) == 0) memory_card_state_0039C7F0.state = 0x1B;
        } else {
            memory_card_state_0039C7F0.waiting = 0;
            memory_card_state_0039C7F0.state = 0x19;
            memory_card_state_0039C7F0.step = (memory_card_state_0039C7F0.step / 5 + 1) * 5;
        }
        break;
    case 27:
        if (memory_card_state_0039C7F0.sync_result >= 0x2800) {
            SaveChunk *ent;
            if (func_12DE00(memory_card_state_0039C7F0.file) != 0) return;
            if (save_checksum_ok(save_global_image_chunks) != 0) {
                ent = (SaveChunk *)(save_global_image_chunks + 8);
                while (ent->type != -1) {
                    if (ent->type == 10) {
                        player_bolts.f48 |= 0x40;
                        if (ent->d[0x1F] != 0) {
                            player_bolts.f48 |= 1;
                            memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].old_save_bonus_count++;
                        }
                        break;
                    }
                    ent = (SaveChunk *)((u8 *)ent + ((ent->size + 3) / 4 * 4 + 8));
                }
            }
            memory_card_state_0039C7F0.step++;
        } else {
            memory_card_state_0039C7F0.step = (memory_card_state_0039C7F0.step / 5 + 1) * 5;
        }
        memory_card_state_0039C7F0.state = 0x19;
        memory_card_state_0039C7F0.waiting = 0;
        break;
    case 28:
        memory_card_state_0039C7F0.state = 0x1D;
        memory_card_state_0039C7F0.step = 0;
        memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].old_save_bonus_count++;
    case 29:
        switch (memory_card_state_0039C7F0.step / 5) {
        case 0: libc_sprintf(found, rac2_save_path_us, memory_card_state_0039C7F0.step % 4); break;
        case 1: libc_sprintf(found, rac2_save_path_eu, memory_card_state_0039C7F0.step % 4); break;
        case 2: libc_sprintf(found, rac2_save_path_jp, memory_card_state_0039C7F0.step % 4); break;
        case 3: libc_sprintf(found, rac2_save_path_kr, memory_card_state_0039C7F0.step % 4); break;
        case 4: *(u8 *)found = 0; break;
        }
        if (*(u8 *)found == 0) {
            memory_card_state_0039C7F0.state = 0;
            memory_card_state_0039C7F0.active_card = 0;
            memory_card_state_0039C7F0.waiting = 0;
        } else if (func_12DCA0(memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].port, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].slot, (char *)found, 1) == 0) {
            memory_card_state_0039C7F0.state = 0x1E;
        }
        break;
    case 30:
        if (memory_card_state_0039C7F0.sync_result >= 0) {
            memory_card_state_0039C7F0.file = memory_card_state_0039C7F0.sync_result;
            if (func_12E050(memory_card_state_0039C7F0.file, save_global_image, 0x2800) == 0) memory_card_state_0039C7F0.state = 0x1F;
        } else {
            memory_card_state_0039C7F0.waiting = 0;
            memory_card_state_0039C7F0.state = 0x1D;
            memory_card_state_0039C7F0.step = (memory_card_state_0039C7F0.step / 5 + 1) * 5;
        }
        break;
    case 31:
        if (memory_card_state_0039C7F0.sync_result >= 0x2800) {
            SaveChunk *ent;
            if (func_12DE00(memory_card_state_0039C7F0.file) != 0) return;
            if (save_checksum_ok(save_global_image_chunks) != 0) {
                ent = (SaveChunk *)(save_global_image_chunks + 8);
                while (ent->type != -1) {
                    if (ent->type == 10) {
                        u8 *d = ent->d;
                        player_bolts.f48 |= 0x80;
                        if (d[0x29] != 0) { player_bolts.f48 |= 2; memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].old_save_bonus_count++; }
                        if (d[0x1D] != 0) { player_bolts.f48 |= 4; memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].old_save_bonus_count++; }
                        if (d[0x25] != 0) { player_bolts.f48 |= 8; memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].old_save_bonus_count++; }
                        if (d[0x2D] != 0) { player_bolts.f48 |= 0x10; memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].old_save_bonus_count++; }
                        if (d[0x1C] != 0) { player_bolts.f48 |= 0x20; memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].old_save_bonus_count++; }
                        break;
                    }
                    ent = (SaveChunk *)((u8 *)ent + ((ent->size + 3) / 4 * 4 + 8));
                }
            }
            memory_card_state_0039C7F0.step++;
        } else {
            memory_card_state_0039C7F0.step = (memory_card_state_0039C7F0.step / 5 + 1) * 5;
        }
        memory_card_state_0039C7F0.state = 0x1D;
        memory_card_state_0039C7F0.waiting = 0;
        break;
    }
}
/* localdecomp:end func_0039C7F0 */
