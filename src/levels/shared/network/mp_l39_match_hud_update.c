#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/shared_network_records.h"
#include "structs/globals_network.h"
#include "structs/globals_ui.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_005E0FC8 */

typedef struct MpL39ScoreTable {
    s32 unk_00;
    s32 unk_04;
    u8 pad8[0x10];
    struct MpScoreTableUnk18 unk_18[96];
    s16 unk_198[58];
    u8 *unk_20C;
    s32 *unk_210;
} MpL39ScoreTable;

extern struct MpMatchSettings *net_game_settings;
__asm__(".extern D_00241640, 16");
extern s32 *local_player_count_ptr;
extern MpL39ScoreTable mp_score_table;
extern s32 net_time[];
__asm__(".extern D_L39_0024C580, 16");
__asm__(".extern D_L39_0024C590, 16");
extern s32 mp_hud_flash_frames[2];
extern long mp_hud_flash_colours[2] __attribute__((section(".sdata")));
extern u8 mp_radar_red_score_text[] __attribute__((section(".sdata")));
extern u8 mp_radar_blue_score_text[] __attribute__((section(".sdata")));
extern u8 mp_hud_time_text[] __attribute__((section(".sdata")));
extern u8 mp_hud_team_score_format[];
extern u8 mp_hud_score_limit_format[];
extern u8 mp_hud_time_format[];
extern u8 mp_hud_time_zero_pad[];
extern u8 mp_hud_time_no_pad[];
extern u8 mp_hud_score_text[];

extern s32 gui_element_set_sprite(s32, s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_element_set_colour(s32, s32);
extern s32 gui_element_set_text(s32, void *);
extern s32 gui_context_index(void);
extern s32 mp_sprintf(u8 *, u8 *, ...);
extern void mp_hud_flash_colour(s32, long);

/* Updates the multiplayer match HUD for the game mode (settings +0x180): mode 1 shows the two
   team scores (probably Capture the Flag), mode 0 two team health bars that flash when the value
   changes (probably Siege), and other modes the player's score against a limit. Every mode shows
   the remaining match time as minutes and seconds; the timer is shown only with three or more
   local players. */
void mp_l39_match_hud_update(void)
{
    s32 mode;
    s32 context_index;
    s32 time_left;
    s32 elapsed;
    s32 minutes;
    s32 seconds;
    u8 *score_text;
    s32 score_limit;
    s32 score;
    f32 fraction_team1;
    f32 fraction_team0;

    mode = net_game_settings->mode;
    if (mode == 1) {
        MpL39ScoreTable *match = &mp_score_table;

        gui_element_set_sprite(0x3000F, 0xED5B);
        gui_element_set_position(0x30012, 0.83f, 0.08f);
        gui_element_set_position(0x30013, 0.74f, 0.08f);
        gui_element_set_position(0x30014, 0.825f, 0.062f);
        gui_element_set_position(0x30015, 0.74f, 0.062f);
        gui_element_set_size(0x30012, 0.073f, 0.055f);
        gui_element_set_size(0x30013, 0.073f, 0.055f);
        gui_element_set_size(0x30014, 0.7f, 0.75f);
        gui_element_set_size(0x30015, 0.7f, 0.75f);
        gui_element_set_flags(0x3000C, 1, 1);
        gui_element_set_flags(0x30011, 1, 0);
        gui_element_set_flags(0x30010, 1, 0);
        gui_element_set_flags(0x30012, 1, 1);
        gui_element_set_flags(0x30013, 1, 1);
        gui_element_set_flags(0x30014, 1, 1);
        gui_element_set_flags(0x30015, 1, 1);
        gui_element_set_flags(0x30017, 1, 0);
        mp_sprintf(mp_radar_red_score_text, mp_hud_team_score_format, match->unk_210[3]);
        mp_sprintf(mp_radar_blue_score_text, mp_hud_team_score_format, match->unk_210[2]);
    } else if (mode == 0) {
        MpL39ScoreTable *match;

        gui_element_set_sprite(0x3000F, 0xED33);
        match = &mp_score_table;
        if (((struct MpL39MatchHudRecord *)match->unk_20C)->unk_128 != ((struct MpL39MatchHudRecord *)match->unk_20C)->unk_148) {
            mp_hud_flash_frames[0] = 0x3C;
        }
        if (((struct MpL39MatchHudRecord *)match->unk_20C)->unk_12C != ((struct MpL39MatchHudRecord *)match->unk_20C)->unk_14C) {
            mp_hud_flash_frames[1] = 0x3C;
        }
        mp_hud_flash_colour(0, 0x60FF0000);
        mp_hud_flash_colour(1, 0x600000FF);
        fraction_team1 = ((struct MpL39MatchHudRecord *)match->unk_20C)->unk_14C / ((struct MpL39MatchHudRecord *)match->unk_20C)->unk_10C;
        fraction_team0 = ((struct MpL39MatchHudRecord *)match->unk_20C)->unk_148 / ((struct MpL39MatchHudRecord *)match->unk_20C)->unk_108;
        gui_element_set_size(0x30011, fraction_team1 * 0.18f, 0.02f);
        gui_element_set_size(0x30010, fraction_team0 * 0.18f, 0.02f);
        gui_element_set_colour(0x30010, mp_hud_flash_colours[0]);
        gui_element_set_colour(0x30011, mp_hud_flash_colours[1]);
        gui_element_set_flags(0x3000C, 1, 1);
        gui_element_set_flags(0x30011, 1, 1);
        gui_element_set_flags(0x30010, 1, 1);
        gui_element_set_flags(0x30012, 1, 0);
        gui_element_set_flags(0x30013, 1, 0);
        gui_element_set_flags(0x30014, 1, 0);
        gui_element_set_flags(0x30015, 1, 0);
        gui_element_set_flags(0x30017, 1, 0);
    } else {
        MpL39ScoreTable *match;

        gui_element_set_sprite(0x3000F, 0xED3B);
        gui_element_set_flags(0x3000C, 1, 1);
        gui_element_set_flags(0x30011, 1, 0);
        gui_element_set_flags(0x30010, 1, 0);
        gui_element_set_flags(0x30012, 1, 0);
        gui_element_set_flags(0x30013, 1, 0);
        gui_element_set_flags(0x30014, 1, 0);
        gui_element_set_flags(0x30015, 1, 0);
        gui_element_set_flags(0x30017, 1, 1);
        context_index = gui_context_index();
        match = &mp_score_table;
        score = match->unk_18[context_index].unk_00 - match->unk_198[context_index];
        score_text = mp_hud_score_text + context_index * 16;
        score_limit = net_game_settings->options.frag_limit;
        mp_sprintf(score_text, mp_hud_score_limit_format, score, score_limit);
        gui_element_set_position(0x30017, 0.78f, 0.06f);
        gui_element_set_size(0x30017, 0.6f, 0.7f);
        gui_element_set_text(0x30017, score_text);
    }
    if (*local_player_count_ptr < 3) {
        gui_element_set_flags(0x3000C, 1, 0);
    }
    elapsed = net_time[0] - mp_score_table.unk_04;
    time_left = mp_score_table.unk_00 - elapsed;
    if (time_left < 0) {
        time_left = 0;
    }
    minutes = time_left / 60000;
    seconds = time_left % 60000 / 1000;
    mp_sprintf(mp_hud_time_text, mp_hud_time_format, minutes < 10 ? mp_hud_time_zero_pad : mp_hud_time_no_pad, minutes, seconds < 10 ? mp_hud_time_zero_pad : mp_hud_time_no_pad, seconds);
    gui_element_set_text(0x30016, mp_hud_time_text);
    gui_element_set_position(0x30016, 0.77f, 0.12f);
    gui_element_set_size(0x30016, 0.55f, 0.7f);
    if (*local_player_count_ptr >= 3) {
        if (mp_score_table.unk_00 != -1) {
            gui_element_set_flags(0x30016, 1, 1);
        } else {
            gui_element_set_flags(0x30016, 1, 0);
        }
    } else {
        gui_element_set_flags(0x30016, 1, 0);
        gui_element_set_flags(0x30017, 1, 0);
    }
}
/* localdecomp:end func_L39_005E0FC8 */
