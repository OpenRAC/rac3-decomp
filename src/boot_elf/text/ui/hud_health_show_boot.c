#include "common.h"
#include "names/boot_elf.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"
#include "structs/render_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void hud_health_show(s32);
/* --- end of declarations from other files --- */

/* declarations of 3E15B0.c's earlier functions (tools/port_from_us.py) */
typedef struct {
    /* 0x00 */ u8 pad[0x40];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u8 pad2[0x14];
    /* 0x58 */ s32 unk_58;
} HudHealthShowBootOverlayDialog;
extern s32 hud_health_pulse_frames;
extern s32 gui_element_set_flags_by_id(s32, s32, s32);
extern u8 hud_health_active;

/* localdecomp:start func_003E50C8 */
extern u8 hud_health_disabled;
extern s32 hud_health_screen_get(s32);
extern void hud_health_update();
/* While the health HUD's screen is up and not disabled (`hud_health_disabled`), sets its stay-on timer to
   the given number of frames, shows element 0x90000 if that is non-zero and runs one update. */
void hud_health_show(s32 frames) {
    if (hud_health_active != 0 && hud_health_disabled == 0) {
        hud_health_pulse_frames = frames;
        gui_element_set_flags_by_id(0x90000, 1, frames != 0);
        hud_health_update(hud_health_screen_get(0));
    }
}
/* localdecomp:end func_003E50C8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E5118);
