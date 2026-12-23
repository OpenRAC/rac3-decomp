#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005F1470 (src/levels/shared/L39_005F1470.c) */
/* localdecomp:start func_L39_005EEF00 */
typedef struct { s32 cur[8]; s32 prev[8]; u8 pad40[0x1B20 - 0x40]; s32 f1B20; } SoundStateVolumes;
extern u8 mp_sound_state_us[];
extern s32 mp_player_settings_us[];
extern void func_003885F0(void *, void *, s32);

/* Saves the current 8-entry value table as previous, refills six entries from scaled global
 * settings, and sets a bit in a changed-mask for each of the six that differs from before. */
void func_L39_005EEF00(void) {
    s32 i;
    func_003885F0(((SoundStateVolumes *)mp_sound_state_us)->prev, ((SoundStateVolumes *)mp_sound_state_us)->cur, 0x20);
    ((SoundStateVolumes *)mp_sound_state_us)->cur[0] = mp_player_settings_us[4] * 7 / 10;
    ((SoundStateVolumes *)mp_sound_state_us)->cur[1] = mp_player_settings_us[3];
    ((SoundStateVolumes *)mp_sound_state_us)->cur[2] = mp_player_settings_us[4];
    ((SoundStateVolumes *)mp_sound_state_us)->cur[3] = mp_player_settings_us[4] * 6 / 10;
    ((SoundStateVolumes *)mp_sound_state_us)->cur[4] = mp_player_settings_us[4] * 6 / 10;
    ((SoundStateVolumes *)mp_sound_state_us)->cur[5] = mp_player_settings_us[4] * 25 / 32;
    {
        s32 *p = ((SoundStateVolumes *)mp_sound_state_us)->prev;
        s32 *q = ((SoundStateVolumes *)mp_sound_state_us)->cur;
        for (i = 0; i < 6; i++) {
            s32 bit = 1;
            if (*p++ == *q++) {
                bit = 0;
            }
            ((SoundStateVolumes *)mp_sound_state_us)->f1B20 |= bit << i;
        }
    }
}
/* localdecomp:end func_L39_005EEF00 */
