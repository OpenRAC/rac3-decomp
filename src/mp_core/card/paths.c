#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void mp_build_card_paths(unsigned char *);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_build_card_paths */
extern unsigned char mp_disc_identifier[];
extern unsigned char mp_card_directory[];
extern unsigned char mp_card_search_path[];
extern unsigned char mp_card_icon_info_path[];
extern unsigned char mp_card_icon_path[];
extern unsigned char mp_card_padding_path[];
extern unsigned char mp_card_settings_path[];
extern unsigned char mp_card_slot_path_format[];
void func_00120D28(void *, void *, int);
/* mp_build_card_paths: Extract the disc identifier from the boot sector and copy the resulting
   13-byte save directory prefix into each file path. */
void mp_build_card_paths(unsigned char *sector) {
    int index;
    int region;
    func_00120D28(mp_disc_identifier, sector + 8, 0x15);
    region = sector[0x12];
    if (region == 0x45) {
        mp_card_directory[2] = region;
    /* The PAL disc letter P becomes I in the card directory. */
    } else if (region == 0x50) {
        mp_card_directory[2] = 0x49;
    } else if (region == 0x4B) {
        mp_card_directory[2] = region;
    }
    for (index = 3; index < 7; index++) mp_card_directory[index] = sector[index + 0xD];
    for (index = 8; index < 11; index++) mp_card_directory[index] = sector[index + 0xD];
    for (index = 11; index < 13; index++) mp_card_directory[index] = sector[index + 0xE];
    func_00120D28(mp_card_search_path, mp_card_directory, 0xD);
    func_00120D28(mp_card_icon_info_path, mp_card_directory, 0xD);
    func_00120D28(mp_card_icon_path, mp_card_directory, 0xD);
    func_00120D28(mp_card_padding_path, mp_card_directory, 0xD);
    func_00120D28(mp_card_padding_path + 0x14, mp_card_directory, 0xD);
    func_00120D28(mp_card_settings_path, mp_card_directory, 0xD);
    func_00120D28(mp_card_slot_path_format, mp_card_directory, 0xD);
}
/* localdecomp:end mp_build_card_paths */
