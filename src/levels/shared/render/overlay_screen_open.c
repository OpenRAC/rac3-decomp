#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/variants/levels/shared/render/overlay_screen_open.h"

/* localdecomp:start func_L01_00415D40 */
__asm__(".extern D_L01_001D654C, 4");
__asm__(".extern D_L01_001D6550, 4");
__asm__(".extern D_L01_001D6554, 4");
__asm__(".extern D_L01_001D6558, 1");
extern s32 overlay_screen_text_a;
extern s32 overlay_screen_text_b;
extern s32 overlay_screen_text_c;
extern u8 overlay_screen_text_flag;
/*
 * Sets the three text pointers and the flag byte that the screen state uses
 * (`overlay_screen_text_a` to `overlay_screen_text_flag`). Ps2EeAs only uses $gp for these if it
 * knows they are small before the use.
 */
void overlay_screen_set_texts(s32 first_text, s32 second_text, s32 third_text, u8 flag) {
    overlay_screen_text_a = first_text;
    overlay_screen_text_b = second_text;
    overlay_screen_text_c = third_text;
    overlay_screen_text_flag = flag;
}
/* localdecomp:end func_L01_00415D40 */

/* localdecomp:start func_L01_00415D58 */
extern s32 overlay_screen_type[];
/* Returns the type of the current screen (word +0x40 of `overlay_screen_state`); 0 after it is closed. */
s32 overlay_screen_get_type(void) {
    return overlay_screen_type[0];
}
/* localdecomp:end func_L01_00415D58 */

/* localdecomp:start func_L01_00415D68 */
extern s32 overlay_screen_world_visible[];

/*
 * Returns the word of the screen state, set on opening to 1 unless `game_mode_stacked` returns 3
 * or 0x12.
 */
s32 overlay_screen_shows_world(void) {
    return overlay_screen_world_visible[0];
}
/* localdecomp:end func_L01_00415D68 */

/* localdecomp:start func_L01_00415D78 */
extern s32 screen_is_pending(s32);
extern void snd_queue_command_17(s32);
extern void stream_resume(void);
extern void snd_Pump(void);
extern void pad_history_clear(s32);

/* Closes the current screen: unless `screen_is_pending`(3) is nonzero, plays sound 77 and pumps the
   sound system; then clears the pad history and the screen type. */
void overlay_screen_close(void) {
    if (screen_is_pending(3) == 0) {
        snd_queue_command_17(77);
        stream_resume();
        snd_Pump();
    }
    pad_history_clear(0);
    overlay_screen_type[0] = 0;
}
/* localdecomp:end func_L01_00415D78 */

/* localdecomp:start func_L01_00415DC8 */
extern s32 D_L01_001EA754[];
/* Stores a0 in the word of the screen state `overlay_screen_state`. */
void overlay_screen_set_word_94(s32 value) {
    D_L01_001EA754[0] = value;
}
/* localdecomp:end func_L01_00415DC8 */

/* localdecomp:start func_L01_00415DD8 */
typedef struct {
    u8 pad0[0x40];
    s32 screen_type;
    u8 pad44[0x10];
    s32 unk_54;
    s32 unk_58;
    s32 unk_5C[4];
    s32 unk_6C[4];
    s16 unk_7C;
    s16 unk_7E;
    s32 unk_80;
    u8 pad84[4];
    s32 flag;
} OverlayScreenState;
extern s32 level_current;
extern s32 level_chunk_current[];
__asm__(".extern D_L01_001DFB90, 4");
extern s32 D_L01_001DFB90;
__asm__(".extern D_L02_001D655C, 4");
extern s32 overlay_screen_opened_type;
extern s32 level_1_requested[];
extern OverlayScreenState overlay_screen_state;
extern s32 game_mode_current;
extern s32 game_mode_stacked(void);
extern void snd_queue_command_16(s32);
extern s32 quick_select_pause_active(void);
extern void music_Pause(s32);
extern void level_sound_play(s32, s32, s32);
extern void overlay_screen_camera_orbit_fit(void);

/* Opens a screen of the given type: resets its state in `overlay_screen_state`, plays the opening sound
   and pauses the music (outside game mode 3), and searches for a clear circle around the
   camera's focus. */
void overlay_screen_open(s32 screen_type, s32 argument) {
    s32 i;
    OverlayScreenState *screen;
    s32 flag;
    if ((level_current == 8 && level_chunk_current[0] == 1) || (level_current == 0x13 && level_chunk_current[0] == 0)) {
        D_L01_001DFB90 = 2;
        overlay_screen_set_word_94(2);
    }
    if (level_current == 0x16 || level_current == 0x17) {
        D_L01_001DFB90 = 3;
        overlay_screen_set_word_94(3);
    }
    overlay_screen_opened_type = screen_type;
    if (screen_type == 5) {
        overlay_screen_state.unk_80 = level_1_requested[0];
    } else {
        overlay_screen_state.unk_80 = 0;
    }
    screen = &overlay_screen_state;
    screen->unk_54 = argument;
    screen->unk_7E = screen_type == 0xC;
    screen->screen_type = screen_type;
    screen->unk_7C = 0;
    screen->unk_58 = 0;
    if (game_mode_stacked() != 3 && game_mode_stacked() != 0x12) {
        flag = 1;
    } else {
        flag = 0;
    }
    screen->flag = flag;
    if (game_mode_current != 3) {
        snd_queue_command_16(0x4D);
        if (quick_select_pause_active() == 0 && screen_type != 0xC) {
            music_Pause(0);
        }
    }
    for (i = 0; i < 4; i++) {
        overlay_screen_state.unk_5C[i] = 0;
        overlay_screen_state.unk_6C[i] = 0;
    }
    if (screen_type == 10) {
        level_sound_play(0x12, 0, 0);
    }
    overlay_screen_camera_orbit_fit();
}
/* localdecomp:end func_L01_00415DD8 */
