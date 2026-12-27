#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/autosave_request.h"
#include "structs/globals_save.h"
#include "structs/gameplay_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void map_mask_store();
/* --- end of declarations from other files --- */

/* declarations of 39E5E0.c's earlier functions */
extern u8 save_global_section_table[];
extern u8 save_level_section_table[];
extern s32 save_section_pack();
extern s32 save_section_pack(u8 *dst, s32 n, s32 *e);

extern s32 autosave_request(s32, s32);
extern struct MemoryCardState memory_card_state;
extern struct OldSaveBonusRecord old_save_bonus_record;
extern s32 level_change_source_level;
extern u32 level_current;
extern s32 D_001D5528;
extern s32 overlay_message_flags;
extern ChallengeClockStamp rtc_clock_now;
extern u8 save_level_map_masks[];
extern u8 level_visited_flags[8];
extern u8 save_global_image[];
extern u8 save_level_image[];
extern void copy_level_object_positions();
/* localdecomp:start func_0039EC28 */
/* from boot_elf's `autosave_request` */
extern void boot_sce_cd_read_clock();
extern void sce_scf_get_local_time_from_rtc();

typedef struct {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ s64 unk_40;
} AutosaveRequestMemoryCardStateView;

/* Queues a save to the memory card if one is pending or requested: packs the game data, with
   level (when not negative) recorded as the current level. Returns 1 once the save operation is
   queued; with no usable save slot it returns whether requested is 0. */
s32 autosave_request(s32 requested, s32 level) {
    u8 *level_flag;
    s32 previous_flag;
    if ((u32)(level_change_source_level - 0x1E) < 7) return 0;
    if (level == 0x18) return 0;
    if ((u32)(level - 0x1F) < 5) level = 3;
    if (level_current == 0x1E) return 0;
    if (level_current == 0x24) return 0;
    if (level == 0x1E) return 0;
    if (level == 0x24) return 0;
    boot_sce_cd_read_clock(&rtc_clock_now);
    sce_scf_get_local_time_from_rtc(&rtc_clock_now);
    copy_level_object_positions();
    map_mask_store(save_level_map_masks + (level_current << 11));
    if (memory_card_state.job_card2 == -1 || ((struct MemoryCardState *)((u8 *)&memory_card_state + memory_card_state.job_card2 * 0xA0))->save_slot < 0) return requested == 0;
    { s32 t = memory_card_state.unk_17C; memory_card_state.unk_17C = t | requested; }
    if (memory_card_state.unk_17C != 0) {
        if (requested == 0) overlay_message_flags |= 0x200;
        if (memory_card_state.state < 3 && memory_card_state.timer < 0) {
            memory_card_state.level_index = level_current;
            previous_flag = 0;
            if (level >= 0) {
                level_current = level;
                level_flag = &level_visited_flags[level];
                previous_flag = *level_flag;
                if (previous_flag == 0) *level_flag = 1;
            }
            memory_card_state.slots[memory_card_state.save_slot].score = old_save_bonus_record.score;
            memory_card_state.slots[memory_card_state.save_slot].state = level_current;
            memory_card_state.slots[memory_card_state.save_slot].time = D_001D5528;
            *(ChallengeClockStamp *)&((AutosaveRequestMemoryCardStateView *)((u8 *)&memory_card_state + memory_card_state.save_slot * 0x1C))->unk_40 = rtc_clock_now;
            memory_card_state.slots[memory_card_state.save_slot].count = old_save_bonus_record.count;
            save_section_pack(save_global_image, 0, save_global_section_table);
            save_section_pack(save_level_image, memory_card_state.level_index, save_level_section_table);
            if (level >= 0) {
                level_visited_flags[level_current] = previous_flag;
                level_current = memory_card_state.level_index;
            }
            if (memory_card_state.timer < 0) {
                memory_card_state.timer = 0xF;
                memory_card_state.job_card = memory_card_state.job_card2;
            }
        }
    }
    return memory_card_state.timer == 0xF;
}
/* localdecomp:end func_0039EC28 */
