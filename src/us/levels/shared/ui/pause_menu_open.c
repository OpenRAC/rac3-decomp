#include "common.h"
#include "version.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/pad.h"

/*
 * NTSC-U version of `pause_menu_frame_update`. Constants changed from PAL to NTSC-U: 1500 -> 1800.
 */
extern struct Pad *hero_pad_us;
extern u8 D_L01_001D672E_0047AED8b;
extern s32 func_0039EE68(void);

/* localdecomp:start func_L01_0047AED8 */
extern void gui_sources_update(void);
extern void hud_weapon_fill_us(s32);
extern void func_L01_0047A240_0047AED8(void);
extern s32 pause_menu_idle_countdown_us;
extern u8 D_L01_001D672E_0047AED8;
extern u32 save_screen_flags_us;
__asm__(".extern D_L01_001D8250, 4");
__asm__(".extern D_L01_001D672E_0047AED8, 4");

/*
 * Per-frame menu housekeeping: button repeat, GUI and HUD updates, sound, and an idle countdown of
 * 1800 frames that any activity in the pad word restarts.
 */
void pause_menu_frame_update_us(void) {
    s32 n;

    pad_menu_repeat();
    gui_sources_update();
    hud_weapon_fill_us(0);
    func_0039EE68();
    n = hero_pad_us->held;
    if (n != 0) {
        n = 0x708;
        pause_menu_idle_countdown_us = n;
    }
    pause_menu_idle_countdown_us--;
    if (pause_menu_idle_countdown_us <= 0) {
        pause_menu_idle_countdown_us = 0;
        D_L01_001D672E_0047AED8 = 1;
    } else {
        D_L01_001D672E_0047AED8b = 0;
    }
    if (save_screen_flags_us & ASIA_OR(0x401, 1)) {
        func_L01_0047A240_0047AED8();
    }
}
/* localdecomp:end func_L01_0047AED8 */
