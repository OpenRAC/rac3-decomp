#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/map_calibration_for_level.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_save.h"
#include "structs/globals_ui.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"
#include "structs/save_types.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void copy_level_object_positions();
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
extern u32 level_current;
extern char memcard_save_file_prefix[], memcard_save_file_extension[], save_card_delete_path_format[], rac1_save_path_us[], rac1_save_path_eu[], rac1_save_path_jp[];
extern char rac2_save_path_us[], rac2_save_path_eu[], rac2_save_path_jp[], rac2_save_path_kr[];
extern u8 save_global_image[], save_global_image_chunks[], save_level_image[];
s32 save_checksum(void *, s32);

/* localdecomp:start func_003A0180 */
__asm__(".extern D_001D68E0, 8");
__asm__(".extern D_001D6900, 8");
__asm__(".extern D_001D6920, 8");
__asm__(".extern D_001D6960, 8");
__asm__(".extern D_001D69A0, 8");
__asm__(".extern D_001D69E0, 8");
__asm__(".extern D_001D6A20, 8");
__asm__(".extern D_001D6A40, 8");
__asm__(".extern D_001D6A60, 8");
extern u8 D_001D68E0[8];
extern u8 D_001D6900[8];
extern u8 D_001D6920[8];
extern u8 D_001D6960[8];
extern u8 D_001D6980[8];
extern u8 D_001D69A0[8];
extern u8 D_001D69C0[8];
extern u8 D_001D69E0[8];
extern u8 D_001D6A00[8];
extern u8 D_001D6A20[8];
extern u8 D_001D6A40[8];
extern u8 D_001D6A60[8];
extern MapCalibration level_map_calibrations[];
extern MapCalibration D_00334398;
extern MapCalibration D_00334378;
extern MapCalibration D_00334358;
extern MapCalibration D_00333CD8;
extern MapCalibration D_00333E18;
extern MapCalibration D_00333E58;
extern MapCalibration D_00333E98;
extern s32 map_sub_area_current[];
extern f32 hero_position[];
extern struct Hero hero;
extern u8 hero_body_kind[];
/* Returns the 32-byte map calibration record (probably two world points and their two positions
   on the map) for a level. sub selects a sub-area, -1 meaning the current one; some levels pick
   a different record by sub-area or by where the hero is. */
MapCalibration *map_calibration_for_level(s32 level, s32 sub_area) {
    s32 sub_index;
    f32 x, y;
    if (sub_area == -1) sub_index = map_sub_area_current[0] - 1; else sub_index = sub_area;
    if (sub_area == -1) sub_area = map_sub_area_current[0];
    switch (level) {
    case 1:
        if (hero_position[0] <= 300.0f) return (MapCalibration *)D_001D68E0;
        return &level_map_calibrations[level];
    case 2:
        x = hero.pos.x;
        if (116.91f <= x) {
            y = hero.pos.y;
            if (y <= 331.38f && x <= 276.94f && 155.16f <= y) return (MapCalibration *)D_001D6900;
        }
        return &level_map_calibrations[level];
    case 3:
        x = hero_position[0];
        if (452.0f < x) return &D_00334398;
        if (261.0f < x) return &D_00334378;
        return &D_00334358;
    case 4:
        if (sub_area > 0) return (MapCalibration *)D_001D6920 + sub_index;
        break;
    case 7:
        if (hero.pos.z < 130.0f) return (MapCalibration *)D_001D6980;
        if (600.0f < hero.pos.y) return (MapCalibration *)D_001D6960;
        return &level_map_calibrations[level];
    case 9:
        if (sub_area == 2) return (MapCalibration *)D_001D69A0;
        if (sub_area == 1) return (MapCalibration *)D_001D69C0;
        return &D_00333CD8;
    case 10:
        if (sub_area > 0) return (MapCalibration *)D_001D6A00;
        return (MapCalibration *)D_001D69E0;
    case 19:
        if (sub_area > 0) return (MapCalibration *)D_001D6A20;
        return &D_00333E18;
    case 21:
        if (525.0f < hero_position[0]) return (MapCalibration *)D_001D6A40;
        return &D_00333E58;
    case 23:
        if (hero_body_kind[0] == 2) return (MapCalibration *)D_001D6A60;
        return &D_00333E98;
    case 5: case 6: case 8: case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 20: case 22:
        break;
    }
    return &level_map_calibrations[level];
}
/* localdecomp:end func_003A0180 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003A0460);

/* localdecomp:start func_003A0470 */
extern s32 map_marker_level_ranges[];
extern struct Moby *map_marker_mobys[];
extern Vec4f map_saved_icon_positions[];
/* On levels below 0x13, copies the positions of the current level's listed objects into the
   `map_saved_icon_positions` table. Each level owns a range of `map_marker_mobys` given by `map_marker_level_ranges`; empty entries are
   skipped. */
void copy_level_object_positions(void) {
    s32 i;
    if (level_current < 0x13) {
        for (i = map_marker_level_ranges[level_current]; i < map_marker_level_ranges[level_current + 1]; i++) {
            struct Moby *moby = map_marker_mobys[i];
            if (moby) {
                map_saved_icon_positions[i].x = moby->position.x;
                map_saved_icon_positions[i].y = moby->position.y;
                map_saved_icon_positions[i].z = moby->rotation.z;
            }
        }
    }
}
/* localdecomp:end func_003A0470 */
