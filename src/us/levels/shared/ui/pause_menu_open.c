#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_0047E738 (src/levels/shared/L01_0047DBB0.c): 1500 -> 1800 */
typedef struct {
    u8 pad0[0x1C0];
    s32 w1C0;
    s32 w1C4;
} MenuPadButtons;
extern MenuPadButtons *hero_pad_us;
extern u8 D_L01_001D672E_0047AED8b;
extern s32 func_0039EE68(void);
extern MenuPadButtons *hero_pad_us;

/* localdecomp:start func_L01_0047AED8 */
extern void gui_sources_update(void);
extern void hud_weapon_fill_us(s32);
extern s32 func_0039EE68(void);
extern void func_L01_0047A240_0047AED8(void);
extern MenuPadButtons *hero_pad_us;
extern s32 pause_menu_idle_countdown_us;
extern u8 D_L01_001D672E_0047AED8;
extern u8 D_L01_001D672E_0047AED8b;
extern u32 save_screen_flags_us;
__asm__(".extern D_L01_001D8250, 4");
__asm__(".extern D_L01_001D672E_0047AED8, 4");

void pause_menu_frame_update_us(void) {
    s32 n;

    pad_menu_repeat();
    gui_sources_update();
    hud_weapon_fill_us(0);
    func_0039EE68();
    n = *(s32 *)((u8 *)hero_pad_us + 0x1A0);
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
    if (save_screen_flags_us & 1) {
        func_L01_0047A240_0047AED8();
    }
}
/* localdecomp:end func_L01_0047AED8 */
