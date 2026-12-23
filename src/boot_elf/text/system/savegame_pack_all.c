#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/savegame_pack_all.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void memcard_library_init(void);
extern void save_data_build();
extern s32 save_checksum_ok();
extern void memcard_read_slot_summary();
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
extern s32 boot_sce_cd_read_clock();
extern void sce_scf_get_local_time_from_rtc();
extern void map_mask_store();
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
typedef struct {
    s32 port;  s32 slot;  s32 type;  s32 free;
    s32 f10;   s32 f14;   s16 f18;   s16 f1A;   s32 f1C;
    s32 f20;   s32 f24;   s32 f28;   s32 f2C;   s32 f30;
    u8 p34[0x18]; s32 f4C; u8 p50[0x18]; s32 f68; u8 p6C[0x18]; s32 f84; u8 p88[0x18];
} MemcardSlot;
typedef struct {
    MemcardSlot c[2];
    s32 f140, f144, f148, f14C, f150, f154, f158, f15C, f160, f164, f168, f16C, f170, f174, f178, f17C, f180, f184, f188;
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

/* localdecomp:start func_0039E9C0 */
extern u8 save_global_section_table[];
extern u8 save_level_section_table[];
extern s32 savegame_block_size();
extern s32 save_section_pack();
/* Packs the whole game state into the save image at save_data: the sizes of the global and
   per-level blocks, then the global block and the 37 level blocks. */
void save_data_build(u8 *save_data) {
    s32 level;
    *(s32 *)save_data = savegame_block_size(save_global_section_table);
    *(s32 *)(save_data + 4) = savegame_block_size(save_level_section_table);
    save_data += 8;
    save_data += save_section_pack(save_data, 0, save_global_section_table);
    for (level = 0; level < 0x25; level++) {
        save_data += save_section_pack(save_data, level, save_level_section_table);
    }
}
/* localdecomp:end func_0039E9C0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0039EA68);

/* localdecomp:start func_0039EA88 */
/* Returns the size in bytes of the save block described by a table of 4-word records (address
   first, length second): an 8-byte header, each record's 8-byte tag and data rounded up to 4
   bytes, and an 8-byte end marker. */
s32 savegame_block_size(s32 *table) {
    s32 size = 8;
    if (table[0] != 0) {
        do {
            size += 8;
            size += table[1];
            table += 4;
            size = (size + 3) & ~3;
        } while (table[0] != 0);
    }
    return size + 8;
}
/* localdecomp:end func_0039EA88 */

/* localdecomp:start func_0039EAC0 */
extern u8 save_global_section_table[];
/* Returns the 16-bit checksum of length bytes at data (CRC-style, polynomial 0x1F45), or 0 when
   length is larger than the global save block. */
u16 save_checksum(u8 *data, u32 length) {
    u8 *end;
    s32 crc;
    s32 bit;
    if ((u32)savegame_block_size((s32 *)save_global_section_table) < length) return 0;
    end = data + length;
    crc = 0xEDB88320;
    for (; data < end; data++) {
        crc ^= *data << 8;
        for (bit = 7; bit >= 0; bit--) {
            if (crc & 0x8000) crc = (crc << 1) ^ 0x1F45;
            else crc = crc << 1;
        }
    }
    return crc;
}
/* localdecomp:end func_0039EAC0 */

/* localdecomp:start func_0039EB68 */
s32 save_checksum_0039EB68(void *, s32);

/* Returns 1 if the save block's stored checksum is nonzero and matches its contents, 0
   otherwise. The block starts with the payload length and the checksum. */
s32 save_checksum_ok(s32 *block) {
    s32 valid = 0;
    s32 stored_checksum = block[1];
    s32 length = block[0];

    if (stored_checksum != 0) {
        valid = save_checksum_0039EB68(block + 2, length) == stored_checksum;
    }
    return valid;
}
/* localdecomp:end func_0039EB68 */

/* localdecomp:start func_0039EBA8 */
extern void fill_words(void *, s32, s32);
extern void copy_memory_aligned();
extern u16 save_checksum(u8 *p, u32 n);
/* Writes the save block for one index (the level, or 0 for the global block) of the table's
   records to dst, with its length and checksum, and returns the total size. Records with id
   0x1770 are written as zeros. */
s32 save_section_pack(u8 *dst, s32 index, s32 *table) {
    s32 size = 0;
    u8 *out = dst + 8;
    s32 *record;
    s32 src, base, offset;
    if (table[0] != 0) {
        record = table;
        do {
            size += 8;
            offset = index * record[1];
            base = record[0];
            src = base + offset;
            *(s32 *)out = record[2];
            *(s32 *)(out + 4) = record[1];
            out += 8;
            if (record[2] == 0x1770) {
                fill_words(out, 0, record[1]);
            } else {
                copy_memory_aligned(out, src, record[1]);
            }
            out += record[1];
            size += record[1];
            record += 4;
            out = (u8 *)((s32)out + 3 & ~3);
            size = (size + 3) & ~3;
        } while (record[0] != 0);
    }
    size += 8;
    *(s32 *)(out + 4) = 0;
    *(s32 *)out = -1;
    *(s32 *)(dst + 4) = save_checksum(dst + 8, size);
    *(s32 *)dst = size;
    return size + 8;
}
/* localdecomp:end func_0039EBA8 */

/* localdecomp:start func_0039ECC0 */
typedef struct { u8 b[8]; } SaveHeaderTimestamp;
typedef struct { s32 f0, f4, f8, fC; SaveHeaderTimestamp f10; s32 f18; } SaveFileSummary;
typedef struct { u8 p0[0x30]; SaveFileSummary e[4]; } MemcardSaveSummaries;
extern MemcardSaveSummaries memory_card_state_0039ECC0[];
extern s32 save_checksum_ok();
/* Fills the summary of one save file on one card from its save block, taking fixed offsets for
   the level, a few other values and an 8-byte field (probably the save time), and flags it when
   the checksum is wrong. */
void memcard_read_slot_summary(u8 *block, s32 card, s32 save_file) {
    s32 corrupt = save_checksum_ok(block) == 0;
    block += 0x10;
    memory_card_state_0039ECC0[card].e[save_file].f18 = corrupt;
    memory_card_state_0039ECC0[card].e[save_file].f0 = *(s32 *)block;
    block += 0xC;
    memory_card_state_0039ECC0[card].e[save_file].f4 = *(s32 *)block;
    memory_card_state_0039ECC0[card].e[save_file].f8 = block[0x32];
    block += 0x88;
    memory_card_state_0039ECC0[card].e[save_file].fC = *(s32 *)block;
    *(SaveHeaderTimestamp *)((u8 *)memory_card_state_0039ECC0 + 0x40 + save_file * 0x1C + card * 0xA0) = *(SaveHeaderTimestamp *)(block + 0xC);
}
/* localdecomp:end func_0039ECC0 */
