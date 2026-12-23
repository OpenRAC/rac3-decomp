#include "common.h"

/* localdecomp:start func_L39_006772F8 */
extern s32 func_L39_006772B8(s32, s32);
extern void func_L39_005DEF18(s32, s32);
extern void func_L39_005DC180(s32, s32);

/* Sets whether the scoreboard shows the respawn message, or calls the map screen's counterpart,
   whichever screen the match uses. */
void func_L39_006772F8(s32 player_index, s32 enabled) {
    if (func_L39_006772B8(player_index, enabled)) {
        func_L39_005DEF18(player_index, enabled);
    } else {
        func_L39_005DC180(player_index, enabled);
    }
}
/* localdecomp:end func_L39_006772F8 */

/* localdecomp:start func_L39_00677348 */
extern s32 func_L39_006772B8(s32, s32);
extern void func_L39_005DEF78(s32, s32);
extern void func_L39_005DC248(s32, s32);

/* Sets the first flag of the player's scoreboard or map screen, whichever the match uses. */
void func_L39_00677348(s32 player_index, s32 value) {
    if (func_L39_006772B8(player_index, value)) {
        func_L39_005DEF78(player_index, value);
    } else {
        func_L39_005DC248(player_index, value);
    }
}
/* localdecomp:end func_L39_00677348 */

/* localdecomp:start func_L39_00677398 */
extern s32 func_L39_006772B8(s32, s32);
extern void func_L39_005DC260(void *a0);
extern void func_L39_005DEF90(void *a0);
/* Reads the second flag of the player's scoreboard or map screen, whichever the match uses.
   Callers use the value it leaves as the return value. */
void func_L39_00677398(void *player_index) {
    if (((s32 (*)(void *player_index))func_L39_006772B8)(player_index) == 0) {
        func_L39_005DC260(player_index);
    } else {
        func_L39_005DEF90(player_index);
    }
}
/* localdecomp:end func_L39_00677398 */

/* localdecomp:start func_L39_006773E0 */
extern s32 func_L39_006772B8(s32, s32);
extern void func_L39_005DEFA8(s32, s32);
extern void func_L39_005DC278(s32, s32);

/* Sets the second flag of the player's scoreboard or map screen, whichever the match uses. */
void func_L39_006773E0(s32 player_index, s32 value) {
    if (func_L39_006772B8(player_index, value)) {
        func_L39_005DEFA8(player_index, value);
    } else {
        func_L39_005DC278(player_index, value);
    }
}
/* localdecomp:end func_L39_006773E0 */

/* localdecomp:start func_L39_00677430 */
extern s32 func_L39_006772B8(s32, s32);
extern void func_L39_005DC140(void *a0);
extern void func_L39_005DEED8(void *a0);
/* Tests whether either flag of the player's scoreboard or map screen is set, whichever the match
   uses. Callers use the value it leaves as the return value. */
void func_L39_00677430(void *player_index) {
    if (((s32 (*)(void *player_index))func_L39_006772B8)(player_index) == 0) {
        func_L39_005DC140(player_index);
    } else {
        func_L39_005DEED8(player_index);
    }
}
/* localdecomp:end func_L39_00677430 */

/* localdecomp:start func_L39_00677478 */
extern s32 func_L39_006772B8(s32, s32);
extern void func_L39_005DEFC0(s32, s32);
extern void func_L39_005DC290(s32, s32);

/* Keeps the player's scoreboard or map screen up for the given number of frames, whichever the
   match uses. */
void func_L39_00677478(s32 player_index, s32 frames) {
    if (func_L39_006772B8(player_index, frames)) {
        func_L39_005DEFC0(player_index, frames);
    } else {
        func_L39_005DC290(player_index, frames);
    }
}
/* localdecomp:end func_L39_00677478 */
