#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005A6020 */
extern unsigned char save_card_exe_path_mp[];
extern unsigned char save_card_dir_name_mp[];
extern unsigned char save_card_dir_pattern_mp[];
extern unsigned char save_card_icon_sys_path_mp[];
extern unsigned char save_card_icon_path_mp[];
extern unsigned char save_card_padding_path_mp[];
extern unsigned char save_card_net_path_mp[];
extern unsigned char save_card_slot_path_format_mp[];
void mp_strncpy(void *, void *, int);
/* Builds the memory card save folder name from the game's serial string starting at info+8,
   turning region letter 'P' into 'I', and copies it into each of the save file paths. */
void save_card_names_init(unsigned char *info) {
    int i;
    int region_letter;
    mp_strncpy(save_card_exe_path_mp, info + 8, 0x15);
    region_letter = info[0x12];
    if (region_letter == 0x45) {
        save_card_dir_name_mp[2] = region_letter;
    } else if (region_letter == 0x50) {
        save_card_dir_name_mp[2] = 0x49;
    } else if (region_letter == 0x4B) {
        save_card_dir_name_mp[2] = region_letter;
    }
    for (i = 3; i < 7; i++) save_card_dir_name_mp[i] = info[i + 0xD];
    for (i = 8; i < 11; i++) save_card_dir_name_mp[i] = info[i + 0xD];
    for (i = 11; i < 13; i++) save_card_dir_name_mp[i] = info[i + 0xE];
    mp_strncpy(save_card_dir_pattern_mp, save_card_dir_name_mp, 0xD);
    mp_strncpy(save_card_icon_sys_path_mp, save_card_dir_name_mp, 0xD);
    mp_strncpy(save_card_icon_path_mp, save_card_dir_name_mp, 0xD);
    mp_strncpy(save_card_padding_path_mp, save_card_dir_name_mp, 0xD);
    mp_strncpy(save_card_padding_path_mp + 0x14, save_card_dir_name_mp, 0xD);
    mp_strncpy(save_card_net_path_mp, save_card_dir_name_mp, 0xD);
    mp_strncpy(save_card_slot_path_format_mp, save_card_dir_name_mp, 0xD);
}
/* localdecomp:end func_L39_005A6020 */

LINKER_REMNANT("asm/levels", func_L39_005A61B0);
