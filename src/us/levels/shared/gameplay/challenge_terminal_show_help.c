#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L01_003B1618 */
extern s32 level_current_us;
extern u8 D_00142738[];
extern u8 camera_setting_us[];
extern s32 play_time_ticks_us;
extern u32 help_last_shown_time_us[];
extern u32 help_slot_127_levels_us[];
extern u32 help_slot_129_levels_us[];
extern s32 area_deaths_us[][16];
__asm__(".extern D_001D545C, 16");
__asm__(".extern D_001D4C38, 16");
extern s32 hero_camera_allowed(void);
extern s32 mission_controller_area_get(void);
extern void help_show(s32, s32);

/* On levels 4 and 12, shows a one-time help message when the terminal qualifies, enough play time
   has passed and the hero camera check returns 0. */
void challenge_terminal_show_help_us(void *unused, s32 *event) {
    if (level_current_us == 4) {
        if (*event == 100 && !D_00142738[0] && !camera_setting_us[0] && play_time_ticks_us - help_last_shown_time_us[0] > 216000u &&
            !hero_camera_allowed() && !(help_slot_127_levels_us[0] & (1 << level_current_us))) {
            help_show(0xCD6, 0x7F);
        }
    } else if (level_current_us == 12) {
        s32 n = mission_controller_area_get();
        if (area_deaths_us[level_current_us][n] == 3 && !camera_setting_us[0] && play_time_ticks_us - help_last_shown_time_us[0] > 72000u &&
            !hero_camera_allowed() && !(help_slot_129_levels_us[0] & (1 << level_current_us))) {
            help_show(0xCD8, 0x81);
        }
    }
}
/* localdecomp:end func_L01_003B1618 */
