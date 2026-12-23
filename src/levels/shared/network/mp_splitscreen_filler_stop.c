#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/network/mp_splitscreen_filler_stop.h"

/* localdecomp:start func_L39_005DED10 */
extern int mp_splitscreen_filler_frames;
extern void gui_element_set_flags(int, int, int);
/* Counts down the filler screen's timer and hides its container once it has run out. */
void mp_splitscreen_filler_countdown(void)
{
    if (mp_splitscreen_filler_frames != 0) {
        mp_splitscreen_filler_frames--;
    } else {
        gui_element_set_flags(0x80000, 1, 0);
    }
}
/* localdecomp:end func_L39_005DED10 */

/* localdecomp:start func_L39_005DED48 */
extern u8 mp_splitscreen_filler_open;
extern s32 gui_slot_release_mp();
/* Stop callback of the split-screen filler screen: clears its open flag and releases GUI slot
   25. */
void mp_splitscreen_filler_stop(void) {
    mp_splitscreen_filler_open = 0;
    gui_slot_release_mp(25);
}
/* localdecomp:end func_L39_005DED48 */

/* localdecomp:start func_L39_005DED68 */
extern s32 mp_splitscreen_filler_screen_record[2];
extern s32 mp_splitscreen_filler_screen_ready;
extern void mp_splitscreen_filler_start(void);
extern void mp_splitscreen_filler_stop(void);
extern u8 func_L04_0051F390[];
extern s32 gui_screen_init(void *, void *, void *, void *, s32, s32);
/* Returns the split-screen filler screen record, constructing it with its start, stop and update
   callbacks on first use. */
void *mp_splitscreen_filler_screen_get(s32 index) {
    void *screens[1];
    if (mp_splitscreen_filler_screen_ready == 0) {
        gui_screen_init(mp_splitscreen_filler_screen_record, mp_splitscreen_filler_start, mp_splitscreen_filler_stop, func_L04_0051F390 + 16, 0, 0);
        mp_splitscreen_filler_screen_ready = 1;
    }
    screens[0] = mp_splitscreen_filler_screen_record;
    return screens[index];
}
/* localdecomp:end func_L39_005DED68 */

/* localdecomp:start func_L39_005DEDD8 */
extern u8 mp_scoreboard_open;
extern void gui_element_set_flags(s32, s32, s32);

/* Hides the multiplayer scoreboard's five containers (0x60000 to 0x60004) once the screen has
   been built. */
void mp_scoreboard_hide(void) {
    if (mp_scoreboard_open != 0) {
        gui_element_set_flags(0x60000, 1, 0);
        gui_element_set_flags(0x60001, 1, 0);
        gui_element_set_flags(0x60002, 1, 0);
        gui_element_set_flags(0x60003, 1, 0);
        gui_element_set_flags(0x60004, 1, 0);
    }
}
/* localdecomp:end func_L39_005DEDD8 */

/* localdecomp:start func_L39_005DEE58 */
extern u8 mp_scoreboard_open;
extern void gui_element_set_flags(s32, s32, s32);

/* Shows the multiplayer scoreboard's five containers (0x60000 to 0x60004) once the screen has
   been built. */
void mp_scoreboard_show(void) {
    if (mp_scoreboard_open != 0) {
        gui_element_set_flags(0x60000, 1, 1);
        gui_element_set_flags(0x60001, 1, 1);
        gui_element_set_flags(0x60002, 1, 1);
        gui_element_set_flags(0x60003, 1, 1);
        gui_element_set_flags(0x60004, 1, 1);
    }
}
/* localdecomp:end func_L39_005DEE58 */

/* localdecomp:start func_L39_005DEED8 */
extern u8 mp_scoreboard_first_flag[];
extern u8 mp_scoreboard_second_flag[];

/* Returns 1 if either of the player's two scoreboard flags is set, else 0. */
s32 mp_scoreboard_has_flag(s32 player) {
    s32 any_set = 0;
    if (mp_scoreboard_first_flag[player] != 0 || mp_scoreboard_second_flag[player] != 0) {
        any_set = 1;
    }
    return any_set;
}
/* localdecomp:end func_L39_005DEED8 */

/* localdecomp:start func_L39_005DEF18 */
__asm__(".extern D_L39_00241120, 16");
__asm__(".extern D_L39_0024C4E0, 16");
extern u8 mp_scoreboard_open_sda;
extern u8 mp_scoreboard_respawn_text_enabled[8];
extern s32 *mp_local_player_count;

/* Sets whether the scoreboard shows the respawn message for a player. With one local player it
   also hides the message text until the next update. */
void mp_scoreboard_set_respawn_text(s32 player, s32 enabled) {
    if (mp_scoreboard_open_sda != 0) {
        mp_scoreboard_respawn_text_enabled[player] = enabled;
        if (*mp_local_player_count == 1) {
            gui_element_set_flags(0x60038, 1, 0);
        }
    }
}
/* localdecomp:end func_L39_005DEF18 */

/* localdecomp:start func_L39_005DEF78 */
extern u8 mp_scoreboard_first_flag[];
/* Sets the player's first scoreboard flag. */
void mp_scoreboard_set_first_flag(s32 player, u8 value) {
    mp_scoreboard_first_flag[player] = value;
}
/* localdecomp:end func_L39_005DEF78 */

/* localdecomp:start func_L39_005DEF90 */
extern u8 mp_scoreboard_second_flag[];
/* Returns the player's second scoreboard flag. */
u8 mp_scoreboard_get_second_flag(s32 player) {
    return mp_scoreboard_second_flag[player];
}
/* localdecomp:end func_L39_005DEF90 */

/* localdecomp:start func_L39_005DEFA8 */
extern u8 mp_scoreboard_second_flag[];
/* Sets the player's second scoreboard flag. */
void mp_scoreboard_set_second_flag(s32 player, u8 value) {
    mp_scoreboard_second_flag[player] = value;
}
/* localdecomp:end func_L39_005DEFA8 */

/* localdecomp:start func_L39_005DEFC0 */
extern s32 mp_scoreboard_screen_get(s32 idx);
extern u8 mp_scoreboard_second_flag[];
extern u8 mp_scoreboard_first_flag[];
extern s32 mp_scoreboard_timer[2];
extern u8 mp_scoreboard_expired[8];
extern s32 gui_screen_get_state_mp(s32);
extern void mp_scoreboard_show(void);
extern void mp_scoreboard_hide(void);

/* Keeps the player's scoreboard up for the given number of frames if one of its two flags is
   set, and hides it otherwise. Only acts while the player's scoreboard screen is in state 1. */
void mp_scoreboard_keep_alive(s32 player, s32 frames) {
    if (gui_screen_get_state_mp(((s32 (*)(void))mp_scoreboard_screen_get)()) == 1) {
        if (mp_scoreboard_second_flag[player] != 0 || mp_scoreboard_first_flag[player] != 0) {
            mp_scoreboard_timer[player] = frames;
            mp_scoreboard_expired[player] = 0;
            mp_scoreboard_show();
        } else {
            mp_scoreboard_hide();
        }
    }
}
/* localdecomp:end func_L39_005DEFC0 */
