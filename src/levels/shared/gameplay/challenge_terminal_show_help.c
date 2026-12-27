#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_003B2DE8 */
extern s32 level_current;
extern u8 D_00142738[];
extern u8 camera_setting[];
extern s32 play_time_ticks;
extern u32 help_last_shown_time[];
extern u32 help_slot_127_levels[];
extern u32 help_slot_129_levels[];
extern s32 area_deaths[][16];
__asm__(".extern D_001D545C, 16");
__asm__(".extern D_001D4C38, 16");
extern s32 hero_camera_allowed(void);
extern s32 mission_controller_area_get(void);
extern void help_show(s32, s32);

/* On levels 4 and 12, shows a one-time help message when the terminal qualifies, enough play
   time has passed and the hero camera check returns 0. */
void challenge_terminal_show_help(struct Moby *moby, s32 *terminal_vars) {
    if (level_current == 4) {
        if (*terminal_vars == 100 && !D_00142738[0] && !camera_setting[0] && (play_time_ticks * 5 + 2) / 6 - help_last_shown_time[0] > 180000u &&
            !hero_camera_allowed() && !(help_slot_127_levels[0] & (1 << level_current))) {
            help_show(0xCD6, 0x7F);
        }
    } else if (level_current == 12) {
        s32 area = mission_controller_area_get();
        if (area_deaths[level_current][area] == 3 && !camera_setting[0] && (play_time_ticks * 5 + 2) / 6 - help_last_shown_time[0] > 60000u &&
            !hero_camera_allowed() && !(help_slot_129_levels[0] & (1 << level_current))) {
            help_show(0xCD8, 0x81);
        }
    }
}
/* localdecomp:end func_L01_003B2DE8 */
