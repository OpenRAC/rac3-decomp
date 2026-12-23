#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/mp_session_dropped_notice_draw.h"

/* localdecomp:start func_L39_00634F80 */
extern s32 *mp_local_player_count;
extern s32 screen_width_l39;
extern s32 screen_height_l39;
extern s32 font_index_mp;
extern char *text_get(s32);
extern void font_select(s32);
extern void draw_rounded_box(s32, s32, s32, s32, s32, s32);
extern void hud_box_frame_draw(s32, s32, f32, f32, f32, f32);
extern void font_set_window_forward(void *, s32, s32, s32, s32, s32, s32, s32, s32);
/* `font_print_window_mp` with its floats after the integers (rac2's text call is (layout, style, text,
 * length)): the order of this function's argument moves shows it */
extern void font_print_window_mp(void *, long, char *, s32, unsigned long, f32, f32);

/* Draws a framed box holding text 0x1280 with a drop shadow, sized and placed differently when
   there are two or more views. */
void mp_session_dropped_notice_draw(void) {
    s32 box[8];
    s32 font_size, shadow;
    f32 scale, half_width, half_height;
    s32 cx, cy, half_w, half_h, top, bottom, left, right;
    char *text;
    s32 old;

    if (*mp_local_player_count >= 2) {
        font_size = 14;
        cx = (s32)(screen_width_l39 * 0.47f);
        cy = (s32)(screen_height_l39 * 0.81f);
        scale = 0.85f;
        half_width = 0.255f;
        half_height = 0.14f;
        shadow = 1;
    } else {
        font_size = 16;
        cx = (s32)(screen_width_l39 * 0.465f);
        cy = (s32)(screen_height_l39 * 0.825f);
        scale = 1.0f;
        half_width = 0.25f;
        half_height = 0.09f;
        shadow = 2;
    }
    half_h = (s32)(half_height * screen_height_l39);
    half_w = (s32)(half_width * screen_width_l39);
    top = cy - half_h;
    left = cx - half_w;
    bottom = cy + half_h;
    right = cx + half_w;
    text = text_get(0x1280);
    old = font_index_mp;
    font_select(1);
    draw_rounded_box(top, bottom, left, right, 0x50, 0x500E5092);
    hud_box_frame_draw(0x33, 0x332299DE, top, bottom, left, right);
    font_set_window_forward(box, top + shadow, bottom + shadow, left + shadow, right + shadow, cx + shadow, cy + shadow, font_size, 3);
    font_print_window_mp(box, (s32)0x80000000, text, -1, 0x80000000UL, scale, scale);
    font_set_window_forward(box, top, bottom, left, right, cx, cy, font_size, 3);
    font_print_window_mp(box, (s32)0x8066CCFF, text, -1, 0x80000000UL, scale, scale);
    font_select(old);
}
/* localdecomp:end func_L39_00634F80 */
