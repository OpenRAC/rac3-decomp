#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/pause_list_menu_exit_action_5.h"

typedef struct ImageLoader ImageLoader;
typedef struct { u8 p0[0xC]; void (*fn)(ImageLoader *); } ImageLoaderVtable;
struct ImageLoader { s32 w0; ImageLoaderVtable *vt; };
typedef struct {
    s32 w0;
    u8 b4;
    u8 pad5[3];
    void (*fn)(void);
    s32 wC;
} PauseMenuRow;
typedef struct {
    u8 pad0[0x1C4];
    s32 w1C4;
} MenuPadButtons;
typedef struct O_490778 O_490778;
typedef struct {
    u8 pad0[12];
    void (*fn)(O_490778 *);
} V_490778;
struct O_490778 {
    u8 pad0[4];
    V_490778 *vt;
};

/* declared by functions of L01_00492C80.c, which this file was cut from */
extern void level_sound_play(s32 a0, s32 a1, s32 a2);
extern s32 gui_screen_set_next(s32 a0);

/* localdecomp:start func_L01_00493558 */
extern void level_sound_play(s32, s32, s32);
extern s32 cheats_menu_screen(void);
extern s32 gui_screen_set_next(s32);
extern s32 pause_list_menu_get(void);
extern void gui_screen_set_stopped_00493558(s32);
/* Menu row action: plays a sound and switches to the screen of `cheats_menu_screen`, closing this
   menu. */
void pause_list_menu_open_cheats(void) {
    level_sound_play(4, 0, 0);
    gui_screen_set_next(cheats_menu_screen());
    gui_screen_set_stopped_00493558(pause_list_menu_get());
}
/* localdecomp:end func_L01_00493558 */

/* localdecomp:start func_L01_004935A0 */
extern void level_sound_play(s32, s32, s32);
extern s32 skill_points_screen(void);
extern s32 gui_screen_set_next(s32);
extern s32 pause_list_menu_get(void);
extern void gui_screen_set_stopped_004935A0(s32);
/* Menu row action: plays a sound and switches to the screen of `skill_points_screen`, closing this
   menu. */
void pause_list_menu_open_skill_points(void) {
    level_sound_play(4, 0, 0);
    gui_screen_set_next(skill_points_screen());
    gui_screen_set_stopped_004935A0(pause_list_menu_get());
}
/* localdecomp:end func_L01_004935A0 */

/* localdecomp:start func_L01_004935E8 */
extern void pause_menu_set_exit_action(s32 a0);
extern void *pause_menu_exit_screen(void);
extern s32 gui_screen_set_next(s32 a0);
extern s32 pause_list_menu_get(void);
extern void gui_screen_set_stopped_004935E8(s32 a0);
extern void level_sound_play(s32 a0, s32 a1, s32 a2);
/* Menu row action: stores 5 through `pause_menu_set_exit_action`, switches to the pause menu's exit screen,
   closes this menu and plays a sound. */
void pause_list_menu_exit_action_5(void) {
    pause_menu_set_exit_action(5);
    gui_screen_set_next(pause_menu_exit_screen());
    gui_screen_set_stopped_004935E8(pause_list_menu_get());
    level_sound_play(4, 0, 0);
}
/* localdecomp:end func_L01_004935E8 */

/* localdecomp:start func_L01_00493638 */
extern void level_sound_play(s32, s32, s32);
extern s32 unlock_menu_screen_get(void);
extern s32 gui_screen_set_next(s32);
extern s32 pause_list_menu_get(void);
extern void gui_screen_set_stopped_00493638(s32);
/* Menu row action: plays a sound and switches to the screen of `unlock_menu_screen_get`, closing this
   menu. */
void pause_list_menu_open_unlock_menu(void) {
    level_sound_play(4, 0, 0);
    gui_screen_set_next(unlock_menu_screen_get());
    gui_screen_set_stopped_00493638(pause_list_menu_get());
}
/* localdecomp:end func_L01_00493638 */
