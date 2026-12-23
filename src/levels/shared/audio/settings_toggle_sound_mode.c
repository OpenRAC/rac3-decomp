#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/audio/settings_toggle_sound_mode.h"

/* localdecomp:start func_L39_005E5FA0 */
extern u8 mp_player_settings[];
extern void level_sound_play_mp(s32, s32, s32);
extern void sound_set_playback_mode(s32);

/* On Left, Right or Cross, plays sound 4, flips the word at +8 of the player settings (probably
   the stereo/mono choice) and passes the result on to the sound driver's playback mode. */
void settings_toggle_sound_mode(s32 buttons) {
    if (buttons & 0xA040) {
        s32 *settings;
        s32 is_off;
        ((s32 (*)(s32, s32, s32))level_sound_play_mp)(4, 0, 0);
        settings = (s32 *)mp_player_settings;
        is_off = settings[2] == 0;
        settings[2] = is_off;
        sound_set_playback_mode(is_off == 0);
    }
}
/* localdecomp:end func_L39_005E5FA0 */

/* localdecomp:start func_L39_005E5FE8 */
typedef struct {
    s32 pad[3];
    s32 volume;
} MusicVolumeSettings;
extern u8 mp_player_settings[];
extern void level_sound_play(s32 a0, s32 a1, s32 a2);
/* Lowers (Left) or raises (Right) the word at +0xC of the player settings, probably the music
   volume, by 30 within 0 to 1024, then plays sound 3. */
void settings_adjust_music_volume_mp(s32 buttons) {
    s32 volume;
    if (buttons & 0x8000) {
        MusicVolumeSettings *settings = &(*(MusicVolumeSettings *)&mp_player_settings);
        volume = settings->volume - 30;
        settings->volume = (volume < 0) ? 0 : volume;
    } else if (buttons & 0x2000) {
        MusicVolumeSettings *settings = &(*(MusicVolumeSettings *)&mp_player_settings);
        volume = settings->volume + 30;
        settings->volume = (volume > 1024) ? 1024 : volume;
    }
    level_sound_play(3, 0, 0);
}
/* localdecomp:end func_L39_005E5FE8 */

/* localdecomp:start func_L39_005E6060 */
typedef struct {
    s32 pad[4];
    s32 volume;
} EffectsVolumeSettings;
extern u8 mp_player_settings[];
extern void level_sound_play_mp(s32, s32, s32);

/* Lowers (Left) or raises (Right) the word at +0x10 of the player settings, probably the effects
   volume, by 30 within 0 to 1024, then plays sound 3. */
void settings_adjust_effects_volume_mp(s32 buttons) {
    s32 volume;
    if (buttons & 0x8000) {
        EffectsVolumeSettings *settings = (EffectsVolumeSettings *)mp_player_settings;
        volume = settings->volume - 30;
        settings->volume = (volume < 0) ? 0 : volume;
    } else if (buttons & 0x2000) {
        EffectsVolumeSettings *settings = (EffectsVolumeSettings *)mp_player_settings;
        volume = settings->volume + 30;
        settings->volume = (volume > 1024) ? 1024 : volume;
    }
    level_sound_play_mp(3, 0, 0);
}
/* localdecomp:end func_L39_005E6060 */

/* localdecomp:start func_L39_005E60D8 */
extern u8 mp_player_settings[];
extern void level_sound_play_mp(s32, s32, s32);
/* On Left, Right or Cross, plays sound 4 and flips the byte at +5 of the player settings. It
   returns no meaningful value. */
s32 settings_toggle_help_messages_mp(s32 buttons) {
    if (buttons & 0xA040) {
        u8 *settings;
        level_sound_play_mp(4, 0, 0);
        settings = mp_player_settings;
        settings[5] = settings[5] == 0;
    }
}
/* localdecomp:end func_L39_005E60D8 */

/* localdecomp:start func_L39_005E6118 */
typedef struct {
    s32 v[4];
} MenuRepeatDelaysMp;
extern s32 menu_repeat_initialized_mp __attribute__((section(".sdata")));
extern s32 D_001D8434_sda;
extern s32 D_001D8430_sda;
extern s32 mp_weapon_left_column;
extern s32 menu_repeat_countdowns_mp[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024C728, 4");
extern s32 D_001D8438_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001D8438_sda, 4");
extern s32 gui_context_index(void);
extern u8 *hero_local_get(s32);

/* Returns the menu buttons pressed this frame on the current context's controller, with
   auto-repeat: while the same buttons stay held, those in the repeat mask are reported again
   after a first delay and then every repeat period. */
s32 menu_read_buttons_repeat(void) {
    s32 context;
    u8 *ratchet;
    s32 held;
    s32 pressed;
    if (menu_repeat_initialized_mp == 0) {
        s32 v = D_001D8434_sda;
        MenuRepeatDelaysMp initial_delays = { { v, v, v, v } };
        menu_repeat_initialized_mp = 1;
        *(MenuRepeatDelaysMp *)menu_repeat_countdowns_mp = initial_delays;
    }
    context = gui_context_index();
    ratchet = hero_local_get(context);
    held = *(s32 *)(*(u8 **)(ratchet + 0x2534) + 0x1C0);
    pressed = *(s32 *)(*(u8 **)(ratchet + 0x2534) + 0x1C4);
    if (held != 0 && held == D_001D8438_sda[context]) {
        s32 frames_left = --menu_repeat_countdowns_mp[context];
        if (frames_left == 0 || frames_left == 0xFF) {
            menu_repeat_countdowns_mp[context] = D_001D8430_sda;
            pressed = *(s32 *)(*(u8 **)(ratchet + 0x2534) + 0x1C0) & mp_weapon_left_column;
        }
    } else {
        menu_repeat_countdowns_mp[context] = D_001D8434_sda;
    }
    D_001D8438_sda[context] = *(s32 *)(*(u8 **)(ratchet + 0x2534) + 0x1C0);
    return pressed;
}
/* localdecomp:end func_L39_005E6118 */
