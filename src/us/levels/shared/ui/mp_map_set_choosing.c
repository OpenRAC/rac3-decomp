#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_match.h"

/*
 * NTSC-U version of `mp_map_set_choosing` in src/levels/shared/ui/mp_map_screen_hide.c. Constants
 * changed from PAL to NTSC-U: 25 -> 30.
 */
extern u8 D_001D8194_sda;
extern s32 gui_element_set_flags(s32, s32, s32);

/* localdecomp:start func_L39_005D9BD8 */
__asm__(".extern D_L39_002412A0, 16");
__asm__(".extern D_001D8194_sda, 1");
__asm__(".extern D_L39_0024C4F8, 16");
__asm__(".extern D_L39_0024C500_005D9BD8, 16");
extern u8 mp_map_choosing_us[8];
extern s32 D_L39_0024C500_005D9BD8[2];
extern s32 *mp_local_player_count_us;
extern struct MpMatchSettings *D_001D5F30_sda_005D9BD8;

/* When a global enable byte is set, stores a1 in slot a0 of a flag table (starting a 30 frame timer
 * on a rise) and, if the first-player global is 1, shows or hides two menu elements (0x50024,
 * 0x50023) through `gui_element_set_flags`. */
void mp_map_set_choosing_us(s32 a0, s32 a1)
{
    if (D_001D8194_sda != 0) {
        if (a1 != 0 && mp_map_choosing_us[a0] == 0) {
            D_L39_0024C500_005D9BD8[a0] = 0x1E;
        }
        mp_map_choosing_us[a0] = a1;
        if (*mp_local_player_count_us == 1) {
            if (a1 != 0 && D_001D5F30_sda_005D9BD8->options.nodes != 0) {
                gui_element_set_flags(0x50024, 1, 1);
            } else {
                gui_element_set_flags(0x50024, 1, 0);
            }
            gui_element_set_flags(0x50023, 1, 0);
        }
    }
}
/* localdecomp:end func_L39_005D9BD8 */
