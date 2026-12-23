#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/autosave_request.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void map_mask_store();
/* --- end of declarations from other files --- */

/* declarations of 39E5E0.c's earlier functions */
extern u8 save_global_section_table[];
extern u8 save_level_section_table[];
extern s32 save_section_pack();
extern s32 save_section_pack(u8 *dst, s32 n, s32 *e);

extern s32 autosave_request(s32, s32);
typedef struct { u8 b[8]; } AutosaveTimestamp;
typedef struct { s32 f0, f4, f8, fC; AutosaveTimestamp f10; s32 f18; } AutosaveHeaderEntry;
typedef struct { u8 p0[0x18]; s16 h18; u8 p1a[0x16]; AutosaveHeaderEntry e[4]; u8 pA0[0xA8]; s32 f148; s32 f14C; s32 f150; u8 p154[8]; s32 f15C; u8 p160[4]; s32 f164; s32 f168; u8 p16C[0x10]; s32 f17C; } AutosaveCardView;
typedef struct { s32 f0; u8 p4[0x2E]; u8 b32; } AutosaveStatsView;
extern AutosaveCardView memory_card_state;
extern AutosaveStatsView old_save_bonus_record;
extern s32 level_change_source_level;
extern u32 level_current;
extern s32 D_001D5528;
extern s32 overlay_message_flags;
extern AutosaveTimestamp rtc_clock_now;
extern u8 save_level_map_masks[];
extern u8 level_visited_flags[8];
extern u8 save_global_image[];
extern u8 save_level_image[];
extern u8 save_global_section_table[];
extern u8 save_level_section_table[];
extern void copy_level_object_positions();
/* localdecomp:start func_0039EC28 */
/* from boot_elf's func_0039F008 */
extern void boot_sce_cd_read_clock();
extern void sce_scf_get_local_time_from_rtc();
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
    if (memory_card_state.f148 == -1 || ((AutosaveCardView *)((u8 *)&memory_card_state + memory_card_state.f148 * 0xA0))->h18 < 0) return requested == 0;
    { s32 t = memory_card_state.f17C; memory_card_state.f17C = t | requested; }
    if (memory_card_state.f17C != 0) {
        if (requested == 0) overlay_message_flags |= 0x200;
        if (memory_card_state.f15C < 3 && memory_card_state.f164 < 0) {
            memory_card_state.f150 = level_current;
            previous_flag = 0;
            if (level >= 0) {
                level_current = level;
                level_flag = &level_visited_flags[level];
                previous_flag = *level_flag;
                if (previous_flag == 0) *level_flag = 1;
            }
            memory_card_state.e[memory_card_state.h18].f4 = old_save_bonus_record.f0;
            memory_card_state.e[memory_card_state.h18].f0 = level_current;
            memory_card_state.e[memory_card_state.h18].fC = D_001D5528;
            *(AutosaveTimestamp *)((u8 *)&memory_card_state + memory_card_state.h18 * 0x1C + 0x40) = rtc_clock_now;
            memory_card_state.e[memory_card_state.h18].f8 = old_save_bonus_record.b32;
            save_section_pack(save_global_image, 0, save_global_section_table);
            save_section_pack(save_level_image, memory_card_state.f150, save_level_section_table);
            if (level >= 0) {
                level_visited_flags[level_current] = previous_flag;
                level_current = memory_card_state.f150;
            }
            if (memory_card_state.f164 < 0) {
                memory_card_state.f164 = 0xF;
                memory_card_state.f168 = memory_card_state.f148;
            }
        }
    }
    return memory_card_state.f164 == 0xF;
}
/* localdecomp:end func_0039EC28 */
