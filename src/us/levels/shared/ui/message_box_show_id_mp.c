#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `message_box_show_id_mp` in src/levels/shared/ui/box_frame_draw_mp.c.
 * Constants changed from PAL to NTSC-U: 100 -> 120.
 */
/* localdecomp:start func_L39_006009C8 */
extern s32 *mp_local_player_count_us;
extern f32 split_screen_view_widths_mp_us;
extern f32 mp_split_text_width_table_us;
extern s32 text_get_us(s32);
extern s32 mp_sprintf_us(u8 *, u8 *, ...);
extern void text_path_follower_init_us(void *, s32, f32, f32, s32);

/* Formats localized text id with val into message box a1 and lays it out, centered and scaled for
   split screen. a4 is the duration, with -1 meaning 120. */
void message_box_show_id_mp_us(char *a0, s32 a1, s32 id, s32 val, s32 a4) {
    f32 x;
    f32 y;
    s32 flag;
    s32 n;
    flag = 1;
    x = 255.0f;
    y = 135.0f;
    if (a4 == -1) {
        a4 = 120;
    }
    n = a1 * 0x230;
    mp_sprintf_us((a0 + n + 0x4668), (u8 *)text_get_us(id), val);
    n = *mp_local_player_count_us;
    if (n >= 2) {
        s32 i = n - 1;
        x = (s32)(x / split_screen_view_widths_mp_us * (&split_screen_view_widths_mp_us)[i]);
        y = (s32)(y / mp_split_text_width_table_us * (&mp_split_text_width_table_us)[i]);
        flag = 0;
    }
    text_path_follower_init_us(a0 + (a1 * 0x230 + 0x45E0), flag, x, y, a4);
}
/* localdecomp:end func_L39_006009C8 */
