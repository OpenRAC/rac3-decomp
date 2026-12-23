#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/camera/camera_options_handle_input.h"

/* localdecomp:start func_L39_005EAD50 */
typedef struct CameraPadRecord {
    u8 pad[0x5C0];
} CameraPadRecord;

typedef struct CameraSettingsSave {
    u8 pad0[0x14];
    s32 invert_y[3][4];
    s32 invert_x[3][4];
    s32 speed[3][4];
    u8 padA4[0xAE - 0xA4];
    u8 bAE[16];
} CameraSettingsSave;
extern s32 D_001D8584_sda;
extern CameraSettingsSave mp_player_settings;
extern s32 camera_options_mode[] __attribute__((section(".sdata")));
extern CameraPadRecord mp_controllers_l39[];
extern s32 gui_context_index(void);
typedef struct { u8 pad[0x2534]; CameraPadRecord *m; } CameraOptionsHeroPad;
extern CameraOptionsHeroPad *hero_local_get(s32);
typedef struct { s32 f0; s32 f4; s32 f8; } E_005EAD50;
extern E_005EAD50 camera_option_values_005EAD50[][4];
/* Loads the saved camera settings of the current camera mode and player into the option rows'
   values; the speed (0 to 100) is also bucketed into three steps for row 3. */
void camera_options_load_values(void) {
    s32 context;
    s32 camera_mode;
    CameraOptionsHeroPad *ratchet;

    D_001D8584_sda = 0;
    context = gui_context_index();
    ratchet = hero_local_get(context);
    camera_mode = camera_options_mode[context];
    D_001D8584_sda = ratchet->m - mp_controllers_l39;
    camera_option_values_005EAD50[1][context].f0 = mp_player_settings.invert_y[camera_mode][context];
    camera_option_values_005EAD50[2][context].f0 = mp_player_settings.invert_x[camera_mode][context];
    if (mp_player_settings.speed[camera_mode][context] < 0x32) {
        camera_option_values_005EAD50[3][context].f0 = 0;
    } else if (mp_player_settings.speed[camera_mode][context] < 0x58) {
        camera_option_values_005EAD50[3][context].f0 = 1;
    } else {
        camera_option_values_005EAD50[3][context].f0 = 2;
    }
    camera_option_values_005EAD50[4][context].f0 = mp_player_settings.bAE[D_001D8584_sda];
    camera_option_values_005EAD50[5][context].f0 = mp_player_settings.bAE[8];
}
/* localdecomp:end func_L39_005EAD50 */

/* localdecomp:start func_L39_005EAE70 */
typedef struct { u8 pad[0x2544]; s32 player_slot; } CameraOptionsHeroSlot;
extern s32 gui_context_index(void);
extern s32 camera_options_entry_mode[] __attribute__((section(".sdata")));
extern s32 camera_options_mode[] __attribute__((section(".sdata")));
extern s32 camera_requested_mode[] __attribute__((section(".sdata")));

/* If the camera mode chosen in the menu differs from the one on entry, stores it as the player
   slot's requested camera mode (probably). */
void camera_options_apply_mode(void) {
    s32 context = gui_context_index();
    CameraOptionsHeroSlot *ratchet = (CameraOptionsHeroSlot *)hero_local_get(context);
    s32 camera_mode = camera_options_mode[context];
    s32 new_mode;
    if (camera_mode != camera_options_entry_mode[context]) {
        new_mode = 0;
        switch (camera_mode) {
        case 2: new_mode = 2; break;
        case 1: new_mode = 1; break;
        case 0: new_mode = 0; break;
        }
        camera_requested_mode[ratchet->player_slot] = new_mode;
    }
}
/* localdecomp:end func_L39_005EAE70 */

/* localdecomp:start func_L39_005EAF10 */
extern s32 gui_context_index(void);
extern s32 func_L39_005EBDA0(void);
extern void camera_options_adjust_speed(s32);
extern void camera_options_step_value(s32);
extern void level_sound_play_mp(s32, s32, s32);
extern void mp_screen_fade_set(s32, s32);
extern void mp_player_menu_open_set(s32, s32);
extern void func_L01_00353C80(s32);
extern s32 pause_options_menu_get(s32);
extern void gui_screen_set_next(s32);

/* Handles the camera options screen's buttons, with auto-repeat: the slider row, stepping the
   selected value, closing the menu (Start or Select) or going back to the pause options menu
   (Triangle). */
void camera_options_handle_input(s32 screen) {
    s32 context;
    s32 pressed;
    context = gui_context_index();
    pressed = func_L39_005EBDA0();
    camera_options_adjust_speed(pressed);
    if (pressed & 0xA040) {
        camera_options_step_value(screen);
    } else if (pressed & 0x900) {
        level_sound_play_mp(4, 0, 0);
        mp_screen_fade_set(gui_context_index(), 0);
        mp_player_menu_open_set(gui_context_index(), 0);
        func_L01_00353C80(screen);
    } else if (pressed & 0x910) {
        level_sound_play_mp(4, 0, 0);
        gui_screen_set_next(pause_options_menu_get(context));
        func_L01_00353C80(screen);
    }
}
/* localdecomp:end func_L39_005EAF10 */

/* localdecomp:start func_L39_005EAFF0 */
extern s32 D_001D8588_sda;
extern s32 camera_option_values_005EAFF0[][4][3];
extern s32 camera_option_choice_texts[][3];
extern s32 camera_options_mode[] __attribute__((section(".sdata")));
extern char D_L39_00243D48[];
extern s32 gui_context_index(void);
extern u8 *list_widget_get(s32);
extern u8 *gui_text_table_cell(u8 *a0, s32 a1, s32 a2);
extern s32 mp_sprintf(void *, char *, ...);

/* Writes each row's current choice as text into the value column of the camera options list. */
void camera_options_refresh_values(void) {
    s32 row;
    s32 player;
    s32 context;
    context = 0;
    player = gui_context_index();
    switch (player) {
    case 0: context = 0; break;
    case 1: context = 1; break;
    case 2: context = 2; break;
    case 3: context = 3; break;
    }
    for (row = 0; row < D_001D8588_sda; row++) {
        /* This compares the array's address with zero, so it is never true. */
        if (row == 2 && camera_options_mode == 0) {
            mp_sprintf(gui_text_table_cell(list_widget_get(context), 1, 2), D_L39_00243D48,
                          camera_option_choice_texts[row][camera_option_values_005EAFF0[row][player][0] != 0 ? 0 : 1]);
        } else if (row != 3) {
            mp_sprintf(gui_text_table_cell(list_widget_get(context), 1, row), D_L39_00243D48,
                          camera_option_choice_texts[row][camera_option_values_005EAFF0[row][player][0]]);
        }
    }
}
/* localdecomp:end func_L39_005EAFF0 */

/* localdecomp:start func_L39_005EB198 */
typedef struct { s32 f0; s32 f4; s32 f8; } CameraOptionValue;
extern CameraOptionValue camera_option_values[];
extern s32 camera_button_label_texts[][3];
extern s32 gui_context_index(void);
extern s32 gui_element_set_text(s32, s32);

/* Sets the text of the twelve button label elements (ids 0x54000A upward in steps of 4) for the
   camera mode in row 0. */
void camera_options_set_button_labels(void) {
    s32 context = gui_context_index();
    gui_element_set_text(0x54000A + 0, camera_button_label_texts[0][camera_option_values[context].f0]);
    gui_element_set_text(0x54000A + 4, camera_button_label_texts[1][camera_option_values[context].f0]);
    gui_element_set_text(0x54000A + 8, camera_button_label_texts[2][camera_option_values[context].f0]);
    gui_element_set_text(0x54000A + 12, camera_button_label_texts[3][camera_option_values[context].f0]);
    gui_element_set_text(0x54000A + 16, camera_button_label_texts[4][camera_option_values[context].f0]);
    gui_element_set_text(0x54000A + 20, camera_button_label_texts[5][camera_option_values[context].f0]);
    gui_element_set_text(0x54000A + 24, camera_button_label_texts[10][camera_option_values[context].f0]);
    gui_element_set_text(0x54000A + 28, camera_button_label_texts[11][camera_option_values[context].f0]);
    gui_element_set_text(0x54000A + 32, camera_button_label_texts[8][camera_option_values[context].f0]);
    gui_element_set_text(0x54000A + 36, camera_button_label_texts[7][camera_option_values[context].f0]);
    gui_element_set_text(0x54000A + 40, camera_button_label_texts[6][camera_option_values[context].f0]);
    gui_element_set_text(0x54000A + 44, camera_button_label_texts[9][camera_option_values[context].f0]);
}
/* localdecomp:end func_L39_005EB198 */

/* localdecomp:start func_L39_005EB330 */
extern s32 text_get(s32);
extern s32 mp_sprintf(void *, char *, ...);
extern s32 camera_option_choice_texts[][3];
extern s32 camera_button_label_texts[][3];
extern char D_L39_00243D60[];
extern char D_001D85B0_sda[] __attribute__((section(".sdata")));
extern char D_001D85D0_sda[] __attribute__((section(".sdata")));
extern char D_001D85F0_sda[] __attribute__((section(".sdata")));
extern char D_001D85A8_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001D85B0_sda, 8");
__asm__(".extern D_001D85D0_sda, 8");
__asm__(".extern D_001D85F0_sda, 8");
__asm__(".extern D_001D85A8_sda, 8");

/* Fills the tables of localized strings for the camera options screen: the three choices of each
   of the six rows, and the twelve button labels for each of the three camera modes. */
void camera_options_load_strings(void) {
    camera_option_choice_texts[0][0] = text_get(0x1359);
    camera_option_choice_texts[1][0] = text_get(0x192);
    camera_option_choice_texts[2][0] = text_get(0x192);
    camera_option_choice_texts[3][0] = text_get(0x23B);
    camera_option_choice_texts[4][0] = text_get(0x176);
    camera_option_choice_texts[5][0] = text_get(0x176);
    camera_option_choice_texts[0][1] = text_get(0x1357);
    camera_option_choice_texts[1][1] = text_get(0x193);
    camera_option_choice_texts[2][1] = text_get(0x193);
    camera_option_choice_texts[3][1] = text_get(0x23A);
    camera_option_choice_texts[4][1] = text_get(0x175);
    camera_option_choice_texts[5][1] = text_get(0x175);
    camera_option_choice_texts[0][2] = text_get(0x1358);
    camera_option_choice_texts[1][2] = text_get(0);
    camera_option_choice_texts[2][2] = text_get(0);
    camera_option_choice_texts[3][2] = text_get(0x239);
    camera_option_choice_texts[4][2] = text_get(0);
    camera_option_choice_texts[5][2] = text_get(0);
    mp_sprintf(D_001D85B0_sda, D_L39_00243D60, 0x16, text_get(0x1826));
    mp_sprintf(D_001D85D0_sda, D_L39_00243D60, 0x17, text_get(0x181D));
    camera_button_label_texts[0][0] = text_get(0x180D);
    camera_button_label_texts[1][0] = text_get(0x180A);
    camera_button_label_texts[2][0] = (s32)D_001D85F0_sda;
    camera_button_label_texts[3][0] = text_get(0x180B);
    camera_button_label_texts[4][0] = text_get(0x1809);
    camera_button_label_texts[5][0] = text_get(0x181C);
    camera_button_label_texts[6][0] = text_get(0x180E);
    camera_button_label_texts[7][0] = text_get(0x194B);
    camera_button_label_texts[8][0] = text_get(0x1810);
    camera_button_label_texts[9][0] = text_get(0x1811);
    camera_button_label_texts[10][0] = text_get(0x180C);
    camera_button_label_texts[11][0] = text_get(0x8E6);
    camera_button_label_texts[0][1] = text_get(0x1816);
    camera_button_label_texts[1][1] = text_get(0x194B);
    camera_button_label_texts[2][1] = (s32)D_001D85A8_sda;
    camera_button_label_texts[3][1] = text_get(0x1813);
    camera_button_label_texts[4][1] = text_get(0x181E);
    camera_button_label_texts[5][1] = text_get(0x181C);
    camera_button_label_texts[6][1] = text_get(0x1816);
    camera_button_label_texts[7][1] = text_get(0x194B);
    camera_button_label_texts[8][1] = text_get(0x1818);
    camera_button_label_texts[9][1] = text_get(0x1819);
    camera_button_label_texts[10][1] = text_get(0x1815);
    camera_button_label_texts[11][1] = text_get(0x8E6);
    camera_button_label_texts[0][2] = text_get(0x1820);
    camera_button_label_texts[1][2] = text_get(0x194B);
    camera_button_label_texts[2][2] = (s32)D_001D85B0_sda;
    camera_button_label_texts[3][2] = (s32)D_001D85D0_sda;
    camera_button_label_texts[4][2] = text_get(0x181E);
    camera_button_label_texts[5][2] = text_get(0x1825);
    camera_button_label_texts[6][2] = text_get(0x1820);
    camera_button_label_texts[7][2] = text_get(0x194B);
    camera_button_label_texts[8][2] = text_get(0x1822);
    camera_button_label_texts[9][2] = text_get(0x1823);
    camera_button_label_texts[10][2] = text_get(0x181F);
    camera_button_label_texts[11][2] = text_get(0x8E6);
}
/* localdecomp:end func_L39_005EB330 */
