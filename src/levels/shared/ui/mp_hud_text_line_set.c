#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/mp_hud_text_line_set.h"

/* localdecomp:start func_L39_005DA870 */
typedef struct {
    /* 0x00 */ s32 v[3];
} MpHudLineTriple;
extern MpHudLineTriple mp_hud_line_element_ids;
extern MpHudLineTriple mp_hud_line_colors;
extern MpHudLineTriple mp_hud_line_highlight_colors;
extern u8 mp_scene_extra_bytes[4];
extern f32 D_001D7FA8_sda;
__asm__(".extern D_L39_00241120, 16");
extern s32 *mp_local_player_count;
extern void gui_context_select(s32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_model_set_frame(s32, f32);
extern s32 gui_element_set_sprite(s32, s32);
extern s32 gui_element_set_colour(s32, s32);
extern s32 hud_gui_movie_block_get(void);
extern s32 mp_gui_element_call_s32x2(s32, s32, s32);

/* Sets one of the HUD's three text lines: `text_id` is the text (0 hides the line), `highlight`
   picks the highlight color, `line` the line and `player` the player. A negative `text_id` hides
   the panel and shows the prompt elements instead. */
void mp_hud_text_line_set(s32 text_id, s32 highlight, s32 line, s32 player) {
    MpHudLineTriple ids = mp_hud_line_element_ids;
    MpHudLineTriple colors = mp_hud_line_colors;
    MpHudLineTriple highlight_colors = mp_hud_line_highlight_colors;
    if (player >= 0) {
        gui_context_select(player);
    }
    if (text_id < 0) {
        if (mp_scene_extra_bytes[player] == 0) {
            gui_element_set_flags(0x20014, 1, 1);
            gui_element_set_flags(0x20015, 1, 1);
            gui_element_set_flags(0x20016, 1, 1);
            if (*mp_local_player_count == 1) {
                mp_gui_element_call_s32x2(0x20004, hud_gui_movie_block_get(), 0x62);
                mp_gui_element_call_s32x2(0x20003, hud_gui_movie_block_get(), 0x63);
                gui_model_set_frame(0x20003, 1.0f);
                gui_model_set_frame(0x20004, 1.0f);
            }
            gui_element_set_flags(0x20010, 1, 0);
            gui_element_set_flags(0x20011, 1, 0);
            gui_element_set_flags(0x20012, 1, 0);
            gui_element_set_flags(0x20007, 1, 0);
            gui_element_set_flags(0x20008, 1, 0);
            gui_element_set_flags(0x20009, 1, 0);
            gui_element_set_flags(0x2000A, 1, 0);
            mp_scene_extra_bytes[player] = 1;
        }
    } else {
        gui_element_set_sprite(ids.v[line], text_id);
        if (highlight != 0) {
            gui_element_set_colour(ids.v[line], highlight_colors.v[line]);
        } else {
            gui_element_set_colour(ids.v[line], colors.v[line]);
        }
        if (text_id == 0) {
            gui_element_set_flags(ids.v[line], 1, 0);
        } else {
            if (mp_scene_extra_bytes[player] != 0) {
                gui_element_set_flags(0x20014, 1, 0);
                gui_element_set_flags(0x20015, 1, 0);
                gui_element_set_flags(0x20016, 1, 0);
                gui_element_set_flags(0x20017, 1, 0);
                gui_element_set_flags(0x20018, 1, 0);
                if (*mp_local_player_count == 1) {
                    mp_gui_element_call_s32x2(0x20004, hud_gui_movie_block_get(), 0x1F);
                    mp_gui_element_call_s32x2(0x20003, hud_gui_movie_block_get(), 0x20);
                    gui_model_set_frame(0x20003, D_001D7FA8_sda);
                    gui_model_set_frame(0x20004, D_001D7FA8_sda);
                }
                gui_element_set_flags(0x20010, 1, 1);
                gui_element_set_flags(0x20011, 1, 1);
                gui_element_set_flags(0x20012, 1, 1);
                gui_element_set_flags(0x20007, 1, 1);
                gui_element_set_flags(0x20008, 1, 1);
                gui_element_set_flags(0x20009, 1, 1);
                gui_element_set_flags(0x2000A, 1, 1);
                mp_scene_extra_bytes[player] = 0;
            }
            gui_element_set_flags(ids.v[line], 1, 1);
        }
    }
}
/* localdecomp:end func_L39_005DA870 */
