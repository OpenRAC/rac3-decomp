#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/disc_read_menu_mp.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L39_005C2A40 */
/* from rac2-decomp's func_002B7C10 */
__asm__(".extern D_L39_002410E4, 16");
__asm__(".extern D_L39_00240428, 16");
extern struct MpMenuDiscModeTemplate mp_menu_disc_mode_template __attribute__((section(".data")));
extern u8 disc_read_mode_mp;
extern s32 level_read_polls_mp;
extern s32 level_read_retry_mp __attribute__((section(".sdata")));
extern s32 sound_before_pump_stub(void);
extern s32 sound_pump(void);
extern s32 sound_disc_read(s32, s32, s32, u8 *);

/* Reads sectors from disc with the menu's read mode (spindle byte from `disc_read_mode_mp`) and
   clears the retry counters. Always returns 1. */
s32 disc_read_menu_mp(s32 buffer, s32 lba, s32 sectors) {
    struct MpMenuDiscModeTemplate read_mode;
    read_mode = mp_menu_disc_mode_template;
    read_mode.unk_01 = disc_read_mode_mp;
    level_read_polls_mp = 0;
    level_read_retry_mp = 0;
    sound_disc_read(lba, sectors, buffer, read_mode.mode);
    sound_before_pump_stub();
    sound_pump();
    return 1;
}
/* localdecomp:end func_L39_005C2A40 */
