#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/mp_map_screen_hide.h"

/* localdecomp:start func_L39_005DBF90 */
extern u8 mp_map_open;
extern s32 gui_context_index(void);
extern void gui_context_select(s32);
extern s32 gui_element_set_flags(s32, s32, s32);

/* Hides the multiplayer map screen's six containers (0x50000 to 0x50005) in the given GUI
   context, -1 meaning the current one. Does nothing until the screen has been built. */
void mp_map_screen_hide(s32 context) {
    s32 previous_context;

    if (mp_map_open != 0) {
        previous_context = gui_context_index();
        if (context != -1) {
            gui_context_select(context);
        }
        gui_element_set_flags(0x50000, 1, 0);
        gui_element_set_flags(0x50001, 1, 0);
        gui_element_set_flags(0x50002, 1, 0);
        gui_element_set_flags(0x50003, 1, 0);
        gui_element_set_flags(0x50004, 1, 0);
        gui_element_set_flags(0x50005, 1, 0);
        if (context != -1) {
            gui_context_select(previous_context);
        }
    }
}
/* localdecomp:end func_L39_005DBF90 */

/* localdecomp:start func_L39_005DC068 */
extern u8 mp_map_open;
extern s32 gui_context_index(void);
extern void gui_context_select(s32);
extern s32 gui_element_set_flags(s32, s32, s32);

/* Shows the multiplayer map screen's six containers (0x50000 to 0x50005) in the given GUI
   context, -1 meaning the current one. Does nothing until the screen has been built. */
void mp_map_screen_show(s32 context) {
    s32 previous_context;

    if (mp_map_open != 0) {
        previous_context = gui_context_index();
        if (context != -1) {
            gui_context_select(context);
        }
        gui_element_set_flags(0x50000, 1, 1);
        gui_element_set_flags(0x50001, 1, 1);
        gui_element_set_flags(0x50002, 1, 1);
        gui_element_set_flags(0x50003, 1, 1);
        gui_element_set_flags(0x50004, 1, 1);
        gui_element_set_flags(0x50005, 1, 1);
        if (context != -1) {
            gui_context_select(previous_context);
        }
    }
}
/* localdecomp:end func_L39_005DC068 */

/* localdecomp:start func_L39_005DC140 */
extern u8 mp_map_first_flag[];
extern u8 mp_map_second_flag[];

/* Returns 1 if either of the player's two map screen flags is set, else 0. */
s32 mp_map_has_flag(s32 player) {
    s32 any_set = 0;
    if (mp_map_first_flag[player] != 0 || mp_map_second_flag[player] != 0) {
        any_set = 1;
    }
    return any_set;
}
/* localdecomp:end func_L39_005DC140 */

/* localdecomp:start func_L39_005DC180 */
typedef struct S_005DC180 {
    u8 pad[0x18F];
    s8 f18F;
} S_005DC180;
__asm__(".extern D_L39_00241120, 16");
__asm__(".extern D_001D81DC_sda, 1");
__asm__(".extern D_L39_0024C3F8, 16");
__asm__(".extern D_L39_0024C400, 16");
extern u8 mp_map_open;
extern u8 mp_map_choosing[8];
extern s32 mp_map_input_delay[2];
extern s32 *mp_local_player_count;
extern S_005DC180 *mp_staging_match_roster;
extern s32 gui_element_set_flags(s32, s32, s32);

/* Sets whether the player may choose a destination on the map, starting a 25 frame input delay
   when it turns on. With one local player it also shows or hides the two message texts to match. */
void mp_map_set_choosing(s32 player, s32 choosing)
{
    if (mp_map_open != 0) {
        if (choosing != 0 && mp_map_choosing[player] == 0) {
            mp_map_input_delay[player] = 0x19;
        }
        mp_map_choosing[player] = choosing;
        if (*mp_local_player_count == 1) {
            if (choosing != 0 && mp_staging_match_roster->f18F != 0) {
                gui_element_set_flags(0x50024, 1, 1);
            } else {
                gui_element_set_flags(0x50024, 1, 0);
            }
            gui_element_set_flags(0x50023, 1, 0);
        }
    }
}
/* localdecomp:end func_L39_005DC180 */

/* localdecomp:start func_L39_005DC248 */
extern u8 mp_map_first_flag[];
/* Sets the player's first map screen flag. */
void mp_map_set_first_flag(s32 player, u8 value) {
    mp_map_first_flag[player] = value;
}
/* localdecomp:end func_L39_005DC248 */

/* localdecomp:start func_L39_005DC260 */
extern u8 mp_map_second_flag[];
/* Returns the player's second map screen flag. */
u8 mp_map_get_second_flag(s32 player) {
    return mp_map_second_flag[player];
}
/* localdecomp:end func_L39_005DC260 */

/* localdecomp:start func_L39_005DC278 */
extern u8 mp_map_second_flag[];
/* Sets the player's second map screen flag. */
void mp_map_set_second_flag(s32 player, u8 value) {
    mp_map_second_flag[player] = value;
}
/* localdecomp:end func_L39_005DC278 */

/* localdecomp:start func_L39_005DC290 */
extern u8 mp_map_first_flag_005DC290[] __attribute__((section(".sdata")));
extern u8 mp_map_second_flag_005DC290[] __attribute__((section(".sdata")));
extern s32 D_001D81C8_sda[2];
extern u8 D_001D81D8_sda[8];
extern s32 hud_weapon_screen(s32);
extern s32 gui_screen_get_state_mp(s32);

/* Keeps the player's map screen up for the given number of frames if one of its two flags is
   set, and hides it otherwise. Only acts while the player's weapon HUD screen is in state 1. */
void mp_map_screen_keep_alive(s32 player, s32 frames) {
    if (gui_screen_get_state_mp(hud_weapon_screen(player)) == 1) {
        if (mp_map_second_flag_005DC290[player] != 0 || mp_map_first_flag_005DC290[player] != 0) {
            D_001D81C8_sda[player] = frames;
            D_001D81D8_sda[player] = 0;
            mp_map_screen_show(-1);
        } else {
            mp_map_screen_hide(-1);
        }
    }
}
/* localdecomp:end func_L39_005DC290 */
