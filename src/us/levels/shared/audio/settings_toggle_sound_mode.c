#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005E5FA0 (src/levels/shared/L39_005E5FA0.c) */
/* localdecomp:start func_L39_005E3A30 */
extern s32 mp_player_settings_us[];
extern int level_sound_play_mp(s32, s32, s32);
extern void func_00193D50(s32);

/* On a confirm-style button press (mask 0xA040) plays menu sound 4 and toggles the flag at index 2
 * of a settings array, passing its new state to func_00193D50. */
void settings_toggle_sound_mode_us(s32 a0) {
    if (a0 & 0xA040) {
        s32 *p;
        level_sound_play_mp(4, 0, 0);
        p = mp_player_settings_us;
        p[2] = p[2] == 0;
        func_00193D50(p[2] == 0);
    }
}
/* localdecomp:end func_L39_005E3A30 */
