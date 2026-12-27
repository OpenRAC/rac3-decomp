#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L39_005C09F8 */
/* from rac2-decomp's func_002B7C10 */
__asm__(".extern D_L39_00241264, 16");
__asm__(".extern D_L39_002405A8, 16");
extern struct MpMenuDiscModeTemplate mp_menu_disc_mode_template_us __attribute__((section(".data")));
extern u8 disc_read_mode_mp_us;
extern s32 level_read_polls_mp_us;
extern s32 D_001D4D1C_sda_005C09F8 __attribute__((section(".sdata")));
extern s32 sound_before_pump_stub_us(void);
extern s32 sound_pump_us(void);
extern s32 sound_disc_read_us(s32, s32, s32, u8 *);

/* Sets up a CD read: builds a 4-byte mode from two globals, clears two globals, calls `sound_disc_read_us`
 * with the arguments, then `sound_before_pump_stub_us` and `sound_pump_us`, and returns 1. */
s32 disc_read_menu_mp_us(s32 a0, s32 a1, s32 a2) {
    struct MpMenuDiscModeTemplate mode;
    mode = mp_menu_disc_mode_template_us;
    mode.unk_01 = disc_read_mode_mp_us;
    level_read_polls_mp_us = 0;
    D_001D4D1C_sda_005C09F8 = 0;
    sound_disc_read_us(a1, a2, a0, mode.mode);
    sound_before_pump_stub_us();
    sound_pump_us();
    return 1;
}
/* localdecomp:end func_L39_005C09F8 */
