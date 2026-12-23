#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005F1470 */
typedef struct { s32 volumes[8]; s32 previous[8]; u8 pad40[0x1B20 - 0x40]; s32 changed_mask; } SoundStateVolumes;
extern u8 mp_sound_state[];
extern s32 mp_player_settings[];
extern void copy_qwords(void *, void *, s32);

/* Recomputes the six channel master volumes from the player settings and flags in the change
   mask each one that differs from before. */
void sound_update_volumes(void) {
    s32 i;
    copy_qwords(((SoundStateVolumes *)mp_sound_state)->previous, ((SoundStateVolumes *)mp_sound_state)->volumes, 0x20);
    ((SoundStateVolumes *)mp_sound_state)->volumes[0] = mp_player_settings[4] * 7 / 10;
    ((SoundStateVolumes *)mp_sound_state)->volumes[1] = mp_player_settings[3];
    ((SoundStateVolumes *)mp_sound_state)->volumes[2] = mp_player_settings[4];
    ((SoundStateVolumes *)mp_sound_state)->volumes[3] = mp_player_settings[4] * 6 / 10;
    ((SoundStateVolumes *)mp_sound_state)->volumes[4] = mp_player_settings[4] * 6 / 10;
    ((SoundStateVolumes *)mp_sound_state)->volumes[5] = mp_player_settings[4] * 25 / 32;
    {
        s32 *previous = ((SoundStateVolumes *)mp_sound_state)->previous;
        s32 *current = ((SoundStateVolumes *)mp_sound_state)->volumes;
        for (i = 0; i < 6; i++) {
            s32 changed = 1;
            if (*previous++ == *current++) {
                changed = 0;
            }
            ((SoundStateVolumes *)mp_sound_state)->changed_mask |= changed << i;
        }
    }
}
/* localdecomp:end func_L39_005F1470 */

/* localdecomp:start func_L39_005F1560 */
#include "vu0.h"
typedef struct { s32 a; s32 b; s32 c; s32 d; s32 e; } SoundReverbAttributes;
extern u8 mp_sound_state[];
extern s32 mp_player_settings[];
extern void sound_initialize(s32);
extern void sound_set_playback_mode(s32);
extern void sound_set_voice_mode(s32);
extern void sound_set_voice_range(s32, s32, s32);
extern void sound_set_master_volume(s32, s32);
extern void sound_set_effect_settings(s32, SoundReverbAttributes *);
extern void sound_records_reset_front(void);
extern void sound_update_volumes(void);

/* Initializes the sound state: clears the listener history and sound slots, sets the driver's
   playback mode and voice ranges, applies the master volumes and sets up reverb. */
void sound_init_mp(void) {
    s32 i;
    SoundReverbAttributes effect;
    for (i = 0; i < 4; i++) {
        qzero(mp_sound_state + 0x50 + i * 16);
    }
    {
        u8 *state = mp_sound_state;
        u8 *slot;
        *(s32 *)(state + 0x48) = 0;
        *(s32 *)(state + 0x4C) = 0;
        slot = state;
        for (i = 0; i < 52; i++) {
            *(s32 *)(slot + 0xC0) = 0;
            *(u8 *)(slot + 0xD0) = 0;
            slot += 0x80;
        }
    }
    sound_initialize(2);
    sound_set_playback_mode(mp_player_settings[2] == 0);
    sound_set_voice_mode(1);
    sound_set_voice_range(1, 0x18, 0x2F);
    sound_set_voice_range(2, 0x18, 0x2F);
    sound_set_voice_range(4, 0x18, 0x2F);
    sound_set_voice_range(5, 0x18, 0x2F);
    sound_set_voice_range(6, 0x18, 0x2F);
    sound_update_volumes();
    sound_set_master_volume(0, *(s32 *)mp_sound_state);
    sound_set_master_volume(1, *(s32 *)(mp_sound_state + 4));
    sound_set_master_volume(2, *(s32 *)(mp_sound_state + 8));
    sound_set_master_volume(3, *(s32 *)(mp_sound_state + 0xC));
    sound_set_master_volume(4, *(s32 *)(mp_sound_state + 0x10));
    sound_set_master_volume(5, *(s32 *)(mp_sound_state + 0x14));
    sound_set_master_volume(6, *(s32 *)(mp_sound_state + 8));
    effect.a = 6;
    effect.b = 0x3B;
    effect.c = 0x6666;
    effect.d = 0x8000;
    effect.e = 0x8000;
    sound_set_effect_settings(0, &effect);
    sound_records_reset_front();
}
/* localdecomp:end func_L39_005F1560 */

/* localdecomp:start func_L39_005F16F0 */
void sound_reserve_reverb(s32, s32);
extern s32 mp_menu_sound_parameter[];

/* Reserves reverb for core 2 using the menu sound parameter. */
void sound_reserve_menu_reverb(void) {
    sound_reserve_reverb(2, mp_menu_sound_parameter[0]);
}
/* localdecomp:end func_L39_005F16F0 */
