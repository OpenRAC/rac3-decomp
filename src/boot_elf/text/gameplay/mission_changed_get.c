#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/gameplay/mission_changed_get.h"
#include "structs/hero.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_save.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"
#include "structs/save_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 objectives_refresh_all();
/* --- end of declarations from other files --- */

/* declarations of 39A9A8.c's earlier functions (tools/port_from_us.py) */
extern union { s32 i; SaveScreenSearchFlagBits b; } D_001D4CEC_0039B708;
extern struct MemoryCardState memory_card_state[];
#define P D_142430_0039BEB8[0]
extern union { s32 i; SaveCardAnswerBits b; } D_001D4CEC_0039BF40;
extern char save_card_dir_name[], save_card_dir_pattern[], save_card_icon_sys_path[], save_card_icon_path[], save_card_padding_path[];
extern char save_card_net_path[], save_card_slot_path_format[];
extern s32 D_001D4B60_0039C6E0, save_screen_flags_0039C6E0, wrench_current_look, clank_texture_state;
extern char save_card_dir_name[], save_card_dir_pattern[], save_card_icon_sys_path[], save_card_icon_sys_name[], save_card_icon_path[], save_card_icon_name[], save_card_padding_path[];
extern char save_card_padding_name[], save_card_net_path[], save_card_net_name[], save_card_slot_path_format[];
extern char memcard_save_file_prefix[], memcard_save_file_extension[], save_card_delete_path_format[], rac1_save_path_us[], rac1_save_path_eu[], rac1_save_path_jp[];
extern char rac2_save_path_us[], rac2_save_path_eu[], rac2_save_path_jp[], rac2_save_path_kr[];
extern u8 save_global_image[], save_global_image_chunks[], save_level_image[];
s32 save_checksum(void *, s32);

/* localdecomp:start func_0039F2E8 */
extern u8 mission_changed_flag;
/* Returns the flag that records whether a mission state changed (`mission_changed_flag`). */
u8 objectives_changed(void) { return mission_changed_flag; }
/* localdecomp:end func_0039F2E8 */

/* localdecomp:start func_0039F2F0 */
/* Clears the mission-changed flag. */
void objectives_clear_changed(void) {
    mission_changed_flag = 0;
}
/* localdecomp:end func_0039F2F0 */

/* localdecomp:start func_0039F2F8 */
/* Sets the mission-changed flag. */
void objectives_set_changed(void) {
    mission_changed_flag = 1;
}
/* localdecomp:end func_0039F2F8 */

/* localdecomp:start func_0039F308 */
extern struct MapScreenState map_screen_state;
extern s32 objective_level_update();
extern s32 objective_table_select();
/* Updates the mission states of every level (the one selected at `map_screen_state` +0x410 first),
   making up to six passes while anything keeps changing. Leaves that level's mission table
   selected and returns the result of its last update. Probably mission objectives. */
s32 objectives_refresh_all(void) {
    s32 passes_left = 5;
    s32 next_passes_left;
    s32 level;
    s32 result;
    for (;;) {
        next_passes_left = passes_left - 1;
        objectives_clear_changed();
        result = objective_level_update(map_screen_state.unk_410);
        for (level = 0; level < 60; level++) {
            if (level != map_screen_state.unk_410) objective_level_update(level);
        }
        passes_left = next_passes_left;
        if (passes_left < 0) break;
        if (objectives_changed() == 0) break;
    }
    objective_table_select(map_screen_state.unk_410);
    return result;
}
/* localdecomp:end func_0039F308 */

/* localdecomp:start func_0039F3B8 */
extern struct LevelMissionTables *level_mission_tables[];
extern u8 objective_log_open_category1[];
extern u8 objective_log_open_other[];
extern u8 D_143CB0_0039F3B8[];
extern s32 objective_list_insert(u8 *, s32, s32);
extern s32 objective_list_remove(u8 *, s32, s32);
/* Moves one mission of a level between the lists according to its state, unless flag 2 keeps it
   unlisted: state 1 adds it to one of two open lists (chosen by the high byte of its first
   halfword), state 2 removes it from there and adds it to the completed list. */
void objective_log_update(s32 level, s32 index) {
    struct LevelMissionTables *mission = &level_mission_tables[level][index];
    if (!(mission->flags & 2)) {
        if (mission->state == 1) {
            objective_list_insert(((mission->order_and_category & 0xFF00) >> 8) == 1 ? objective_log_open_category1 : objective_log_open_other, level, index);
        } else if (mission->state == 2) {
            objective_list_remove(((mission->order_and_category & 0xFF00) >> 8) == 1 ? objective_log_open_category1 : objective_log_open_other, level, index);
            objective_list_insert(D_143CB0_0039F3B8, level, index);
        }
    }
}
/* localdecomp:end func_0039F3B8 */
