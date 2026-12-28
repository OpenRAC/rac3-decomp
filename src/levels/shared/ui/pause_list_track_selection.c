#include "common.h"
#include "version.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005E6B08 */
__asm__(".extern D_001D8448_sda, 4");
__asm__(".extern D_001D8478_sda, 4");
typedef struct {
    /* 0x00 */ s32 text_id;
    /* 0x04 */ u8 enabled;
    /* 0x05 */ u8 pad5[3];
    /* 0x08 */ void (*action)(void);
    /* 0x0C */ s32 unk_0C;
} PauseListOption;
extern s32 D_001D8448_sda[] __attribute__((section(".sdata")));
extern PauseListOption D_001D8478_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_00243B90, 16");
extern s32 D_L39_00243B90[][4] __attribute__((section(".sdata")));
extern s32 gui_context_index(void);
extern s32 options_screen_get(s32);
extern s32 gui_screen_set_next(s32);
extern s32 pause_options_menu_get(s32);
extern void tyhrranoid_one_eyed_remove_quiet(s32);
extern s32 level_sound_play_mp(s32, s32, s32);
extern void mp_screen_fade_set(s32, s32);
extern void mp_player_menu_open_set(s32, s32);

/* Handles the menu's buttons: Cross runs the selected option's action (or plays sound 5 if it
   has none or is disabled), Start or Select closes the menu, and Triangle goes to the options
   screen. */
void pause_list_handle_buttons(s32 screen, s32 pressed) {
    s32 context;
    s32 i;
    if (pressed & PAD_CONFIRM) {
        if (D_001D8478_sda[D_001D8448_sda[gui_context_index()]].enabled != 0
            && (i = D_001D8448_sda[gui_context_index()], D_L39_00243B90[i][0] != 0)) {
            PauseListOption *option = &D_001D8478_sda[D_001D8448_sda[gui_context_index()]];
            option->action();
        } else {
            level_sound_play_mp(5, 0, 0);
        }
    }
    if (pressed & 0x900) {
        mp_screen_fade_set(gui_context_index(), 0);
        mp_player_menu_open_set(gui_context_index(), 0);
        tyhrranoid_one_eyed_remove_quiet(screen);
    } else if (pressed & 0x10) {
        context = gui_context_index();
        level_sound_play_mp(4, 0, 0);
        gui_screen_set_next(options_screen_get(gui_context_index()));
        tyhrranoid_one_eyed_remove_quiet(pause_options_menu_get(context));
    }
}
/* localdecomp:end func_L39_005E6B08 */

/* localdecomp:start func_L39_005E6C78 */
extern s32 list_widget_get(s32);
extern s32 list_widget_selected_row(s32);
__asm__(".extern D_001D8448_sda, 8");
extern s32 D_001D8458_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001D8458_sda, 8");
extern s32 D_001D84B8_sda;

/* Records the selected row of the current context's option list, and starts a 30 frame countdown
   when it changes. */
void pause_list_track_selection(void) {
    s32 context = 0;

    switch (gui_context_index()) {
    case 0:
        break;
    case 1:
        context = 1;
        break;
    case 2:
        context = 2;
        break;
    case 3:
        context = 3;
        break;
    }
    D_001D8448_sda[gui_context_index()] = list_widget_selected_row(list_widget_get(context));
    if (D_001D8458_sda[gui_context_index()] != D_001D8448_sda[gui_context_index()]) {
        D_001D84B8_sda = 30;
    }
    if (D_001D84B8_sda != 0) {
        D_001D84B8_sda--;
    }
    D_001D8458_sda[gui_context_index()] = D_001D8448_sda[gui_context_index()];
}
/* localdecomp:end func_L39_005E6C78 */
