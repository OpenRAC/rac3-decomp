#include "common.h"
#include "version.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/pause_three_row_panel_update.h"
#include "structs/pad.h"
/* localdecomp:start func_L01_004845E8 */
extern s32 pause_three_row_panel_animation_step;
extern s32 pause_three_row_panel_frames_left;
extern char D_L01_001E0760_004845E8[8];
__asm__(".extern D_L01_001E0760_004845E8, 16");
extern char pause_three_row_panel_initial_text[];
extern char D_L01_001D8538_004845E8[];
extern char D_L01_001D8540_004845E8[];
extern char D_L01_001D8548_004845E8[];
extern s32 D_L01_001D852C_004845E8;
extern s32 D_L01_001D8530_004845E8;
extern s32 D_L01_001D8534_004845E8;
__asm__(".extern D_L01_001D8534_004845E8, 4");
extern u32 pause_three_row_panel_colour;
extern struct Pad *hero_pad;
__asm__(".extern D_L01_001E0754_004845E8, 16");
__asm__(".extern D_L01_001E0758_004845E8, 16");
__asm__(".extern D_L01_001D852C_004845E8, 4");
__asm__(".extern D_L01_001D8530_004845E8, 4");
__asm__(".extern D_L01_001D8508_004845E8, 4");
extern void pause_menu_call_empty_hooks(void);
extern s32 pause_menu_exit_screen(void);
extern int libc_sprintf(char *, char *, ...);
extern s32 gui_element_set_text(s32, void *);
extern s32 gui_element_set_colour(s32, u32);
extern s32 timer_tick(void *);
extern void gui_screen_set_next(s32);
extern void gui_screen_set_stopped(void *);

/* Update callback of the three-row panel: sets the values to zero, fades it in, holds it (Cross
   skips the wait), fades it out and then leaves the pause menu. */
void pause_three_row_panel_update(void *screen) {

    pause_menu_call_empty_hooks();
    switch (pause_three_row_panel_animation_step) {
    case 0:
        libc_sprintf(D_L01_001E0760_004845E8, D_L01_001D8538_004845E8, 0);
        gui_element_set_text(0x100006, D_L01_001E0760_004845E8);
        gui_element_set_text(0x10000A, pause_three_row_panel_initial_text);
        libc_sprintf(D_L01_001E0760_004845E8, D_L01_001D8540_004845E8, 0, 0);
        gui_element_set_text(0x10000C, D_L01_001E0760_004845E8);
        pause_three_row_panel_animation_step = 1;
        pause_three_row_panel_frames_left = D_L01_001D852C_004845E8 - 1;
        break;
    case 1: {
        f32 fade = (f32)pause_three_row_panel_frames_left / (f32)D_L01_001D852C_004845E8;
        s32 alpha;
        fade = 1.0f - fade;
        alpha = (s32)(fade * 128.0f) << 24;
        gui_element_set_colour(0x100005, (pause_three_row_panel_colour & 0xFFFFFF) | alpha);
        gui_element_set_colour(0x100008, (pause_three_row_panel_colour & 0xFFFFFF) | alpha);
        gui_element_set_colour(0x100009, (pause_three_row_panel_colour & 0xFFFFFF) | alpha);
        gui_element_set_colour(0x100006, (pause_three_row_panel_colour & 0xFFFFFF) | alpha);
        gui_element_set_colour(0x100007, (pause_three_row_panel_colour & 0xFFFFFF) | alpha);
        gui_element_set_colour(0x10000A, (pause_three_row_panel_colour & 0xFFFFFF) | alpha);
        gui_element_set_colour(0x10000B, (pause_three_row_panel_colour & 0xFFFFFF) | alpha);
        gui_element_set_colour(0x10000C, (pause_three_row_panel_colour & 0xFFFFFF) | alpha);
        gui_element_set_colour(0x10000D, (pause_three_row_panel_colour & 0xFFFFFF) | alpha);
        if (timer_tick(&pause_three_row_panel_frames_left) != 0) {
            pause_three_row_panel_frames_left = 0;
            pause_three_row_panel_animation_step = 2;
        }
        break;
    }
    case 2:
        libc_sprintf(D_L01_001E0760_004845E8, D_L01_001D8538_004845E8, 0);
        gui_element_set_text(0x100006, D_L01_001E0760_004845E8);
        libc_sprintf(D_L01_001E0760_004845E8, D_L01_001D8548_004845E8, 0);
        gui_element_set_text(0x10000A, D_L01_001E0760_004845E8);
        if (timer_tick(&pause_three_row_panel_frames_left) != 0) {
            pause_three_row_panel_animation_step = 3;
            pause_three_row_panel_frames_left = D_L01_001D8534_004845E8 - 1;
        }
        break;
    case 3:
        gui_element_set_colour(0x100006, pause_three_row_panel_colour);
        if (timer_tick(&pause_three_row_panel_frames_left) != 0 || (hero_pad->menu_pressed & PAD_CONFIRM) != 0) {
            pause_three_row_panel_animation_step = 4;
            pause_three_row_panel_frames_left = D_L01_001D8530_004845E8 - 1;
        }
        break;
    case 4: {
        s32 alpha = (s32)((f32)pause_three_row_panel_frames_left / (f32)D_L01_001D8530_004845E8 * 128.0f) << 24;
        gui_element_set_colour(0x100005, (pause_three_row_panel_colour & 0xFFFFFF) | alpha);
        gui_element_set_colour(0x100008, (pause_three_row_panel_colour & 0xFFFFFF) | alpha);
        gui_element_set_colour(0x100009, (pause_three_row_panel_colour & 0xFFFFFF) | alpha);
        gui_element_set_colour(0x100006, (pause_three_row_panel_colour & 0xFFFFFF) | alpha);
        gui_element_set_colour(0x100007, (pause_three_row_panel_colour & 0xFFFFFF) | alpha);
        gui_element_set_colour(0x10000A, (pause_three_row_panel_colour & 0xFFFFFF) | alpha);
        gui_element_set_colour(0x10000B, (pause_three_row_panel_colour & 0xFFFFFF) | alpha);
        gui_element_set_colour(0x10000C, (pause_three_row_panel_colour & 0xFFFFFF) | alpha);
        gui_element_set_colour(0x10000D, (pause_three_row_panel_colour & 0xFFFFFF) | alpha);
        if (timer_tick(&pause_three_row_panel_frames_left) != 0) {
            gui_screen_set_next(pause_menu_exit_screen());
            gui_screen_set_stopped(screen);
        }
        break;
    }
    }
}
/* localdecomp:end func_L01_004845E8 */
