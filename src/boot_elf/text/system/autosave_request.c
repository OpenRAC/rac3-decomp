#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/autosave_request.h"
#include "structs/hero.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_save.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"
#include "structs/save_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 39A9A8.c's earlier functions (tools/port_from_us.py) */
typedef struct {
    /* 0x000 */ u8 pad0[0x16C];
    /* 0x16C */ s32 unk_16C;
    /* 0x170 */ u8 pad170[0xC];
    /* 0x17C */ s32 unk_17C;
} SaveCardAfterLoadView;
typedef struct { u32 unk_00:11; u32 f11:1; u32 rest:20; } SaveCardCheckSaveBits;
extern union { s32 i; SaveCardCheckSaveBits b; } D_001D4CEC_0039B708;
extern struct MemoryCardState memory_card_state_0039BEB8[];
#define P D_142430_0039BEB8[0]
extern union { s32 i; SaveCardAnswerBits b; } D_001D4CEC_0039BF40;
extern s32 boot_sce_cd_read_clock();
extern void sce_scf_get_local_time_from_rtc();
extern void map_mask_store();
extern char save_card_dir_name[], save_card_dir_pattern[], save_card_icon_sys_path[], save_card_icon_path[], save_card_padding_path[];
extern char save_card_net_path[], save_card_slot_path_format[];
extern u8 save_global_section_table[];
extern u8 save_level_section_table[];
extern s32 D_001D4B60_0039C6E0, save_screen_flags_0039C6E0, wrench_current_look, clank_texture_state;
extern char save_card_dir_name[], save_card_dir_pattern[], save_card_icon_sys_path[], save_card_icon_sys_name[], save_card_icon_path[], save_card_icon_name[], save_card_padding_path[];
extern char save_card_padding_name[], save_card_net_path[], save_card_net_name[], save_card_slot_path_format[];
extern u32 level_current;
extern char memcard_save_file_prefix[], memcard_save_file_extension[], save_card_delete_path_format[], rac1_save_path_us[], rac1_save_path_eu[], rac1_save_path_jp[];
extern char rac2_save_path_us[], rac2_save_path_eu[], rac2_save_path_jp[], rac2_save_path_kr[];
extern u8 save_global_image[], save_global_image_chunks[], save_level_image[];
extern s32 save_section_pack();
s32 save_checksum(void *, s32);

/* localdecomp:start func_0039F008 */
extern s32 autosave_request(s32, s32);
extern struct MemoryCardState memory_card_state_0039F008;
extern struct PlayerBolts player_bolts;
extern s32 level_change_source_level;
extern s32 D_001D5528;
extern s32 save_screen_flags_0039F008;
extern ChallengeClockStamp memcard_save_clock;
extern u8 map_record_buffers[];
extern u8 level_visited[8];
extern u8 save_global_image[];
extern u8 save_level_image[];
extern void copy_level_object_positions();

typedef struct {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ s64 unk_40;
} AutosaveRequestMemoryCardState;

/*
 * Queues an autosave to the memory card. A nonzero enable turns the pending flag on, and nothing
 * is saved while it is clear. A non-negative level is recorded in the save in place of the current
 * one. Does nothing and returns 0 in levels 0x1E to 0x24 and for a few special level arguments;
 * with no usable card it returns whether enable is 0; otherwise it returns whether operation 0xF
 * (the autosave) is now queued.
 */
s32 autosave_request(s32 enable, s32 level) {
    u8 *level_flag;
    s32 saved_level_flag;
    if ((u32)(level_change_source_level - 0x1E) < 7) return 0;
    if (level == 0x18) return 0;
    if ((u32)(level - 0x1F) < 5) level = 3;
    if (level_current == 0x1E) return 0;
    if (level_current == 0x24) return 0;
    if (level == 0x1E) return 0;
    if (level == 0x24) return 0;
    boot_sce_cd_read_clock(&memcard_save_clock);
    sce_scf_get_local_time_from_rtc(&memcard_save_clock);
    copy_level_object_positions();
    map_mask_store(map_record_buffers + (level_current << 11));
    if (memory_card_state_0039F008.job_card2 == -1 || ((struct MemoryCardState *)((u8 *)&memory_card_state_0039F008 + memory_card_state_0039F008.job_card2 * 0xA0))->save_slot < 0) return enable == 0;
    memory_card_state_0039F008.unk_17C |= enable;
    if (memory_card_state_0039F008.unk_17C != 0) {
        if (enable == 0) save_screen_flags_0039F008 |= 0x200;
        if (memory_card_state_0039F008.state < 3 && memory_card_state_0039F008.timer < 0) {
            memory_card_state_0039F008.level_index = level_current;
            saved_level_flag = 0;
            if (level >= 0) {
                level_current = level;
                level_flag = &level_visited[level];
                saved_level_flag = *level_flag;
                if (saved_level_flag == 0) *level_flag = 1;
            }
            memory_card_state_0039F008.slots[memory_card_state_0039F008.save_slot].score = player_bolts.bolts;
            memory_card_state_0039F008.slots[memory_card_state_0039F008.save_slot].state = level_current;
            memory_card_state_0039F008.slots[memory_card_state_0039F008.save_slot].time = D_001D5528;
            *(ChallengeClockStamp *)&((AutosaveRequestMemoryCardState *)((u8 *)&memory_card_state_0039F008 + memory_card_state_0039F008.save_slot * 0x1C))->unk_40 = memcard_save_clock;
            memory_card_state_0039F008.slots[memory_card_state_0039F008.save_slot].count = player_bolts.count2;
            /* Serialize the global data, then the data of the level really being played. */
            save_section_pack(save_global_image, 0, save_global_section_table);
            save_section_pack(save_level_image, memory_card_state_0039F008.level_index, save_level_section_table);
            if (level >= 0) {
                level_visited[level_current] = saved_level_flag;
                level_current = memory_card_state_0039F008.level_index;
            }
            if (memory_card_state_0039F008.timer < 0) {
                memory_card_state_0039F008.timer = 0xF;
                memory_card_state_0039F008.job_card = memory_card_state_0039F008.job_card2;
            }
        }
    }
    return memory_card_state_0039F008.timer == 0xF;
}
/* localdecomp:end func_0039F008 */
