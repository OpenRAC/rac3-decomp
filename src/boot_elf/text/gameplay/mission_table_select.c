#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/gameplay/mission_table_select.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern s32 objective_level_update();
extern s32 objective_table_select();
/* --- end of declarations from other files --- */

/* declarations of 39A9A8.c's earlier functions (tools/port_from_us.py) */
extern void fill_words(void *, s32, s32);
extern u8 gadget_buffer_area[];
extern s32 gadget_next_slot;
typedef struct { u8 pad[0x34]; s32 arr[8]; } GadgetResidentSlots;
extern GadgetResidentSlots gadget_buffer_area_0039AB28;
typedef struct { s32 f0; s32 f4; } GadgetReadJob;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; } GadgetTocEntry;
typedef struct { u8 pad[0x458C]; s32 g458C; GadgetTocEntry el[0x30]; } GadgetTocView;
typedef struct { s32 w0; s32 w4; s32 w8; s32 wC; } GadgetSoundDma;
typedef struct { s32 f0; s32 f4; u8 *f8; } GadgetReadRequest;
extern GadgetTocView disc_toc_0039AB78;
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
typedef struct { u8 d[0xC800]; } GadgetSlotBuffer;
typedef struct { u8 pad[0x34]; s32 f34[3]; GadgetSlotBuffer blk[1]; } GadgetSlotArea;
extern GadgetPreloadTocView disc_toc_0039AD90;
extern GadgetSlotArea gadget_buffer_area_0039AD90;
typedef struct { u8 pad[0x10]; s32 f10; u8 pad2[0xDC]; } WeaponGadgetEntry;
typedef struct { s32 id; s32 pad[4]; } GadgetPrefetchTocEntry;
typedef struct { u8 pad[0x4590]; GadgetPrefetchTocEntry e[0x30]; } GadgetPrefetchTocView;
typedef struct { u8 pad[0x34]; s32 v[3]; } GadgetPrefetchSlots;
typedef struct { u8 pad[0x25F8]; s32 f25F8; u8 pad2[0x18]; s32 f2614; } HeroGadgetView;
extern HeroGadgetView hero;
extern u8 item_weapon_rows[];
extern s32 recent_gun_second[];
extern s16 disc_read_state[];
extern WeaponGadgetEntry weapon_table[];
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
typedef struct { u32 b0:1, b1:1, b2:1, b3:1, b4:1, b5:1, b6:1, b7:1, b8:1, b9:1, b10:1, b11:1, b12:1, b13:1, b14:1, rest:17; } SaveCardFlagBits;
extern SaveCardFlagBits save_screen_flags_f;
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
extern s32 memcard_save_clock_0039C2D0;
extern u8 map_record_buffers_0039C2D0[];
extern void boot_sce_cd_read_clock();
extern void sce_scf_get_local_time_from_rtc();
extern void map_mask_store();
extern void save_data_build();
extern SaveCardFlagBits save_screen_flags_f;
extern SaveCardFlagBits save_screen_flags_f;
extern SaveCardFlagBits save_screen_flags_f;
extern s32 save_screen_flags[];
extern SaveCardFlagBits save_screen_flags_f;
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
extern s32 D_001D4B60_0039C6E0, save_screen_flags_0039C6E0, wrench_current_look_0039C6E0, clank_texture_state_0039C6E0;
extern void temp_buffer_get();
extern s32 disc_read_update();
extern s32 disc_read();
extern void copy_memory_aligned();
extern void save_data_restore();
typedef struct {
    s32 port;  s32 slot;  s32 type;  s32 free;
    s32 f10;   s32 f14;   s16 f18;   s16 f1A;   s32 f1C;
    s32 f20;   s32 f24;   s32 f28;   s32 f2C;   s32 f30;
    u8 p34[0x18]; s32 f4C; u8 p50[0x18]; s32 f68; u8 p6C[0x18]; s32 f84; u8 p88[0x18];
} MemcardPortState;
typedef struct {
    MemcardPortState c[2];
    s32 f140, f144, f148, f14C, f150, f154, f158, f15C, f160, f164, f168, f16C, f170, f174, f178, f17C, f180, f184, f188;
} MemcardUpdateState;
typedef struct { u8 p0[0x10]; s32 size; u8 p14[0xC]; u8 name[0x20]; } McDirEntry;
typedef struct { s32 type; s32 size; u8 d[0x40]; } SaveChunk;
typedef struct { u8 p0[0x48]; s32 f48; } OldSaveBonusView;
extern MemcardUpdateState memory_card_state_0039C7F0;
extern OldSaveBonusView player_bolts;
extern McDirEntry save_card_dir_entries[];
extern u8 save_card_dir_entry_name[];
extern char save_card_dir_name[], save_card_dir_pattern[], save_card_icon_sys_path[], save_card_icon_sys_name[], save_card_icon_path[], save_card_icon_name[], save_card_padding_path[];
extern char save_card_padding_name[], save_card_net_path[], save_card_net_name[], save_card_slot_path_format[];
extern u32 level_current;
extern char memcard_save_file_prefix[], memcard_save_file_extension[], save_card_delete_path_format[], rac1_save_path_us[], rac1_save_path_eu[], rac1_save_path_jp[];
extern char rac2_save_path_us[], rac2_save_path_eu[], rac2_save_path_jp[], rac2_save_path_kr[];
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
extern u8 save_global_section_table[];
extern u8 save_level_section_table[];
extern s32 savegame_block_size();
extern s32 save_section_pack();
extern u8 save_global_section_table[];
s32 save_checksum_0039EB68(void *, s32);
extern void fill_words(void *, s32, s32);
extern void copy_memory_aligned();
extern u16 save_checksum(u8 *p, u32 n);
typedef struct { u8 b[8]; } SaveHeaderTimestamp;
typedef struct { s32 f0, f4, f8, fC; SaveHeaderTimestamp f10; s32 f18; } SaveHeaderEntry;
typedef struct { u8 p0[0x30]; SaveHeaderEntry e[4]; } MemcardSaveHeaders;
extern MemcardSaveHeaders memory_card_state_0039ECC0[];
extern s32 save_checksum_ok();
typedef struct { u8 *f0; s32 f4, f8, fC; } SaveSectionEntry;
extern s32 save_restore_changed_entries;
extern s32 save_checksum_ok();
extern s32 savegame_block_size();
extern s32 func_0011A01C();
extern void copy_memory_aligned();
extern s32 autosave_request(s32, s32);
typedef struct { u8 b[8]; } AutosaveTimestamp;
typedef struct { s32 f0, f4, f8, fC; AutosaveTimestamp f10; s32 f18; } AutosaveHeaderEntry;
typedef struct { u8 p0[0x18]; s16 h18; u8 p1a[0x16]; AutosaveHeaderEntry e[4]; u8 pA0[0xA8]; s32 f148; s32 f14C; s32 f150; u8 p154[8]; s32 f15C; u8 p160[4]; s32 f164; s32 f168; u8 p16C[0x10]; s32 f17C; } AutosaveCardView;
typedef struct { s32 f0; u8 p4[0x2E]; u8 b32; } AutosaveStatsView;
extern AutosaveCardView memory_card_state_0039F008;
extern AutosaveStatsView player_bolts_0039F008;
extern s32 level_change_source_level;
extern u32 level_current;
extern s32 D_001D5528;
extern s32 save_screen_flags_0039F008;
extern AutosaveTimestamp memcard_save_clock;
extern u8 map_record_buffers[];
extern u8 level_visited[8];
extern u8 save_global_image[];
extern u8 save_level_image[];
extern u8 save_global_section_table[];
extern u8 save_level_section_table[];
extern void copy_level_object_positions();
extern s32 D_001D4B60[];
extern s32 wrench_current_look[];
extern s32 clank_texture_state[];
extern u8 D_0016C580[];
extern u8 mission_changed_flag;
extern u8 mission_changed_flag;
extern u8 mission_changed_flag;
typedef struct { u8 pad[0x410]; s32 f410; } MissionSelectedLevel;
extern MissionSelectedLevel map_screen_state;
typedef struct { s16 f0; u8 p0[0x16]; u16 f18; u8 p1[0x12]; s16 f2c; u8 p2[2]; } MissionPriorityView;
extern MissionPriorityView *level_mission_tables_0039F3B8[];
extern u8 objective_log_open_category1[];
extern u8 objective_log_open_other[];
extern u8 D_143CB0_0039F3B8[];
extern s32 objective_list_insert(u8 *, s32, s32);
extern s32 objective_list_remove(u8 *, s32, s32);

/* localdecomp:start func_0039F4A8 */
extern s32 level_mission_tables[];
extern s32 mission_table_current;
/* Makes the level's mission table the current one (`mission_table_current`). Returns 1 on success, or 0 if
   the level is out of range or has no table. */
s32 objective_table_select(u32 level) {
    s32 result = 0;
    if (level < 0x3C) {
        s32 table = level_mission_tables[level];
        if (table != 0) {
            mission_table_current = table;
            result = 1;
        }
    }
    return result;
}
/* localdecomp:end func_0039F4A8 */

/* localdecomp:start func_0039F4E8 */
typedef struct { u8 p0[0x8]; s16 h8; s16 hA; s32 fC; s16 h10; u8 p1[2]; s32 f14; u16 f18; u8 p2[0xA]; s32 (*f24)(s32); s32 f28; s16 f2c; s16 f2e; } ObjectiveEntry;
extern ObjectiveEntry *level_mission_tables_0039F4E8[];
extern ObjectiveEntry *mission_table_current_0039F4E8;
extern s32 mission_open_count;
extern u8 level_visited[8];
extern s32 objective_condition_met(s32, s32, s32);
extern void objectives_set_changed();
/* Returns 1 for a null entry or one whose halfword at +8 is 0, which ends a mission table. */
static __inline__ u8 isEnd_39A170(ObjectiveEntry *mission) {
    s32 is_end = 1;
    if (mission != 0 && mission->h8 != 0) is_end = 0;
    return is_end;
}
/* Updates the state of each of the level's missions from its two conditions (0 hidden, 1 open, 2
   completed), runs their callbacks, and returns true when no listed mission is left open.
   Returns 0 if the level has no mission table. */
s32 objective_level_update(u32 level) {
    ObjectiveEntry *mission, *entry, *open_entry;
    s32 index;
    s32 result;
    if (level >= 0x3C) return 0;
    if (level_mission_tables_0039F4E8[level] == 0) return 0;
    objective_table_select(level);
    if (mission_table_current_0039F4E8 == 0) return 0;
    for (index = 0; isEnd_39A170(mission = &level_mission_tables_0039F4E8[level][index]) == 0; index++) {
        /* Flag 4: the mission stays hidden until the level's flag in `level_visited` is set. */
        if ((mission->f18 & 4) && level_visited[level] == 0) {
            mission->f2c = 0;
            continue;
        }
        if (objective_condition_met(level, mission->hA, mission->fC) == 0) {
            if (mission->f2c != 0) objectives_set_changed();
            mission->f2c = 0;
            continue;
        }
        if (objective_condition_met(level, mission->h10, mission->f14) == 0) {
            if (mission->f2c != 1) {
                mission->f2c = 1;
                objective_log_update(level, index);
                objectives_set_changed();
            }
            continue;
        }
        if (mission->f2c != 2) {
            objectives_set_changed();
            mission->f2c = 2;
            objective_log_update(level, index);
        }
    }
    for (index = 0; isEnd_39A170(entry = &mission_table_current_0039F4E8[index]) == 0; index++) {
        if (entry->f24 != 0) {
            result = entry->f24(entry->f28);
            mission_table_current_0039F4E8[index].f2e = result;
        }
    }
    mission_open_count = 0;
    for (open_entry = mission_table_current_0039F4E8; isEnd_39A170(open_entry) == 0; open_entry++) {
        if (open_entry->f2c == 1 && !(open_entry->f18 & 2)) mission_open_count++;
    }
    return *(volatile s32 *)&mission_open_count == 0;
}
/* localdecomp:end func_0039F4E8 */
