#include "common.h"
#include "version.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void mp_submit_draw_packets(void);
extern void mp_wait_for_draw_packets(s32 a);
extern void mp_invalidate_fonts(void);
/* --- end of declarations from other files --- */

extern void mp_font_print(f32, f32, unsigned long, u8 *, s32, f32, f32, s32, s32, unsigned long, f32, f32);

/* localdecomp:start mp_sync_pipeline */
#include "cpu.h"
/* Issue the processor synchronization barrier before continuing execution. */
void mp_sync_pipeline(void) {
    CpuSyncP();
}
/* localdecomp:end mp_sync_pipeline */

ASM_FUNC("asm/mp_core/handwritten", func_0028C120);
ASM_FUNC("asm/mp_core/handwritten", func_0028C148);
ASM_FUNC("asm/mp_core/handwritten", func_0028C188);

/* localdecomp:start mp_mode_hook_stub */
/* Return immediately when called during the front-end mode setup. */
void mp_mode_hook_stub(void) {
}
/* localdecomp:end mp_mode_hook_stub */

/* localdecomp:start mp_apply_mode_change */
extern s32 mp_current_mode;
extern s32 mp_pending_mode;
extern s32 mp_previous_mode;
extern s32 mp_mode_delay;
extern s32 mp_pending_card_action;
extern s32 mp_pending_movie_id;
extern u8 *mp_mode_completion;
extern f32 mp_view_fov[];
extern void mp_finish_movie_playback(void);
extern void mp_set_camera_fov(s32, s32, s32, f32, f32, f32, f32);
extern void mp_rebuild_projection(void);
extern void mp_select_movie(s32);
extern void mp_start_card_mode(s32);
#ifdef VERSION_ASIA
extern s32 mp_vram_next;
__asm__(".extern mp_vram_next, 4");
extern s32 mp_vram_base;
__asm__(".extern mp_vram_base, 16");
extern u8 screen_change_empty_text[];
extern void mp_invalidate_fonts(void);
extern void mp_submit_draw_packets(void);
extern void mp_wait_for_draw_packets(s32);
#endif
/*
 * Count down any transition delay, leave the old mode and enter the requested one. Signal
 * completion and clear the pending request.
 */
void mp_apply_mode_change(void) {
    s32 currentMode = mp_current_mode;
    s32 delay;
#ifndef VERSION_ASIA
    u8 *completion;
#endif
    s32 nextMode;
    mp_previous_mode = currentMode;
    /* A pending mode of -2 means there is no request. */
    if (mp_pending_mode == -2) return;
    delay = mp_mode_delay;
    if (delay > 0) {
        mp_mode_delay = delay - 1;
        return;
    }
    switch (currentMode) {
    case 1:
        mp_finish_movie_playback();
        mp_view_fov[0] = 0.62f;
        mp_set_camera_fov(0, 0, 3, DEG_TO_RAD(63.6f), 0.005f, 0.2f, 0.0f);
        mp_rebuild_projection();
        break;
    case 0:
    case 2:
    case 4:
    case 18:
        break;
    }
    switch (mp_pending_mode) {
    case 1:
#ifdef VERSION_ASIA
        /* Upload the font again before the movie: drop its textures, then draw an empty text. */
        mp_vram_next = mp_vram_base;
        mp_invalidate_fonts();
        mp_font_print(
            0.0f, 0.0f, 0x80808080UL, screen_change_empty_text, -1, 1.0f, 1.0f, 0, 0, 0x80000000UL, 0.0f, 0.0f);
        mp_submit_draw_packets();
        mp_wait_for_draw_packets(1);
#endif
        mp_select_movie(mp_pending_movie_id);
#ifndef VERSION_ASIA
        completion = mp_mode_completion;
#endif
        break;
    case 18:
        mp_start_card_mode(mp_pending_card_action);
    case 0:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    default:
#ifndef VERSION_ASIA
        completion = mp_mode_completion;
#endif
        break;
    }
#ifdef VERSION_ASIA
    if (mp_mode_completion) *mp_mode_completion = 1;
#else
    if (completion) *completion = 1;
#endif
    nextMode = mp_pending_mode;
    mp_pending_mode = -2;
    mp_current_mode = nextMode;
    mp_mode_completion = 0;
}
/* localdecomp:end mp_apply_mode_change */
LINKER_REMNANT("asm/mp_core/remnants", func_0028C310);
