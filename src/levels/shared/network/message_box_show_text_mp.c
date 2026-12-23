#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00603230 */
__asm__(".extern D_L39_00241120, 16");
__asm__(".extern D_L39_00241140, 16");
__asm__(".extern D_L39_00241150, 16");
extern s32 *mp_local_player_count;
extern f32 split_screen_view_widths_mp[] __attribute__((section(".sdata")));
extern f32 mp_split_text_width_table[] __attribute__((section(".sdata")));
extern char *mp_strncpy(char *, const char *, s32);
extern void message_box_layout_mp(void *, s32, f32, f32, s32);

/* Copies a string into message box a1 and lays it out, centered and scaled for split screen. a3
   is the duration, with -1 meaning 150. */
void message_box_show_text_mp(char *hud, s32 box, char *text, s32 duration) {
    f32 x = 255.0f;
    f32 y = 135.0f;
    s32 mode;
    s32 duration_used = 150;
    s32 n;
    n = box * 0x230;
    if (duration != -1) {
        duration_used = duration;
    }
    mp_strncpy(hud + n + 0x4668, text, 0xFE);
    mode = 1;
    n = *mp_local_player_count;
    if (n >= 2) {
        n--;
        x = (s32)(x / split_screen_view_widths_mp[0] * split_screen_view_widths_mp[n]);
        y = (s32)(y / mp_split_text_width_table[0] * mp_split_text_width_table[n]);
        mode = 0;
    }
    message_box_layout_mp(hud + (box * 0x230 + 0x45E0), mode, x, y, duration_used);
}
/* localdecomp:end func_L39_00603230 */
