#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00602D90 */
extern u8 func_L01_00437540(void);
extern void map_reveal_set_disabled(u8);
extern s32 transport_last_stop(void);
extern void view_projection_setup_mp(void);
extern void widget3d_draw_scaled(void *, f32, f32, s32, f32, f32, f32);
typedef struct { u8 pad[0xB0]; f32 fB0; } BoxFrameViewMp;
extern BoxFrameViewMp mp_view_context;
extern s32 mp_hud_gui;
extern s32 mp_last_local_player_index;
extern s32 split_screen_view_index;

/* Draws the decorative frame of a box from screen row p0 to p1 and column p2 to p3 using the
   models kept in obj, with the given alpha and color. */
void box_frame_draw_mp(u8 *models, s32 alpha, u32 rgb, f32 top, f32 bottom, f32 left, f32 right) {
    u8 saved_state;
    f32 saved_fov, k, sc, ny, t, y1, x1, sz;
    u32 color;
    u8 *A;
    u8 *B;

    saved_state = func_L01_00437540();
    map_reveal_set_disabled(0);
    if (mp_hud_gui != 0) {
        saved_fov = mp_view_context.fB0;
        mp_view_context.fB0 = 0.62f;
        view_projection_setup_mp();
        k = 1.0f;
        t = (bottom - top - 26.0f) / 112.0f;
        t = t * 0.3110000193f + 0.0375000015f;
        if (mp_last_local_player_index == 1) {
            k = 1.5f;
        } else if (mp_last_local_player_index >= 2) {
            if (mp_last_local_player_index < 4) k = 2.0f;
        }
        sc = transport_last_stop() == 1 ? 0.9f : 1.0f;
        ny = -k;
        A = models + 0x50D0;
        color = (alpha << 24) | rgb;
        sz = 16.0f;
        widget3d_draw_scaled(*(void **)(A + (split_screen_view_index << 2)), left, top, color, ny, sc * k, t);
        B = models + 0x50E0;
        widget3d_draw_scaled(*(void **)(A + (split_screen_view_index << 2)), right, top, color, k, sc * k, t);
        x1 = left + sz;
        y1 = right - sz;
        t = (right - left - 150.0f) / 306.0f;
        t = t * 0.4330000281f + 0.1019999981f;
        widget3d_draw_scaled(*(void **)(B + (split_screen_view_index << 2)), x1, top, color, ny, k, t);
        widget3d_draw_scaled(*(void **)(B + (split_screen_view_index << 2)), y1, top, color, k, k, t);
        widget3d_draw_scaled(*(void **)(B + (split_screen_view_index << 2)), x1, bottom, color, ny, ny, t);
        widget3d_draw_scaled(*(void **)(B + (split_screen_view_index << 2)), y1, bottom, color, k, ny, t);
        mp_view_context.fB0 = saved_fov;
        view_projection_setup_mp();
        map_reveal_set_disabled(saved_state);
    }
}
/* localdecomp:end func_L39_00602D90 */

/* localdecomp:start func_L39_006030C8 */
extern s32 *mp_local_player_count;
extern f32 split_screen_view_widths_mp;
extern f32 mp_split_text_width_table;
extern s32 text_get(s32);
extern s32 mp_sprintf(u8 *, u8 *, ...);
extern void message_box_layout_mp(void *, s32, f32, f32, s32);

/* Formats localized text id with val into message box a1 and lays it out, centered and scaled
   for split screen. a4 is the duration, with -1 meaning 100. */
void message_box_show_id_mp(char *hud, s32 box, s32 text_id, s32 value, s32 duration) {
    f32 x;
    f32 y;
    s32 mode;
    s32 n;
    mode = 1;
    x = 255.0f;
    y = 135.0f;
    if (duration == -1) {
        duration = 100;
    }
    n = box * 0x230;
    mp_sprintf((u8 *)(hud + n + 0x4668), (u8 *)text_get(text_id), value);
    n = *mp_local_player_count;
    if (n >= 2) {
        s32 i = n - 1;
        x = (s32)(x / split_screen_view_widths_mp * (&split_screen_view_widths_mp)[i]);
        y = (s32)(y / mp_split_text_width_table * (&mp_split_text_width_table)[i]);
        mode = 0;
    }
    message_box_layout_mp(hud + (box * 0x230 + 0x45E0), mode, x, y, duration);
}
/* localdecomp:end func_L39_006030C8 */

LINKER_REMNANT("asm/levels", func_L39_00603228);
