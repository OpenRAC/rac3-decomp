#include "common.h"
#include "names/us/mp_core.h"

/* NTSC-U version of func_00297640 (src/mp_core/loading/match_screen.c): it does not set `mp_fit_text_box` around the call; the record `mp_match_loading_screen_us` laid out as NTSC-U has it */

extern s32 mp_screen_width_us;
extern s32 mp_screen_height_us;
void mp_load_transition_scene_us(s32, s32);
#include "vu0.h"
#include "structs/mp_loading_types.h"
/* localdecomp:start func_U_00297630 */
extern s32 func_U_00120884(char *);
extern void func_U_00282F20(s32, s32, s32, s32, unsigned long, char *, s32);
extern f32 mp_tip_box_left_us;
__asm__(".extern D_U_00243C0C, 4");
extern f32 mp_tip_box_top_us;
__asm__(".extern D_U_00243C10, 4");
extern f32 mp_tip_box_width_us;
__asm__(".extern D_U_00243C14, 4");
extern f32 mp_tip_box_height_us;
__asm__(".extern D_U_00243C18, 4");
extern char mp_match_tip_text_us[];

/* Fit the chosen localized tip into a box scaled to the screen dimensions. Restore the text
   drawing flag afterwards. */
void mp_draw_loading_tip_us(void) {
    f32 w = (f32)mp_screen_width_us;
    f32 h = (f32)mp_screen_height_us;
    s32 x = (s32)(mp_tip_box_left_us * w);
    s32 y = (s32)(mp_tip_box_top_us * h);
    s32 ww = (s32)(mp_tip_box_width_us * w);
    s32 hh = (s32)(mp_tip_box_height_us * h);
    func_U_00282F20(x, y, ww, hh, 0x8066CCFF, mp_match_tip_text_us, func_U_00120884(mp_match_tip_text_us));
}
/* localdecomp:end func_U_00297630 */
