#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/network/mp_match_hud_update.h"
#include "structs/mp_hero.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_network.h"
#include "structs/globals_ui.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_005D8E18 */
extern s32 mp_match_hud_frames_left;
__asm__(".extern D_001D7F18_sda, 4");
extern f32 D_001D7F20_sda;
__asm__(".extern D_001D7F20_sda, 4");
extern s32 D_001D7F24_sda;
__asm__(".extern D_001D7F24_sda, 4");
extern s32 *D_001D5A10_sda;
__asm__(".extern D_001D5A10_sda, 4");
extern s32 *mp_local_player_count;
__asm__(".extern D_L39_00241120, 16");
extern struct MpMatchSettings *mp_match_settings_ptr;
__asm__(".extern D_L39_00241640, 16");
extern f32 mp_hud_bar_fraction_team0;
extern f32 mp_hud_bar_fraction_team1;
extern f32 mp_hud_bar_flash_team0;
extern f32 mp_hud_bar_flash_team1;
extern char mp_match_hud_upper_initial_text[8];
extern char mp_match_hud_lower_initial_text[8];
extern char mp_hud_wide_score_format[];
extern char mp_hud_narrow_score_format[];


typedef struct {
    u8 pad0[0x1F8];
    f32 unk_1F8[2];
    u8 pad200[0x10];
    struct MpScoreTableUnk210 *unk_210;
} MpHudScoreTable;
extern MpHudScoreTable mp_score_table;

extern s32 gui_model_set_frame(s32, f32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_colour(s32, s32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_element_set_sprite(s32, s32);
extern struct MpHero *hero_local_get(s32);
extern void mp_hud_node_layout(s32 *mode, f32 *a, f32 *b, f32 *c, s32 *n0, s32 *n1);
extern void mp_hud_node_markers_draw(void);
extern s32 colour_lerp(s32, s32, f32);
extern s32 mp_sprintf(char *, char *, ...);

/* sets the two score strings and their size */
static __inline__ void setScore_005D8E18(char *fmt, f32 w, f32 h) {
    mp_sprintf(mp_match_hud_lower_initial_text, fmt, mp_score_table.unk_210->unk_08);
    mp_sprintf(mp_match_hud_upper_initial_text, fmt, mp_score_table.unk_210->unk_0C);
    gui_element_set_size(0x70018, w, h);
    gui_element_set_size(0x70019, w, h);
}

/* Per-frame update of the match HUD: lays out the elements, switches groups by player count and
   game state, colors the node markers for the viewing player's team, and updates the bars and
   the two scores. Hides the screen when `mp_match_hud_frames_left` runs out. */
void mp_match_hud_update(void) {
    s32 node_count;
    f32 marker_y;
    f32 marker_height;
    f32 marker_step;
    s32 team0_nodes;
    s32 team1_nodes;
    struct MpHero *ratchet;
    s32 i;
    s32 color;
    s32 team;
    f32 fraction;
    f32 text_width;
    f32 y_offset;
    s32 player_count;

    if (mp_match_hud_frames_left != 0) {
        gui_model_set_frame(0x70002, D_001D7F20_sda);
        gui_model_set_frame(0x70003, D_001D7F20_sda);
        gui_model_set_frame(0x70014, 0.4f);
        gui_model_set_frame(0x70013, 0.4f);
        gui_element_set_position(0x70002, 0.92f, 0.25f);
        gui_element_set_position(0x70003, 0.92f, 0.25f);
        gui_element_set_position(0x70008, 0.934f, 0.315f);
        gui_element_set_position(0x70005, 0.95f, 0.256f);
        gui_element_set_position(0x70004, 0.923000038f, 0.256f);
        gui_element_set_position(0x70007, 0.95f, 0.256f);
        gui_element_set_position(0x70006, 0.92f, 0.256f);
        gui_element_set_size(0x70008, 0.044f, 0.044f);
        gui_element_set_size(0x70005, 0.016f, 0.184f);
        gui_element_set_size(0x70004, 0.016f, 0.184f);
        gui_element_set_size(0x70007, 0.022f, 0.184f);
        gui_element_set_size(0x70006, 0.022f, 0.184f);
        gui_element_set_position(0x70009, 0.935f, 0.36f);
        gui_element_set_position(0x7000A, 0.935f, 0.36f);
        gui_element_set_position(0x70013, 0.93f, 0.2f);
        gui_element_set_position(0x70014, 0.93f, 0.2f);
        gui_element_set_position(0x70015, 0.933f, 0.265f);
        gui_element_set_position(0x70016, 0.93f, 0.13f);
        gui_element_set_position(0x70017, 0.932f, 0.210000008f);
        gui_element_set_size(0x70013, 1.0f, 1.0f);
        gui_element_set_size(0x70014, 1.0f, 1.0f);
        gui_element_set_size(0x70015, 0.044f, 0.044f);
        gui_element_set_size(0x70016, 0.05f, 0.075f);
        gui_element_set_size(0x70017, 0.05f, 0.075f);

        if (mp_match_settings_ptr != 0) {
            if (mp_match_settings_ptr->mode != 1) {
                gui_element_set_flags(0x70001, 1, 1);
                gui_element_set_flags(0x70012, 1, 0);
                gui_element_set_sprite(0x70015, 0xED33);
                player_count = *D_001D5A10_sda;
            } else {
                gui_element_set_flags(0x70012, 1, 1);
                gui_element_set_flags(0x70001, 1, 0);
                gui_element_set_sprite(0x70015, 0xED5B);
                player_count = *mp_local_player_count;
            }
            if (player_count >= 3) {
                gui_element_set_flags(0x70001, 1, 0);
                gui_element_set_flags(0x70012, 1, 0);
                gui_element_set_flags(0x7001A, 1, 1);
            }
        }

        ratchet = hero_local_get(0);
        mp_hud_node_layout(&node_count, &marker_y, &marker_height, &marker_step, &team0_nodes, &team1_nodes);
        y_offset = 0.25f;
        for (i = 0; i < 7; i++) {
            if (i < node_count) {
                gui_element_set_flags(i + 0x7000B, 1, 1);
                gui_element_set_position(i + 0x7000B, 0.887f, marker_y + y_offset);
                gui_element_set_size(i + 0x7000B, 0.02f, marker_height);
                if ((ratchet->team == 0 && i < team0_nodes) || (ratchet->team == 1 && node_count - i <= team0_nodes)) {
                    color = 0x40FF0000;
                } else if ((ratchet->team == 1 && i < team1_nodes) || (ratchet->team == 0 && node_count - i <= team1_nodes)) {
                    color = 0x400000FF;
                } else {
                    color = D_001D7F24_sda;
                }
                gui_element_set_colour(i + 0x7000B, color);
                marker_y += marker_step;
            } else {
                gui_element_set_flags(i + 0x7000B, 1, 0);
            }
        }

        team = ratchet->team;
        color = 0x40FF0000;
        if (team != 0) {
            color = 0x400000FF;
        }
        fraction = mp_score_table.unk_1F8[team];
        if (fraction > 1.0f) {
            fraction = 1.0f;
        }
        if (fraction < 0.001f) {
            fraction = 0.001f;
        }
        gui_element_set_size(0x7000A, 0.048f, fraction * 0.086f);
        gui_element_set_colour(0x7000A, color);
        if (mp_match_settings_ptr != 0 && mp_match_settings_ptr->options.variant != 0) {
            gui_element_set_flags(0x7000A, 1, 1);
        } else {
            gui_element_set_flags(0x7000A, 1, 0);
        }

        color = colour_lerp(0x40FF0000, 0x80F9C908, mp_hud_bar_flash_team0);
        fraction = mp_hud_bar_fraction_team0;
        if (fraction > 1.0f) {
            fraction = 1.0f;
        }
        if (fraction < 0.001f) {
            fraction = 0.001f;
        }
        gui_element_set_colour(0x70004, color);
        gui_element_set_size(0x70004, 0.016f, fraction * 0.184f);

        color = colour_lerp(0x400000FF, 0x8003C5FD, mp_hud_bar_flash_team1);
        fraction = mp_hud_bar_fraction_team1;
        if (fraction > 1.0f) {
            fraction = 1.0f;
        }
        if (fraction < 0.001f) {
            fraction = 0.001f;
        }
        gui_element_set_colour(0x70005, color);
        gui_element_set_size(0x70005, 0.016f, fraction * 0.184f);

        if (mp_score_table.unk_210->unk_08 >= 100 || mp_score_table.unk_210->unk_0C >= 100) {
            text_width = 0.646f;
            setScore_005D8E18(mp_hud_wide_score_format, text_width, 0.68f);
        } else {
            text_width = 0.95f;
            setScore_005D8E18(mp_hud_narrow_score_format, text_width, 1.0f);
        }
        mp_hud_node_markers_draw();
        mp_match_hud_frames_left--;
    } else {
        gui_element_set_flags(0x70000, 1, 0);
    }
}
/* localdecomp:end func_L39_005D8E18 */
