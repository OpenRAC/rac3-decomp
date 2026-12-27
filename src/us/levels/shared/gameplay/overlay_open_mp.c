#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/render_types.h"

/* localdecomp:start func_L39_005974B0 */
extern OverlayDrawMpDialogOverlay mp_dialog_overlay_us;
extern s32 D_001D718C_sda_005974B0;
extern s32 mp_first_level_save_enabled_us[];
extern s32 D_L39_002412A8;
__asm__(".extern D_L39_002412A8, 16");
extern s32 game_mode_stacked(void);
extern void sound_pause_groups_us(s32);
extern s32 quick_select_pause_active_us(void);
extern void music_Pause(s32);
extern void level_sound_play_mp(s32, s32, s32);

/* Starts a screen or menu mode: stores the mode and parameter in the global record, clears its
 * counters and arrays, starts a sound when not in state 3, pauses music in most modes, and for mode
 * 10 calls `level_sound_play_mp`(18, 0, 0). */
void overlay_open_mp_us(s32 a0, s32 a1) {
    s32 i;
    s32 v;
    OverlayDrawMpDialogOverlay *p;
    D_001D718C_sda_005974B0 = a0;
    if (a0 == 5) {
        mp_dialog_overlay_us.unk_80 = mp_first_level_save_enabled_us[0];
    } else {
        mp_dialog_overlay_us.unk_80 = 0;
    }
    p = &mp_dialog_overlay_us;
    p->arg = a1;
    p->no_dim = (a0 == 12);
    p->state = a0;
    p->hide_frames = 0;
    p->step = 0;
    if (game_mode_stacked() != 3 && game_mode_stacked() != 18) {
        v = 1;
    } else {
        v = 0;
    }
    p->flag = v;
    if (D_L39_002412A8 != 3) {
        sound_pause_groups_us(0x4D);
        if (quick_select_pause_active_us() == 0 && a0 != 12) {
            music_Pause(0);
        }
    }
    for (i = 3; i >= 0; i--) {
        mp_dialog_overlay_us.unk_5C[3 - i] = 0;
        mp_dialog_overlay_us.unk_6C[3 - i] = 0;
    }
    if (a0 == 10) {
        level_sound_play_mp(18, 0, 0);
    }
}
/* localdecomp:end func_L39_005974B0 */
