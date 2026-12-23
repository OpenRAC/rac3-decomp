#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_006772F8 */
extern s32 uses_scoreboard_screen_mp(s32, s32);
extern void mp_scoreboard_set_respawn_text(s32, s32);
extern void mp_map_set_choosing(s32, s32);

/* Sets whether the scoreboard shows the respawn message, or calls the map screen's counterpart,
   whichever screen the match uses. */
void overlay_set_respawn_message_mp(s32 player_index, s32 enabled) {
    if (uses_scoreboard_screen_mp(player_index, enabled)) {
        mp_scoreboard_set_respawn_text(player_index, enabled);
    } else {
        mp_map_set_choosing(player_index, enabled);
    }
}
/* localdecomp:end func_L39_006772F8 */

/* localdecomp:start func_L39_00677348 */
extern s32 uses_scoreboard_screen_mp(s32, s32);
extern void mp_scoreboard_set_first_flag(s32, s32);
extern void mp_map_set_first_flag(s32, s32);

/* Sets the first flag of the player's scoreboard or map screen, whichever the match uses. */
void overlay_set_first_flag_mp(s32 player_index, s32 value) {
    if (uses_scoreboard_screen_mp(player_index, value)) {
        mp_scoreboard_set_first_flag(player_index, value);
    } else {
        mp_map_set_first_flag(player_index, value);
    }
}
/* localdecomp:end func_L39_00677348 */

/* localdecomp:start func_L39_00677398 */
extern s32 uses_scoreboard_screen_mp(s32, s32);
extern void mp_map_get_second_flag(void *a0);
extern void mp_scoreboard_get_second_flag(void *a0);
/* Reads the second flag of the player's scoreboard or map screen, whichever the match uses.
   Callers use the value it leaves as the return value. */
void overlay_get_second_flag_mp(void *player_index) {
    if (((s32 (*)(void *player_index))uses_scoreboard_screen_mp)(player_index) == 0) {
        mp_map_get_second_flag(player_index);
    } else {
        mp_scoreboard_get_second_flag(player_index);
    }
}
/* localdecomp:end func_L39_00677398 */

/* localdecomp:start func_L39_006773E0 */
extern s32 uses_scoreboard_screen_mp(s32, s32);
extern void mp_scoreboard_set_second_flag(s32, s32);
extern void mp_map_set_second_flag(s32, s32);

/* Sets the second flag of the player's scoreboard or map screen, whichever the match uses. */
void overlay_set_second_flag_mp(s32 player_index, s32 value) {
    if (uses_scoreboard_screen_mp(player_index, value)) {
        mp_scoreboard_set_second_flag(player_index, value);
    } else {
        mp_map_set_second_flag(player_index, value);
    }
}
/* localdecomp:end func_L39_006773E0 */

/* localdecomp:start func_L39_00677430 */
extern s32 uses_scoreboard_screen_mp(s32, s32);
extern void mp_map_has_flag(void *a0);
extern void mp_scoreboard_has_flag(void *a0);
/* Tests whether either flag of the player's scoreboard or map screen is set, whichever the match
   uses. Callers use the value it leaves as the return value. */
void overlay_is_requested_mp(void *player_index) {
    if (((s32 (*)(void *player_index))uses_scoreboard_screen_mp)(player_index) == 0) {
        mp_map_has_flag(player_index);
    } else {
        mp_scoreboard_has_flag(player_index);
    }
}
/* localdecomp:end func_L39_00677430 */

/* localdecomp:start func_L39_00677478 */
extern s32 uses_scoreboard_screen_mp(s32, s32);
extern void mp_scoreboard_keep_alive(s32, s32);
extern void mp_map_screen_keep_alive(s32, s32);

/* Keeps the player's scoreboard or map screen up for the given number of frames, whichever the
   match uses. */
void overlay_hold_mp(s32 player_index, s32 frames) {
    if (uses_scoreboard_screen_mp(player_index, frames)) {
        mp_scoreboard_keep_alive(player_index, frames);
    } else {
        mp_map_screen_keep_alive(player_index, frames);
    }
}
/* localdecomp:end func_L39_00677478 */
