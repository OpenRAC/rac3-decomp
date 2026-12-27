#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/gameplay/mission_slot_empty.h"
#include "structs/hero.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_save.h"
#include "structs/globals_ui.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"
#include "structs/save_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 objective_list_insert(u8 *, s32, s32);
extern s32 objective_list_remove(u8 *, s32, s32);
/* --- end of declarations from other files --- */

/* declarations of 39A9A8.c's earlier functions (tools/port_from_us.py) */
extern union { s32 i; SaveScreenSearchFlagBits b; } D_001D4CEC_0039B708;
extern struct MemoryCardState memory_card_state[];
#define P D_142430_0039BEB8[0]
extern union { s32 i; SaveCardAnswerBits b; } D_001D4CEC_0039BF40;
extern char save_card_dir_name[], save_card_dir_pattern[], save_card_icon_sys_path[], save_card_icon_path[], save_card_padding_path[];
extern char save_card_net_path[], save_card_slot_path_format[];
extern s32 D_001D4B60_0039C6E0, save_screen_flags_0039C6E0, wrench_current_look, clank_texture_state;
extern void copy_memory_aligned();
extern char save_card_dir_name[], save_card_dir_pattern[], save_card_icon_sys_path[], save_card_icon_sys_name[], save_card_icon_path[], save_card_icon_name[], save_card_padding_path[];
extern char save_card_padding_name[], save_card_net_path[], save_card_net_name[], save_card_slot_path_format[];
extern char memcard_save_file_prefix[], memcard_save_file_extension[], save_card_delete_path_format[], rac1_save_path_us[], rac1_save_path_eu[], rac1_save_path_jp[];
extern char rac2_save_path_us[], rac2_save_path_eu[], rac2_save_path_jp[], rac2_save_path_kr[];
extern u8 save_global_image[], save_global_image_chunks[], save_level_image[];
s32 save_checksum(void *, s32);
extern struct LevelMissionTables *level_mission_tables[];
extern u8 item_owned_short[];

/* localdecomp:start func_0039F890 */
/* Returns whether a mission list slot is empty (its first byte, level plus one, is 0). */
s32 objective_slot_empty(u8 *slot) {
    return *slot == 0;
}
/* localdecomp:end func_0039F890 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0039F8A0);

/* localdecomp:start func_0039F8C8 */
extern u8 vidcomic_done_flags[];

/* For ids 0x1F to 0x23, returns bit (id - 0x1E) of the byte at `vidcomic_done_flags`; returns 0 for any
   other id. */
s32 vidcomic_level_flag(s32 id) {
    if ((u32)(id - 0x1F) < 5) {
        id -= 0x1E;
        if ((u32)id < 8) {
            return (vidcomic_done_flags[0] >> id) & 1;
        }
        return 0;
    }
    return 0;
}
/* localdecomp:end func_0039F8C8 */

/* localdecomp:start func_0039F908 */
/* Returns whether bits 1 to 4 of the byte at `vidcomic_done_flags` (ids 0x1F to 0x22) are all set. */
s32 vidcomic_first_four_done(void) {
    s32 bits = vidcomic_done_flags[0] & 0x1e;
    return bits == 0x1e;
}
/* localdecomp:end func_0039F908 */

/* localdecomp:start func_0039F920 */
extern s32 vidcomic_level_flag();
/* Calls `vidcomic_level_flag` for id 0x21 and discards the result. */
void vidcomic_issue_3_test(void) {
    vidcomic_level_flag(0x21);
}
/* localdecomp:end func_0039F920 */

/* localdecomp:start func_0039F940 */
/* Returns the `vidcomic_level_flag` flag for id 0x22. */
s32 vidcomic_issue4_flag(void) {
    return vidcomic_level_flag(0x22);
}
/* localdecomp:end func_0039F940 */

/* localdecomp:start func_0039F960 */
extern u8 vidcomic_issue_2_available;
__asm__(".extern D_001D5550_s_0039F960, 16");
extern s32 vidcomic_issue4_flag_0039F960();
/* Returns 1 if the byte at `vidcomic_issue_2_available` is nonzero and the flag for id 0x22 (`vidcomic_issue4_flag`) is
   set. */
s32 vidcomic_4_available(void) {
    s32 result = 0;
    if (vidcomic_issue_2_available != 0) result = vidcomic_issue4_flag_0039F960() != 0;
    return result;
}
/* localdecomp:end func_0039F960 */

/* localdecomp:start func_0039F998 */
/* Calls `vidcomic_level_flag` for id 0x20 and discards the result. */
void vidcomic_issue_2_test(void) {
    vidcomic_level_flag(0x20);
}
/* localdecomp:end func_0039F998 */

/* localdecomp:start func_0039F9B8 */
extern s32 listed_item_ids[2];
extern u8 item_owned[];
extern u32 D_00142C34[];
extern s32 five_listed_items_owned();
extern s32 func_00381B98(s32, s32);
/* Returns 0 unless bit 0x200000 of D_00142C34 is set. Then returns 1 if all five items listed at
   `listed_item_ids` are owned, or if func_00381B98 accepts one that is not (in this program it always
   returns 0). */
s32 listed_items_mission_met(void) {
    s32 i;
    s32 *item;
    if ((D_00142C34[0] & 0x200000) == 0) return 0;
    if (five_listed_items_owned()) return 1;
    i = 0;
    item = listed_item_ids;
    for (; i < 5; i++, item++) {
        if (func_00381B98(*item, -1) && item_owned[*item] == 0) return 1;
    }
    return 0;
}
/* localdecomp:end func_0039F9B8 */

/* localdecomp:start func_0039FA58 */
/* Returns whether all five items listed at `listed_item_ids` are owned. */
s32 five_listed_items_owned(void) {
    s32 i;
    for (i = 0; i < 5; i++) {
        if (item_owned_short[listed_item_ids[i]] == 0) return 0;
    }
    return 1;
}
/* localdecomp:end func_0039FA58 */

/* localdecomp:start func_0039FA98 */
extern u8 D_001427B2[];
 
/* Returns bit 0 of the byte at D_001427B2. */
s32 story_bit_0_test(void) {
    return D_001427B2[0] & 1;
}
/* localdecomp:end func_0039FA98 */

/* localdecomp:start func_0039FAA8 */
 
/* Returns bit 1 of the byte at D_001427B2, still in place (0 or 2). */
s32 story_bit_1_test(void) {
    return D_001427B2[0] & 2;
}
/* localdecomp:end func_0039FAA8 */

/* localdecomp:start func_0039FAB8 */
extern struct StoryFlags story_flags;
/* Returns whether the bytes of `story_flags` are both nonzero. */
s32 story_flags_25_and_33_set(void) {
    return story_flags.unk_25 != 0 && story_flags.unk_33 != 0;
}
/* localdecomp:end func_0039FAB8 */

/* localdecomp:start func_0039FAE0 */
extern s32 D_00142C4C[];
/* Returns whether bit 0x4000 of the word at D_00142C4C is set. */
s32 story_bit_14_test(void) {
    s32 bit = D_00142C4C[0] & 0x4000;
    return bit != 0;
}
/* localdecomp:end func_0039FAE0 */

/* localdecomp:start func_0039FAF8 */
extern u16 D_001A8E74[];
extern u8 D_00142CBF[];
/* Returns 1 if the halfword at D_001A8E74 is nonzero and item 0x1F is not owned (byte
   D_00142CBF). */
s32 item_1f_can_be_offered(void) {
    if (D_001A8E74[0] != 0) {
        return D_00142CBF[0] == 0;
    }
    return 0;
}
/* localdecomp:end func_0039FAF8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0039FB20);

/* localdecomp:start func_0039FB28 */
/* Searches a 96-slot mission list from the given slot for the entry (level, index). Returns its
   slot, or -1. */
s32 objective_list_find(u8 *list, s32 level, s32 index, s32 slot) {
    for (; slot < 0x60; slot++) {
        if (list[slot * 2] - 1 == level && list[slot * 2 + 1] == index) return slot;
    }
    return -1;
}
/* localdecomp:end func_0039FB28 */

/* localdecomp:start func_0039FB70 */
extern s32 objective_slot_empty(u8 *);
extern s32 objective_list_find(u8 *, s32, s32, s32);
extern void copy_memory_aligned(u8 *, u8 *, s32);
/* Inserts a level's mission into a mission list, in order of the priority in the low byte of
   each mission's first halfword, shifting later slots up by way of scratchpad. Returns 1 if
   inserted, 0 if it is already listed or no place is found. */
s32 objective_list_insert(u8 *list, s32 level, s32 index) {
    s32 slot;
    s32 offset;
    u8 *entry;
    for (slot = 0; slot < 0x5F && !(list[slot * 2] - 1 == level && list[slot * 2 + 1] == index); slot++) {
        offset = slot * 2;
        entry = list + offset;
        if (objective_slot_empty(entry) == 0) {
            if (objective_slot_empty(entry) != 0) continue;
            if ((level_mission_tables[entry[0] - 1][entry[1]].order_and_category & 0xFF) < (level_mission_tables[level][index].order_and_category & 0xFF)) continue;
        }
        if (objective_list_find(list, level, index, slot) != -1) continue;
        copy_memory_aligned((u8 *)0x70000000, entry, (0x5F - slot) * 2);
        entry[1] = index;
        entry[0] = level + 1;
        copy_memory_aligned(&list[offset + 2], (u8 *)0x70000000, (0x5F - slot) * 2);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_0039FB70 */

/* localdecomp:start func_0039FCF8 */
/* Removes a level's mission from a mission list and closes the gap. Returns 1 if it was there,
   otherwise 0. */
s32 objective_list_remove(u8 *list, s32 level, s32 index) {
    s32 slot = objective_list_find(list, level, index, 0);
    if (slot >= 0) {
        copy_memory_aligned(&list[slot * 2], &list[slot * 2 + 2], (0x5F - slot) * 2);
        list[0xBE] = 0;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_0039FCF8 */

/* localdecomp:start func_0039FD58 */
extern u8 story_flags_0039FD58[];
extern s32 objectives_refresh_all();
/* Sets bit `bit` of the byte array at `level_visited_bits`, updates all mission states and returns the
   bit's previous value. It is passed the current level, so the array is probably the visited
   levels. */
s32 game_bit_set(s32 bit) {
    s32 bit_in_byte = bit % 8;
    s32 byte_index = bit / 8;
    s32 was_set;
    if ((u32)bit_in_byte < 8) { was_set = (story_flags_0039FD58[0x40 + byte_index] >> bit_in_byte) & 1; } else { was_set = 0; }
    if ((u32)bit_in_byte < 8) { story_flags_0039FD58[0x40 + byte_index] |= 1 << bit_in_byte; }
    objectives_refresh_all();
    return was_set;
}
/* localdecomp:end func_0039FD58 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0039FDF8);
