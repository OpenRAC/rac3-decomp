#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/gameplay/mission_condition_met.h"
#include "structs/hero.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_save.h"
#include "structs/globals_ui.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"
#include "structs/save_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 objective_condition_met(s32, s32, s32);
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

/* localdecomp:start func_0039F728 */
extern u8 item_owned_flags[8];
extern u8 item_owned[];
extern u8 item_new[];
extern struct MapSavedIconPositions map_saved_icon_positions[];
extern u8 story_flags[];
extern u32 popup_seen_bits[];
extern u8 D_1BBB18[];
extern u8 level_visited[];
extern s32 func_00381C58_0039F728(s32, s32);
/* Tests one mission condition: kind picks what is checked (item owned, item new, a flag or bit
   in one of several save tables, or a callback) and arg is its argument. Returns nonzero when
   the condition holds; kinds 0 and 12 never do. */
s32 objective_condition_met(level, kind, arg)
    s32 level;
    s16 kind;
    s32 arg;
{
    switch (kind) {
    case 1:
        return item_owned_flags[arg] != 0;
    case 2:
        return item_owned[arg] != 0;
    case 3:
        return item_new[arg] != 0;
    case 4:
        if (arg < 0x72) return map_saved_icon_positions[arg].unk_0C != 0;
        return 0;
    case 5:
        if (arg < 0x72) return map_saved_icon_positions[arg].unk_0C >= 2;
        return 0;
    case 6:
        return story_flags[arg] != 0;
    case 7:
        /* A null callback falls through to the bit test of case 9. */
        if (arg != 0) return ((s32 (*)())arg)() != 0;
    case 9:
        return (popup_seen_bits[(u32)arg >> 2] & (1 << (arg & 0x1F))) != 0;
    case 8:
        return D_1BBB18[(arg & 0xFFFF) + (arg >> 16) * 8] != 0;
    case 10:
        return func_00381C58_0039F728(level, arg);
    case 11:
        return level_visited[arg] != 0;
    case 12:
        break;
    }
    return 0;
}
/* localdecomp:end func_0039F728 */
