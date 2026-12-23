#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005DC180 (src/levels/shared/L39_005DBF90.c): 25 -> 30 */
extern u8 D_001D8194_sda;
extern s32 gui_element_set_flags(s32, s32, s32);
extern u8 D_001D8194_sda;
extern s32 gui_element_set_flags(s32, s32, s32);

/* localdecomp:start func_L39_005D9BD8 */
typedef struct S_005DC180 {
    u8 pad[0x18F];
    s8 f18F;
} S_005DC180;
__asm__(".extern D_L39_002412A0, 16");
__asm__(".extern D_001D8194_sda, 1");
__asm__(".extern D_L39_0024C4F8, 16");
__asm__(".extern D_L39_0024C500_005D9BD8, 16");
extern u8 D_001D8194_sda;
extern u8 mp_map_choosing_us[8];
extern s32 D_L39_0024C500_005D9BD8[2];
extern s32 *mp_local_player_count_us;
extern S_005DC180 *D_001D5F30_sda_005D9BD8;
extern s32 gui_element_set_flags(s32, s32, s32);

/* When a global enable byte is set, stores a1 in slot a0 of a flag table (starting a 30 frame timer
 * on a rise) and, if the first-player global is 1, shows or hides two menu elements (0x50024,
 * 0x50023) through `gui_element_set_flags`. */
void mp_map_set_choosing(s32 a0, s32 a1)
{
    if (D_001D8194_sda != 0) {
        if (a1 != 0 && mp_map_choosing_us[a0] == 0) {
            D_L39_0024C500_005D9BD8[a0] = 0x1E;
        }
        mp_map_choosing_us[a0] = a1;
        if (*mp_local_player_count_us == 1) {
            if (a1 != 0 && D_001D5F30_sda_005D9BD8->f18F != 0) {
                gui_element_set_flags(0x50024, 1, 1);
            } else {
                gui_element_set_flags(0x50024, 1, 0);
            }
            gui_element_set_flags(0x50023, 1, 0);
        }
    }
}
/* localdecomp:end func_L39_005D9BD8 */
