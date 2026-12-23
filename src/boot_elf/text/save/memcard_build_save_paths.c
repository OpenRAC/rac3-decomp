#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/memcard_build_save_paths.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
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
extern s32 level_current;
extern s32 memcard_save_clock;
extern u8 map_record_buffers[];
extern s32 boot_sce_cd_read_clock();
extern void sce_scf_get_local_time_from_rtc();
extern void map_mask_store();
extern void save_data_build();
extern SaveCardFlagBits save_screen_flags_f;
extern SaveCardFlagBits save_screen_flags_f;
extern SaveCardFlagBits save_screen_flags_f;
extern s32 save_screen_flags[];
extern SaveCardFlagBits save_screen_flags_f;

/* localdecomp:start func_0039C458 */
extern char save_card_exe_path[];
extern char save_card_dir_name[], save_card_dir_pattern[], save_card_icon_sys_path[], save_card_icon_path[], save_card_padding_path[];
extern char save_card_net_path[], save_card_slot_path_format[];
extern void func_0011BB58(char *, void *, s32);
/* Builds the memory card paths for this disc from the boot path at boot_info+8: the save
   directory name takes its region letter and product number from the executable's file name, and
   is then copied to the front of each file path inside it. */
void save_card_build_names(u8 *boot_info) {
    s32 i;
    u8 region_char;

    func_0011BB58(save_card_exe_path, boot_info + 8, 0x15);
    region_char = boot_info[0x12];
    if (region_char == 'E') {
        save_card_dir_name[2] = 'E';
    } else if (region_char == 'P') {
        save_card_dir_name[2] = 'I';
    } else if (region_char == 'K') {
        save_card_dir_name[2] = 'K';
    }
    for (i = 3; i < 7; i++) save_card_dir_name[i] = boot_info[i + 0xD];
    for (i = 8; i < 11; i++) save_card_dir_name[i] = boot_info[i + 0xD];
    for (i = 11; i < 13; i++) save_card_dir_name[i] = boot_info[i + 0xE];
    func_0011BB58(save_card_dir_pattern, save_card_dir_name, 0xD);
    func_0011BB58(save_card_icon_sys_path, save_card_dir_name, 0xD);
    func_0011BB58(save_card_icon_path, save_card_dir_name, 0xD);
    func_0011BB58(save_card_padding_path, save_card_dir_name, 0xD);
    func_0011BB58(save_card_padding_path + 0x14, save_card_dir_name, 0xD);
    func_0011BB58(save_card_net_path, save_card_dir_name, 0xD);
    func_0011BB58(save_card_slot_path_format, save_card_dir_name, 0xD);
}
/* localdecomp:end func_0039C458 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0039C5E8);

/* localdecomp:start func_0039C600 */
extern u8 save_global_section_table[];
extern u8 save_level_section_table[];
extern s32 savegame_block_size();
extern s32 save_block_unpack();
extern void hero_gear_invalidate();
/* Unpacks a whole save image into the game: the global block followed by one block for each of
   the 37 levels. Does nothing unless the two block sizes in its header match the current tables. */
void save_data_restore(u8 *save_data) {
    s32 global_size, level_size, stored_global_size, level;
    u8 *block_end;
    global_size = savegame_block_size(save_global_section_table);
    level_size = savegame_block_size(save_level_section_table);
    stored_global_size = *(s32 *)save_data;
    if (stored_global_size == global_size) {
        if (*(s32 *)(save_data + 4) == level_size) {
            save_data += 8;
            block_end = save_data + stored_global_size;
            save_block_unpack(save_data, block_end, 0, save_global_section_table);
            save_data = block_end;
            for (level = 0; level < 0x25; level++) {
                save_block_unpack(save_data, save_data + level_size, level, save_level_section_table);
                save_data += level_size;
            }
            hero_gear_invalidate();
        }
    }
}
/* localdecomp:end func_0039C600 */
