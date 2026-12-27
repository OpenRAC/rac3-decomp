#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/memcard_build_save_paths.h"
#include "structs/hero.h"
#include "structs/boot_elf_records.h"
#include "structs/globals_save.h"
#include "structs/weapon.h"
#include "structs/save_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 39A9A8.c's earlier functions (tools/port_from_us.py) */
extern union { s32 i; SaveScreenSearchFlagBits b; } D_001D4CEC_0039B708;
extern struct MemoryCardState memory_card_state[];
#define P D_142430_0039BEB8[0]
extern union { s32 i; SaveCardAnswerBits b; } D_001D4CEC_0039BF40;

/* localdecomp:start func_0039C458 */
extern char save_card_exe_path[];
extern char save_card_dir_name[], save_card_dir_pattern[], save_card_icon_sys_path[], save_card_icon_path[], save_card_padding_path[];
extern char save_card_net_path[], save_card_slot_path_format[];
extern void str_copy_n(char *, void *, s32);
/* Builds the memory card paths for this disc from the boot path at boot_info+8: the save
   directory name takes its region letter and product number from the executable's file name, and
   is then copied to the front of each file path inside it. */
void save_card_build_names(u8 *boot_info) {
    s32 i;
    u8 region_char;

    str_copy_n(save_card_exe_path, boot_info + 8, 0x15);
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
    str_copy_n(save_card_dir_pattern, save_card_dir_name, 0xD);
    str_copy_n(save_card_icon_sys_path, save_card_dir_name, 0xD);
    str_copy_n(save_card_icon_path, save_card_dir_name, 0xD);
    str_copy_n(save_card_padding_path, save_card_dir_name, 0xD);
    str_copy_n(save_card_padding_path + 0x14, save_card_dir_name, 0xD);
    str_copy_n(save_card_net_path, save_card_dir_name, 0xD);
    str_copy_n(save_card_slot_path_format, save_card_dir_name, 0xD);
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
void save_data_restore(struct SaveRecord *save_data) {
    s32 global_size, level_size, stored_global_size, level;
    struct SaveRecord *block_end;
    global_size = savegame_block_size(save_global_section_table);
    level_size = savegame_block_size(save_level_section_table);
    stored_global_size = *(s32 *)save_data;
    if (stored_global_size == global_size) {
        if (save_data->copy_size == level_size) {
            save_data = (struct SaveRecord *)(save_data->unk_08);
            block_end = (struct SaveRecord *)((u8 *)save_data + stored_global_size);
            save_block_unpack(save_data, block_end, 0, save_global_section_table);
            save_data = block_end;
            for (level = 0; level < 0x25; level++) {
                save_block_unpack(save_data, (u8 *)save_data + level_size, level, save_level_section_table);
                save_data = (struct SaveRecord *)((u8 *)save_data + level_size);
            }
            hero_gear_invalidate();
        }
    }
}
/* localdecomp:end func_0039C600 */
