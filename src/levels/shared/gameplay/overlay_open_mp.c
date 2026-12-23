#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_00241128.h"

/* localdecomp:start func_L39_00598780 */
typedef struct MpDialogOverlay {
    /* 0x00 */ char pad0[0x40];
    /* 0x40 */ s32 state;
    /* 0x44 */ char pad44[0x10];
    /* 0x54 */ s32 arg;
    /* 0x58 */ s32 step;
    /* 0x5C */ s32 a5C[4];
    /* 0x6C */ s32 a6C[4];
    /* 0x7C */ s16 hide_frames;
    /* 0x7E */ s16 no_dim;
    /* 0x80 */ s32 f80;
    /* 0x84 */ char pad84[4];
    /* 0x88 */ s32 f88;
} MpDialogOverlay;
extern MpDialogOverlay mp_dialog_overlay;
extern s32 D_001D718C_sda;
extern s32 mp_first_level_save_enabled[];
extern s32 mp_current_mode;
__asm__(".extern D_L39_00241128, 16");
extern s32 game_mode_stacked(void);
extern void sound_pause_groups(s32);
extern s32 quick_select_pause_active(void);
extern void music_Pause(s32);
extern void level_sound_play_mp(s32, s32, s32);

/* Opens the overlay in the given state with argument arg: resets its step and timers, pauses
   sound groups and usually the music, and clears the two four-word arrays. State 12 does not dim
   the screen, and state 10 plays level sound 18. */
void overlay_open_mp(s32 state, s32 arg) {
    s32 i;
    s32 flag88;
    MpDialogOverlay *overlay;
    D_001D718C_sda = state;
    if (state == 5) {
        mp_dialog_overlay.f80 = mp_first_level_save_enabled[0];
    } else {
        mp_dialog_overlay.f80 = 0;
    }
    overlay = &mp_dialog_overlay;
    overlay->arg = arg;
    overlay->no_dim = (state == 12);
    overlay->state = state;
    overlay->hide_frames = 0;
    overlay->step = 0;
    if (game_mode_stacked() != 3 && game_mode_stacked() != 18) {
        flag88 = 1;
    } else {
        flag88 = 0;
    }
    overlay->f88 = flag88;
    if (mp_current_mode != 3) {
        sound_pause_groups(0x4D);
        if (quick_select_pause_active() == 0 && state != 12) {
            music_Pause(0);
        }
    }
    for (i = 3; i >= 0; i--) {
        mp_dialog_overlay.a5C[3 - i] = 0;
        mp_dialog_overlay.a6C[3 - i] = 0;
    }
    if (state == 10) {
        level_sound_play_mp(18, 0, 0);
    }
}
/* localdecomp:end func_L39_00598780 */
