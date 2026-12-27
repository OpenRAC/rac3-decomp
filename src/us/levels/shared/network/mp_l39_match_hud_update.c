#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/shared_network_records.h"
#include "structs/globals_ui.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_005DEA20 */
typedef struct H_005E0FC8 {
    s16 a;
    s16 b;
} H_005E0FC8;

typedef struct MpL39ScoreTable {
    s32 unk_00;
    s32 unk_04;
    u8 pad8[0x10];
    H_005E0FC8 unk_18[96];
    s16 unk_198[58];
    u8 *unk_20C;
    s32 *unk_210;
} MpL39ScoreTable;

extern struct MpMatchSettings *mp_match_settings_ptr_us;
__asm__(".extern D_L39_002417C0, 16");
extern s32 *mp_local_player_count_us;
extern MpL39ScoreTable D_L39_00352A40;
extern s32 net_time_us[];
__asm__(".extern D_L39_0024C680, 16");
__asm__(".extern D_L39_0024C690, 16");
extern s32 mp_hud_flash_frames_us[2];
extern long mp_hud_flash_colours_us[2] __attribute__((section(".sdata")));
extern u8 mp_radar_red_score_text_us[] __attribute__((section(".sdata")));
extern u8 mp_radar_blue_score_text_us[] __attribute__((section(".sdata")));
extern u8 mp_hud_time_text_us[] __attribute__((section(".sdata")));
extern u8 mp_hud_team_score_format_us[];
extern u8 mp_hud_score_limit_format_us[];
extern u8 mp_hud_time_format_us[];
extern u8 mp_hud_time_zero_pad_us[];
extern u8 mp_hud_time_no_pad_us[];
extern u8 mp_hud_score_text_us[];

extern s32 gui_element_set_sprite(s32, s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_element_set_colour(s32, s32);
extern s32 gui_element_set_text(s32, void *);
extern s32 gui_context_index(void);
extern s32 mp_sprintf_us(u8 *, u8 *, ...);
extern void mp_hud_flash_colour(s32, long);

/* Updates the multiplayer match HUD for the game mode (settings +0x180): mode 1 shows the two
   team scores (probably Capture the Flag), mode 0 two team health bars that flash when the value
   changes (probably Siege), and other modes the player's score against a limit. Every mode shows
   the remaining match time as minutes and seconds; the timer is shown only with three or more
   local players. */
void mp_l39_match_hud_update_us(void)
{
    s32 mode;
    s32 i;
    s32 t;
    s32 e;
    s32 mn;
    s32 sc;
    u8 *buf;
    s32 c;
    s32 d;
    f32 vol11;
    f32 vol10;

    mode = mp_match_settings_ptr_us->mode;
    if (mode == 1) {
        MpL39ScoreTable *g = &D_L39_00352A40;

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
        mp_sprintf_us(mp_radar_red_score_text_us, mp_hud_team_score_format_us, g->unk_210[3]);
        mp_sprintf_us(mp_radar_blue_score_text_us, mp_hud_team_score_format_us, g->unk_210[2]);
    } else if (mode == 0) {
        MpL39ScoreTable *g;

        gui_element_set_sprite(0x3000F, 0xED33);
        g = &D_L39_00352A40;
        if (((struct MpL39MatchHudRecord *)g->unk_20C)->unk_128 != ((struct MpL39MatchHudRecord *)g->unk_20C)->unk_148) {
            mp_hud_flash_frames_us[0] = 0x3C;
        }
        if (((struct MpL39MatchHudRecord *)g->unk_20C)->unk_12C != ((struct MpL39MatchHudRecord *)g->unk_20C)->unk_14C) {
            mp_hud_flash_frames_us[1] = 0x3C;
        }
        mp_hud_flash_colour(0, 0x60FF0000);
        mp_hud_flash_colour(1, 0x600000FF);
        vol11 = ((struct MpL39MatchHudRecord *)g->unk_20C)->unk_14C / ((struct MpL39MatchHudRecord *)g->unk_20C)->unk_10C;
        vol10 = ((struct MpL39MatchHudRecord *)g->unk_20C)->unk_148 / ((struct MpL39MatchHudRecord *)g->unk_20C)->unk_108;
        gui_element_set_size(0x30011, vol11 * 0.18f, 0.02f);
        gui_element_set_size(0x30010, vol10 * 0.18f, 0.02f);
        gui_element_set_colour(0x30010, mp_hud_flash_colours_us[0]);
        gui_element_set_colour(0x30011, mp_hud_flash_colours_us[1]);
        gui_element_set_flags(0x3000C, 1, 1);
        gui_element_set_flags(0x30011, 1, 1);
        gui_element_set_flags(0x30010, 1, 1);
        gui_element_set_flags(0x30012, 1, 0);
        gui_element_set_flags(0x30013, 1, 0);
        gui_element_set_flags(0x30014, 1, 0);
        gui_element_set_flags(0x30015, 1, 0);
        gui_element_set_flags(0x30017, 1, 0);
    } else {
        MpL39ScoreTable *g;

        gui_element_set_sprite(0x3000F, 0xED3B);
        gui_element_set_flags(0x3000C, 1, 1);
        gui_element_set_flags(0x30011, 1, 0);
        gui_element_set_flags(0x30010, 1, 0);
        gui_element_set_flags(0x30012, 1, 0);
        gui_element_set_flags(0x30013, 1, 0);
        gui_element_set_flags(0x30014, 1, 0);
        gui_element_set_flags(0x30015, 1, 0);
        gui_element_set_flags(0x30017, 1, 1);
        i = gui_context_index();
        g = &D_L39_00352A40;
        d = g->unk_18[i].a - g->unk_198[i];
        buf = mp_hud_score_text_us + i * 16;
        c = mp_match_settings_ptr_us->options.frag_limit;
        mp_sprintf_us(buf, mp_hud_score_limit_format_us, d, c);
        gui_element_set_position(0x30017, 0.78f, 0.06f);
        gui_element_set_size(0x30017, 0.6f, 0.7f);
        gui_element_set_text(0x30017, buf);
    }
    if (*mp_local_player_count_us < 3) {
        gui_element_set_flags(0x3000C, 1, 0);
    }
    e = net_time_us[0] - D_L39_00352A40.unk_04;
    t = D_L39_00352A40.unk_00 - e;
    if (t < 0) {
        t = 0;
    }
    mn = t / 60000;
    sc = t % 60000 / 1000;
    mp_sprintf_us(mp_hud_time_text_us, mp_hud_time_format_us, mn < 10 ? mp_hud_time_zero_pad_us : mp_hud_time_no_pad_us, mn, sc < 10 ? mp_hud_time_zero_pad_us : mp_hud_time_no_pad_us, sc);
    gui_element_set_text(0x30016, mp_hud_time_text_us);
    gui_element_set_position(0x30016, 0.77f, 0.12f);
    gui_element_set_size(0x30016, 0.55f, 0.7f);
    if (*mp_local_player_count_us >= 3) {
        if (D_L39_00352A40.unk_00 != -1) {
            gui_element_set_flags(0x30016, 1, 1);
        } else {
            gui_element_set_flags(0x30016, 1, 0);
        }
    } else {
        gui_element_set_flags(0x30016, 1, 0);
        gui_element_set_flags(0x30017, 1, 0);
    }
}
/* localdecomp:end func_L39_005DEA20 */
