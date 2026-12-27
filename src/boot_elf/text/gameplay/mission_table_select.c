#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/gameplay/mission_table_select.h"
#include "structs/hero.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_save.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"
#include "structs/save_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 objective_level_update();
extern s32 objective_table_select();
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
extern u8 level_visited[8];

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
typedef struct {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 show_kind;
    /* 0x0C */ s32 show_arg;
    /* 0x10 */ s16 done_kind;
    /* 0x12 */ u8 p1[2];
    /* 0x14 */ s32 done_arg;
    /* 0x18 */ u16 flags;
    /* 0x1A */ u8 p2[0xA];
    /* 0x24 */ s32 (*unk_24)(s32);
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s16 f2c;
    /* 0x2E */ s16 f2e;
} ObjectiveEntry;
extern ObjectiveEntry *level_mission_tables_0039F4E8[];
extern ObjectiveEntry *mission_table_current_0039F4E8;
extern s32 mission_open_count;
extern s32 objective_condition_met(s32, s32, s32);
extern void objectives_set_changed();
/* Returns 1 for a null entry or one whose halfword at +8 is 0, which ends a mission table. */
static __inline__ u8 isEnd_39A170(ObjectiveEntry *mission) {
    s32 is_end = 1;
    if (mission != 0 && mission->unk_08 != 0) is_end = 0;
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
        if ((mission->flags & 4) && level_visited[level] == 0) {
            mission->f2c = 0;
            continue;
        }
        if (objective_condition_met(level, mission->show_kind, mission->show_arg) == 0) {
            if (mission->f2c != 0) objectives_set_changed();
            mission->f2c = 0;
            continue;
        }
        if (objective_condition_met(level, mission->done_kind, mission->done_arg) == 0) {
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
        if (entry->unk_24 != 0) {
            result = entry->unk_24(entry->unk_28);
            mission_table_current_0039F4E8[index].f2e = result;
        }
    }
    mission_open_count = 0;
    for (open_entry = mission_table_current_0039F4E8; isEnd_39A170(open_entry) == 0; open_entry++) {
        if (open_entry->f2c == 1 && !(open_entry->flags & 2)) mission_open_count++;
    }
    return *(volatile s32 *)&mission_open_count == 0;
}
/* localdecomp:end func_0039F4E8 */
