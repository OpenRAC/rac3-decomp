#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/mp_scoreboard_start.h"
#include "structs/mp_hero.h"
#include "structs/shared_render_records.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/shared_hero_records.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"
#include "structs/mp_match.h"

/* declared by functions of L39_005DED10.c, which this file was cut from */
extern void gui_element_set_flags(int, int, int);
extern void gui_element_set_flags(s32, s32, s32);
extern void mp_scoreboard_hide(void);

/* localdecomp:start func_L39_005DF060 */
extern u8 mp_scoreboard_open;
extern void func_L01_004D2110_005DF060(s32);
extern void gui_l01_container_create(s32);
extern s32 gui_container_create(s32);
extern s32 gui_create_text(s32);
extern s32 text_get(s32);
extern s32 gui_element_set_text(s32, s32);
extern s32 gui_element_set_colour(s32, s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_slot_assign(s32, s32);
extern void gui_screen_set_state(s32, s32);
/* Start callback of the multiplayer scoreboard: creates the column headings, sixteen rows of
   three texts and the respawn message, then hides it. */
void mp_scoreboard_start(s32 screen) {
    s32 i;
    s32 id;
    mp_scoreboard_open = 1;
    func_L01_004D2110_005DF060(1);
    gui_l01_container_create(0x60000);
    gui_container_create(0x60001);
    gui_container_create(0x60002);
    gui_container_create(0x60003);
    gui_container_create(0x60004);

    gui_create_text(0x60005);
    gui_element_set_flags(0x60005, 1, 0);
    gui_element_set_flags(0x60005, 0x40, 1);
    gui_element_set_flags(0x60005, 0x2000, 1);
    gui_element_set_text(0x60005, text_get(0x1332));
    gui_element_set_colour(0x60005, 0x8066CCFF);
    gui_element_set_position(0x60005, 0.28f, 0.25f);
    gui_container_add(0x60001, 0x60005);

    gui_create_text(0x60006);
    gui_element_set_flags(0x60006, 1, 0);
    gui_element_set_flags(0x60006, 0x40, 1);
    gui_element_set_flags(0x60006, 0x2000, 1);
    gui_element_set_text(0x60006, text_get(0x1336));
    gui_element_set_colour(0x60006, 0x8066CCFF);
    gui_element_set_position(0x60006, 0.62f, 0.25f);
    gui_container_add(0x60001, 0x60006);

    gui_create_text(0x60007);
    gui_element_set_flags(0x60007, 1, 0);
    gui_element_set_flags(0x60007, 0x40, 1);
    gui_element_set_flags(0x60007, 0x2000, 1);
    gui_element_set_text(0x60007, text_get(0x1337));
    gui_element_set_colour(0x60007, 0x8066CCFF);
    gui_element_set_position(0x60007, 0.83f, 0.25f);
    gui_container_add(0x60001, 0x60007);

    for (i = 0; i < 16; i++) {
        gui_create_text(i + 0x60008);
        gui_element_set_flags(i + 0x60008, 1, 0);
        gui_element_set_flags(i + 0x60008, 0x40, 1);
        gui_element_set_flags(i + 0x60008, 0x2000, 1);
        gui_element_set_colour(i + 0x60008, 0x8066CCFF);
        gui_container_add(0x60002, i + 0x60008);

        gui_create_text(i + 0x60018);
        gui_element_set_flags(i + 0x60018, 1, 0);
        gui_element_set_flags(i + 0x60018, 0x40, 1);
        gui_element_set_flags(i + 0x60018, 0x2000, 1);
        gui_element_set_colour(i + 0x60018, 0x8066CCFF);
        gui_container_add(0x60003, i + 0x60018);

        gui_create_text(i + 0x60028);
        gui_element_set_flags(i + 0x60028, 1, 0);
        gui_element_set_flags(i + 0x60028, 0x40, 1);
        gui_element_set_flags(i + 0x60028, 0x2000, 1);
        gui_element_set_colour(i + 0x60028, 0x8066CCFF);
        gui_container_add(0x60004, i + 0x60028);
    }

    gui_create_text(0x60038);
    gui_element_set_flags(0x60038, 1, 0);
    gui_element_set_flags(0x60038, 0x40, 1);
    gui_element_set_text(0x60038, text_get(0x12A5));
    gui_element_set_colour(0x60038, 0x8066CCFF);
    gui_element_set_position(0x60038, 0.5f, 0.8438f);
    gui_container_add(0x60001, 0x60038);

    gui_container_add(0x60000, 0x60001);
    gui_container_add(0x60000, 0x60002);
    gui_container_add(0x60000, 0x60003);
    gui_container_add(0x60000, 0x60004);
    gui_slot_assign(0x18, 0x60000);
    gui_screen_set_state(screen, 1);
    mp_scoreboard_hide();
    func_L01_004D2110_005DF060(0);
}
/* localdecomp:end func_L39_005DF060 */

/* localdecomp:start func_L39_005DF510 */
typedef struct PlayerRow PlayerRow;
typedef struct {
    u8 pad0[0x18];
    s16 a[8][2];
    u8 pad1[0x10];
    u8 b[8];
    u8 c[8];
    u8 pad2[0x198 - 0x58];
    s16 d[8];
} MpScoreTable;
extern struct MpMatchSettings *mp_match_settings_ptr;
__asm__(".extern D_L39_00241640, 16");
extern u8 *mp_player_objects[] __attribute__((section(".sdata")));
extern MpScoreTable mp_score_table;
extern s32 mp_team_name_get(s32);
/* Builds the scoreboard: one row per active player, grouped into a list per team sorted by the
   difference of the two scores, with team totals. Teams are ordered by the first score, ties
   going to the lower second score. Returns the number of teams. */
s32 mp_scoreboard_sort_teams(TeamRow *a, PlayerRow *b) {
    struct MpMatchSettings *settings = (struct MpMatchSettings *)mp_match_settings_ptr;
    s32 flag = 0;
    s32 count = 0;
    s32 i, j, k, player_count;
    if (settings != 0) {
        flag = settings->mode == 1;
    }
    for (i = 0; i < 8; i++) {
        if (mp_player_objects[i] != 0) {
            b[count].text = (u8 *)settings + i * 16;
            b[count].unk_18 = 0;
            if (flag) {
                b[count].unk_08 = mp_score_table.c[i];
                b[count].unk_04 = mp_score_table.b[i];
            } else {
                b[count].unk_08 = mp_score_table.a[i][1];
                b[count].unk_04 = mp_score_table.a[i][0] - mp_score_table.d[i];
            }
            b[count].unk_10 = i;
            b[count].unk_14 = ((struct HeroCountWeaponKillMpPlayerObjects *)mp_player_objects[i])->unk_2548;
            b[count].unk_0C = b[count].unk_04 - b[count].unk_08;
            count++;
        }
        a[i].unk_14 = 0;
        a[i].team = -1;
    }
    player_count = count;
    count = 0;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < player_count; j++) {
            if (b[j].unk_14 == i) {
                PlayerRow *entry;
                if (a[count].unk_14 == 0) {
                    a[count].text = (void *)mp_team_name_get(i);
                    a[count].unk_14 = &b[j];
                    a[count].unk_08 = b[j].unk_08;
                    a[count].unk_04 = b[j].unk_04;
                    a[count].unk_0C = b[j].unk_0C;
                    a[count].team = i;
                } else {
                    entry = a[count].unk_14;
                    a[count].unk_08 += b[j].unk_08;
                    a[count].unk_04 += b[j].unk_04;
                    if (entry->unk_0C < b[j].unk_0C) {
                        b[j].unk_18 = entry;
                        a[count].unk_14 = &b[j];
                    } else {
                        for (; entry->unk_18 != 0 && entry->unk_18->unk_0C >= b[j].unk_0C; entry = entry->unk_18) ;
                        b[j].unk_18 = entry->unk_18;
                        entry->unk_18 = &b[j];
                    }
                }
            }
        }
        if (a[count].unk_14 != 0) {
            count++;
        }
    }
    for (i = 1; i < count; i++) {
        TeamRow t = a[i];
        k = i;
        while (k > 0 && (a[k - 1].unk_04 < t.unk_04 || (a[k - 1].unk_04 == t.unk_04 && t.unk_08 < a[k - 1].unk_08))) {
            a[k] = a[k - 1];
            k--;
        }
        if (k != i) {
            a[k] = t;
        }
    }
    return count;
}
/* localdecomp:end func_L39_005DF510 */

/* localdecomp:start func_L39_005DF8F8 */
typedef s32 (*Fn3_005DF8F8)(s32, s32, s32);

extern s32 mp_scoreboard_timer[2];
__asm__(".extern D_001D8208_sda, 8");
extern u8 mp_scoreboard_expired[8];
__asm__(".extern D_001D8218_sda, 8");
extern char mp_scoreboard_score_format_sda[4];
__asm__(".extern D_001D8228_sda, 4");
extern u8 mp_scoreboard_respawn_text_enabled[] __attribute__((section(".sdata")));
extern u8 hero_value_decode_table[];
extern char mp_scoreboard_respawn_format[];
extern char mp_scoreboard_score_format[];
extern char mp_scoreboard_respawn_text[][64];
extern char mp_scoreboard_score_text[][10];
extern char mp_scoreboard_team_second_score_text[][10];
extern s32 *mp_local_player_count;
__asm__(".extern D_L39_00241120, 16");

extern s32 gui_context_index(void);
extern s32 gui_screen_get_state_mp(void *);
extern s32 mp_scoreboard_screen_get(s32);
extern struct MpHero *hero_local_get(s32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 team_color_rgba(s32);
extern s32 mp_sprintf(char *, char *, ...);
extern s32 func_001321C8(f32);

/* Update callback of the multiplayer scoreboard: runs its visibility timer, shows the respawn
   countdown or prompt, then fills the team and player rows, highlighting the viewing player's
   own row in green. */
void mp_scoreboard_update(void) {
    DecodeBuffer buf;
    TeamRow teams[8];
    PlayerRow players[8];
    s32 context;
    s32 draw_state = 0;
    struct MpHero *ratchet;
    s32 row;
    s32 team_count = 0;
    s32 i = 0;
    f32 row_y;
    f32 name_offset;
    f32 text_y;
    f32 row_height;
    PlayerRow *player_row = 0;

    context = gui_context_index();
    if (mp_scoreboard_timer[context] != 0) {
        mp_scoreboard_timer[context]--;
    } else {
        mp_scoreboard_hide();
        mp_scoreboard_expired[context] = 1;
    }
    if (mp_scoreboard_expired[context] != 0) {
        return;
    }
    draw_state = gui_screen_get_state_mp((void *)mp_scoreboard_screen_get(context));
    if (draw_state != 1) {
        return;
    }
    ratchet = hero_local_get(context);
    if (mp_match_settings_ptr != 0) {
        s32 t = mp_match_settings_ptr->mode;
        if (t == 2) {
            gui_element_set_text(0x60006, text_get(0x1336));
            gui_element_set_text(0x60007, text_get(0x1337));
        } else if (t == draw_state) {
            gui_element_set_text(0x60006, text_get(0x1B73));
            gui_element_set_text(0x60007, text_get(0x1B74));
        }
    }
    if (mp_scoreboard_respawn_text_enabled[context] != 0) {
        u32 x;
        {
            u8 *q = &ratchet->state;
            s32 k, m, ii, nn;
            u8 *d;
            if (*q == 0) {
                x = 0;
            } else {
                nn = *q;
                k = ((u32)q - nn) & 7;
                m = nn + 1;
                d = buf.b;
                for (ii = 0; ii < 40; ii += 5) {
                    *d++ = hero_value_decode_table[m + ((k + ii) & 7) * 255];
                }
                buf.w[0] ^= (u32)q;
                buf.w[1] ^= buf.w[0];
                x = buf.w[1];
            }
        }
        if ((x ^ 0x90) == 0) {
            u16 v;
            ((Fn3_005DF8F8)gui_element_set_flags)(0x60038, 1, 1);
            {
                u8 *q = ratchet->unk_31C;
                s32 k, m, ii, nn;
                u32 a, b;
                u8 *d;
                if (*q == 0) {
                    v = 0;
                } else {
                    nn = *q;
                    k = ((u32)q - nn) & 7;
                    m = nn + 1;
                    d = buf.b;
                    for (ii = 0; ii < 24; ii += 3) {
                        *d++ = hero_value_decode_table[m + ((k + ii) & 7) * 255];
                    }
                    a = buf.w[0] ^ (u32)q;
                    b = buf.w[1] ^ a;
                    buf.w[0] = a;
                    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
                    v = buf.h[2];
                }
            }
            if ((s16)v <= 0) {
                gui_element_set_text(0x60038, text_get(0x12A5));
                { s32 d = *mp_local_player_count; if (d >= 3) gui_element_set_size(0x60038, 0.6f, 0.6f); else if (d >= 2) gui_element_set_size(0x60038, 0.8f, 0.8f); else gui_element_set_size(0x60038, 1.0f, 1.0f); }
            } else {
                s32 r;
                char *out;
                {
                    u8 *q = ratchet->unk_31C;
                    s32 k, m, ii, nn;
                    u32 a, b;
                    u8 *d;
                    if (*q == 0) {
                        v = 0;
                    } else {
                        nn = *q;
                        k = ((u32)q - nn) & 7;
                        m = nn + 1;
                        d = buf.b;
                        for (ii = 0; ii < 24; ii += 3) {
                            *d++ = hero_value_decode_table[m + ((k + ii) & 7) * 255];
                        }
                        a = buf.w[0] ^ (u32)q;
                        b = buf.w[1] ^ a;
                        buf.w[0] = a;
                        buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
                        v = buf.h[2];
                    }
                }
                out = mp_scoreboard_respawn_text[context];
                r = func_001321C8((f32)(s16)v / 50.0f);
                mp_sprintf(out, mp_scoreboard_respawn_format, r, text_get(0x12BD));
                gui_element_set_text(0x60038, (s32)out);
                { s32 d = *mp_local_player_count; if (d >= 3) gui_element_set_size(0x60038, 0.6f, 0.6f); else if (d >= 2) gui_element_set_size(0x60038, 0.8f, 0.8f); else gui_element_set_size(0x60038, 1.0f, 1.0f); }
            }
        } else {
            ((Fn3_005DF8F8)gui_element_set_flags)(0x60038, 1, 0);
        }
    } else {
        ((Fn3_005DF8F8)gui_element_set_flags)(0x60038, 1, 0);
    }

    gui_element_set_position(0x60005, 0.28f, 0.25f);
    row_y = 0.06f;
    row = 0;
    gui_element_set_position(0x60006, 0.62f, 0.25f);
    name_offset = 0.0f;
    gui_element_set_position(0x60007, 0.83f, 0.25f);
    ((Fn3_005DF8F8)gui_element_set_flags)(0x60005, 1, 1);
    ((Fn3_005DF8F8)gui_element_set_flags)(0x60006, 1, 1);
    ((Fn3_005DF8F8)gui_element_set_flags)(0x60007, 1, 1);
    team_count = mp_scoreboard_sort_teams(teams, players);
    if (mp_match_settings_ptr->options.team_play != 0) {
        name_offset = 0.13f;
    }
    for (i = 0; i < team_count; i++) {
        player_row = teams[i].unk_14;
        if (mp_match_settings_ptr->options.team_play != 0) {
            s32 a = 0x60008 + row;
            s32 b = 0x60018 + row;
            mp_sprintf(mp_scoreboard_score_text[row], mp_scoreboard_score_format_sda, teams[i].unk_04);
            text_y = row_y + 0.25f;
            mp_sprintf(mp_scoreboard_team_second_score_text[row], mp_scoreboard_score_format_sda, teams[i].unk_08);
            gui_element_set_text(a, (s32)teams[i].text);
            gui_element_set_text(b, (s32)mp_scoreboard_score_text[row]);
            gui_element_set_text(0x60028 + row, (s32)mp_scoreboard_team_second_score_text[row]);
            ((Fn3_005DF8F8)gui_element_set_flags)(a, 0x200, 1);
            ((Fn3_005DF8F8)gui_element_set_flags)(a, 0x400, 0);
            gui_element_set_position(a, 0.28f - name_offset, text_y);
            gui_element_set_position(b, 0.62f, text_y);
            gui_element_set_position(0x60028 + row, 0.83f, text_y);
            ((Fn3_005DF8F8)gui_element_set_flags)(a, 1, 1);
            ((Fn3_005DF8F8)gui_element_set_flags)(b, 1, 1);
            ((Fn3_005DF8F8)gui_element_set_flags)(0x60028 + row, 1, 1);
            {
                s32 colour = team_color_rgba(teams[i].team);
                gui_element_set_colour(a, colour);
                gui_element_set_colour(b, colour);
                gui_element_set_colour(0x60028 + row, colour);
            }
            row_height = 0.04f;
            row_y += row_height;
            row++;
        }
        for (; player_row != 0; player_row = player_row->unk_18) {
            s32 a = 0x60008 + row;
            s32 b = 0x60018 + row;
            s32 c = 0x60028 + row;
            mp_sprintf(mp_scoreboard_score_text[row], mp_scoreboard_score_format, player_row->unk_04);
            text_y = row_y + 0.25f;
            mp_sprintf(mp_scoreboard_score_text[row + 16], mp_scoreboard_score_format, player_row->unk_08);
            gui_element_set_text(a, (s32)player_row->text);
            gui_element_set_text(b, (s32)mp_scoreboard_score_text[row]);
            gui_element_set_text(c, (s32)mp_scoreboard_score_text[row + 16]);
            gui_element_set_position(a, 0.28f, text_y);
            gui_element_set_position(b, 0.62f, text_y);
            gui_element_set_position(c, 0.83f, text_y);
            ((Fn3_005DF8F8)gui_element_set_flags)(a, 0x200, 1);
            ((Fn3_005DF8F8)gui_element_set_flags)(a, 0x400, 1);
            ((Fn3_005DF8F8)gui_element_set_flags)(a, 1, 1);
            ((Fn3_005DF8F8)gui_element_set_flags)(b, 1, 1);
            ((Fn3_005DF8F8)gui_element_set_flags)(c, 1, 1);
            if (player_row->unk_10 == ratchet->player_index) {
                gui_element_set_colour(a, 0x8000FF00);
                gui_element_set_colour(b, 0x8000FF00);
                gui_element_set_colour(c, 0x8000FF00);
            } else {
                gui_element_set_colour(a, 0x8066CCFF);
                gui_element_set_colour(b, 0x8066CCFF);
                gui_element_set_colour(c, 0x8066CCFF);
            }
            row_height = 0.04f;
            row_y += row_height;
            row++;
        }
    }
    for (i = row; i < 16; i++) {
        ((Fn3_005DF8F8)gui_element_set_flags)(0x60008 + i, 1, 0);
        ((Fn3_005DF8F8)gui_element_set_flags)(0x60018 + i, 1, 0);
        ((Fn3_005DF8F8)gui_element_set_flags)(0x60028 + i, 1, 0);
    }
}
/* localdecomp:end func_L39_005DF8F8 */
