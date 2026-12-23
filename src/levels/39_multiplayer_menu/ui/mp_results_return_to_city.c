#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_results_return_to_city.h"

/* localdecomp:start func_L39_006A7928 */
__asm__(".extern D_L39_0024D760, 16");
__asm__(".extern D_L39_00247914, 16");
extern s32 **mp_lobby_context;
extern s32 *mp_menu_manager;
extern s32 mp_network_state[];
extern s32 *mp_menu_manager_sda;
extern void net_reset_room_data(void);
extern void mp_game_leave(s32);
extern void mp_channel_join(s32, s32, s32);
extern void mp_city_set_channel(s32, s32);

/* mp_results_return_to_city: Leave the game and rejoin the saved channel before opening the
 * city lobby. */
void mp_results_return_to_city(void)
{
    s32 city;

    net_reset_room_data();
    if (mp_network_state[0x174 / 4] != 0) {
        mp_menu_manager_sda[0x284 / 4] = 0x15;
    } else {
        mp_game_leave(((s32 *)mp_lobby_context)[0x3C / 4]);
        city = mp_menu_manager[0xE0 / 4];
        mp_channel_join(((s32 *)mp_lobby_context)[0x4C / 4], mp_network_state[0x78 / 4], 0);
        mp_city_set_channel(city, mp_network_state[0x78 / 4]);
        mp_menu_manager[0x284 / 4] = 0x1F;
    }
}
/* localdecomp:end func_L39_006A7928 */

/* localdecomp:start func_L39_006A79C0 */
typedef struct ResultsWidget ResultsWidget;
typedef struct {
    u8 pad0[0x1C];
    void (*setState)(ResultsWidget *, s32, s32);
    u8 pad20[0x8];
    void (*setPosition)(ResultsWidget *, f32, f32);
    void (*setScale)(ResultsWidget *, f32, f32);
    u8 pad30[0x10];
    void (*setFont)(ResultsWidget *, s32);
    void (*setTextOffset)(ResultsWidget *, s32, f32, f32);
    void (*setAlignment)(ResultsWidget *, s32, s32);
    void (*setFlags)(ResultsWidget *, s32, s32);
    u8 pad50[0xC];
    void (*setWidth)(ResultsWidget *, f32);
} ResultsWidgetMethods;
struct ResultsWidget {
    u8 pad0[0x60];
    ResultsWidgetMethods *methods;
};
typedef struct {
    u8 pad0[0x110];
    ResultsWidget *items[0x42];
} ResultsScreen;
typedef struct {
    f32 x, y, width, height;
    u32 color;
} ResultsPanel;
typedef struct {
    s32 count;
    f32 x, y, height, width;
    u32 color;
} ResultsBars;
extern u8 mp_player_settings[];
extern ResultsPanel mp_results_title_panel, mp_results_summary_panel, mp_results_caption_panel, mp_results_map_panel, mp_results_scores_panel;
extern ResultsBars mp_results_heading_bars, mp_results_row_bars, mp_results_lower_bars;
extern f32 mp_results_title_bounds[], mp_results_winner_bounds[], mp_results_time_bounds[], mp_results_caption_bounds[], mp_results_map_image_bounds[];
typedef struct {
    f32 x, y;
    f32 xs[5];
    f32 ys[5];
    f32 dy;
} ResultsLayout;
extern ResultsLayout mp_results_heading_layout, mp_results_team_layout;
extern const ResultsLayout mp_results_row_layout;
extern f32 mp_results_marker_bounds[];
extern void mp_menu_scroll_arrow_set(void *, s32, f32, f32, f32, f32, u32);
extern void mp_menu_row_bars_set(void *, s32, s32, f32, f32, f32, f32, u32);

/* mp_results_layout: (page) Position headings, team bars and the five cells in each results
 * row. */
void mp_results_layout(void *page)
{
    ResultsScreen *screen = page;
    s32 i, j, column;
    f32 y;

    mp_menu_scroll_arrow_set(screen, 0, mp_results_title_panel.x, mp_results_title_panel.y, mp_results_title_panel.width, mp_results_title_panel.height, mp_results_title_panel.color);
    screen->items[0]->methods->setPosition(screen->items[0], mp_results_title_bounds[0], mp_results_title_bounds[1]);
    screen->items[0]->methods->setScale(screen->items[0], mp_results_title_bounds[2], mp_results_title_bounds[3]);
    screen->items[0]->methods->setFlags(screen->items[0], 0x40, 1);
    screen->items[0]->methods->setAlignment(screen->items[0], 3, 3);
    screen->items[0]->methods->setState(screen->items[0], 1, 0);
    mp_menu_scroll_arrow_set(screen, 1, mp_results_summary_panel.x, mp_results_summary_panel.y, mp_results_summary_panel.width, mp_results_summary_panel.height, mp_results_summary_panel.color);
    mp_menu_row_bars_set(screen, 0, mp_results_heading_bars.count, mp_results_heading_bars.x, mp_results_heading_bars.y, mp_results_heading_bars.height, mp_results_heading_bars.width, mp_results_heading_bars.color);
    screen->items[1]->methods->setPosition(screen->items[1], mp_results_winner_bounds[0], mp_results_winner_bounds[1]);
    screen->items[1]->methods->setScale(screen->items[1], mp_results_winner_bounds[2], mp_results_winner_bounds[3]);
    screen->items[1]->methods->setFont(screen->items[1], 1);
    screen->items[1]->methods->setFlags(screen->items[1], 0x40, 1);
    screen->items[1]->methods->setAlignment(screen->items[1], 3, 3);
    screen->items[1]->methods->setState(screen->items[1], 1, 0);
    screen->items[1]->methods->setTextOffset(screen->items[1], 1, mp_results_winner_bounds[2], 0.0f);
    screen->items[2]->methods->setPosition(screen->items[2], mp_results_time_bounds[0], mp_results_time_bounds[1]);
    screen->items[2]->methods->setScale(screen->items[2], mp_results_time_bounds[2], mp_results_time_bounds[3]);
    screen->items[2]->methods->setFont(screen->items[2], 1);
    screen->items[2]->methods->setFlags(screen->items[2], 0x40, 1);
    screen->items[2]->methods->setAlignment(screen->items[2], 3, 3);
    screen->items[2]->methods->setState(screen->items[2], 1, 0);
    mp_menu_scroll_arrow_set(screen, 2, mp_results_caption_panel.x, mp_results_caption_panel.y, mp_results_caption_panel.width, mp_results_caption_panel.height, mp_results_caption_panel.color);
    screen->items[3]->methods->setPosition(screen->items[3], mp_results_caption_bounds[0], mp_results_caption_bounds[1]);
    screen->items[3]->methods->setScale(screen->items[3], mp_results_caption_bounds[2], mp_results_caption_bounds[3]);
    screen->items[3]->methods->setFlags(screen->items[3], 0x40, 1);
    mp_menu_scroll_arrow_set(screen, 3, mp_results_map_panel.x, mp_results_map_panel.y, mp_results_map_panel.width, mp_results_map_panel.height, mp_results_map_panel.color);
    screen->items[4]->methods->setPosition(screen->items[4], mp_results_map_image_bounds[0], mp_results_map_image_bounds[1]);
    screen->items[4]->methods->setScale(screen->items[4], mp_results_map_image_bounds[2], mp_results_map_image_bounds[3]);
    screen->items[4]->methods->setState(screen->items[4], 1, 0);
    mp_menu_scroll_arrow_set(screen, 4, mp_results_scores_panel.x, mp_results_scores_panel.y, mp_results_scores_panel.width, mp_results_scores_panel.height, mp_results_scores_panel.color);
    mp_menu_row_bars_set(screen, 1, mp_results_row_bars.count, mp_results_row_bars.x, mp_results_row_bars.y, mp_results_row_bars.height, mp_results_row_bars.width, mp_results_row_bars.color);
    mp_menu_row_bars_set(screen, 2, mp_results_lower_bars.count, mp_results_lower_bars.x, mp_results_lower_bars.y, mp_results_lower_bars.height, mp_results_lower_bars.width, mp_results_lower_bars.color);

    for (i = 0; i < 5; i++) {
        /* Language 3 has separate coordinates for the two header lines. */
        if (mp_player_settings[0xB7] == 3) {
            {
                ResultsWidget *item = screen->items[0x15 + i];
                f32 x = mp_results_team_layout.xs[i];
                f32 y = mp_results_team_layout.x;
                item->methods->setPosition(item, x, y);
            }
            {
                ResultsWidget *item = screen->items[0x15 + i];
                f32 x = mp_results_team_layout.ys[i];
                f32 y = mp_results_team_layout.y;
                item->methods->setScale(item, x, y);
            }
        } else {
            {
                ResultsWidget *item = screen->items[0x15 + i];
                f32 x = mp_results_heading_layout.xs[i];
                f32 y = mp_results_heading_layout.x;
                item->methods->setPosition(item, x, y);
            }
            {
                ResultsWidget *item = screen->items[0x15 + i];
                f32 x = mp_results_heading_layout.ys[i];
                f32 y = mp_results_heading_layout.y;
                item->methods->setScale(item, x, y);
            }
        }
        screen->items[0x15 + i]->methods->setFont(screen->items[0x15 + i], 1);
        screen->items[0x15 + i]->methods->setFlags(screen->items[0x15 + i], 0x40, 1);
        screen->items[0x15 + i]->methods->setAlignment(screen->items[0x15 + i], 1, 3);
        screen->items[0x15 + i]->methods->setState(screen->items[0x15 + i], 1, 0);
    }

    y = mp_results_marker_bounds[1];
    for (i = 0; i < 8; i++) {
        screen->items[5 + i]->methods->setPosition(screen->items[5 + i], mp_results_marker_bounds[0], y);
        screen->items[5 + i]->methods->setScale(screen->items[5 + i], mp_results_marker_bounds[2], mp_results_marker_bounds[3]);
        screen->items[5 + i]->methods->setState(screen->items[5 + i], 0, 0);
        screen->items[13 + i]->methods->setPosition(screen->items[13 + i], mp_results_marker_bounds[0], y);
        screen->items[13 + i]->methods->setScale(screen->items[13 + i], mp_results_marker_bounds[2] * 0.7f, mp_results_marker_bounds[3] * 0.7f);
        screen->items[13 + i]->methods->setState(screen->items[13 + i], 0, 0);
        y += mp_results_marker_bounds[5];
    }

    for (j = 0; j < 8; j++) {
        for (i = 0; i < 5; i++) {
            if (i == 0) {
                screen->items[0x1A + j * 5]->methods->setWidth(screen->items[0x1A + j * 5], 0.2f);
                screen->items[0x1A + j * 5]->methods->setTextOffset(screen->items[0x1A + j * 5], 1, 0.2f, 0.0f);
            }
            screen->items[0x1A + j * 5 + i]->methods->setPosition(screen->items[0x1A + j * 5 + i], mp_results_row_layout.xs[i], mp_results_row_layout.x + mp_results_row_layout.dy * (f32)j);
            screen->items[0x1A + j * 5 + i]->methods->setScale(screen->items[0x1A + j * 5 + i], mp_results_row_layout.ys[i], mp_results_row_layout.y);
            screen->items[0x1A + j * 5 + i]->methods->setFont(screen->items[0x1A + j * 5 + i], 1);
            screen->items[0x1A + j * 5 + i]->methods->setFlags(screen->items[0x1A + j * 5 + i], 0x40, 1);
            screen->items[0x1A + j * 5 + i]->methods->setAlignment(screen->items[0x1A + j * 5 + i], 1, 3);
            screen->items[0x1A + j * 5 + i]->methods->setState(screen->items[0x1A + j * 5 + i], 1, 0);
        }
    }
}
/* localdecomp:end func_L39_006A79C0 */

/* localdecomp:start func_L39_006A8138 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct ResultsWidget8 ResultsWidget8;
typedef struct {
    u8 pad0[0x1C];
    void (*setState)(ResultsWidget8 *, s32, s32);
    u8 pad20[0x4];
    void (*setText)(ResultsWidget8 *, s32);
} ResultsWidgetMethods7;
struct ResultsWidget8 {
    u8 pad0[0x60];
    ResultsWidgetMethods7 *methods;
};
typedef struct {
    u8 pad0[0x11C];
    ResultsWidget8 *rematchButton;
    u8 pad120[0x470 - 0x120];
    s32 inviter;
    u8 canOfferRematch;
    u8 pad475[3];
    s32 rematchWorld;
} ResultsRematchButtonData;
extern s32 mp_network_state[];
extern s32 **mp_lobby_context;
extern f32 mp_results_rematch_bounds[];
extern u8 mp_results_empty_text[];
extern void mp_menu_set_footer_left(void *, void *);
extern void *text_get(s32);
extern void mp_menu_select_item(void *, s32, s32);
extern void mp_menu_highlight_set(void *, s32, f32, f32, s32, s32, f32, f32, f32, f32);

/* mp_results_rematch_prompt: (page) Update the footer and highlight according to host status
 * and pending rematch offers. */
void mp_results_rematch_prompt(void *page)
{
    ResultsRematchButtonData *screen = page;
    ResultsWidgetMethods7 *methods;
    s32 accountId;

    if (mp_network_state[0x174 / 4] == 0 &&
        (mp_network_state[0x170 / 4] != 0 || ((u8 *)mp_network_state)[0x168] != 0)) {
        screen->canOfferRematch = 1;
    } else {
        screen->canOfferRematch = 0;
        mp_menu_set_footer_left(screen, mp_results_empty_text);
    }
    if (mp_network_state[0x174 / 4] != 0) {
        return;
    }
    accountId = *mp_lobby_context[0x30 / 4];
    if (((u8 *)mp_network_state)[0x168] != 0 && screen->rematchWorld < 0) {
        methods = screen->rematchButton->methods;
        methods->setText(screen->rematchButton, (s32)text_get(0x1297));
        if (screen->inviter == -1 || accountId == screen->inviter) {
            screen->rematchButton->methods->setState(screen->rematchButton, 3, 0);
            mp_menu_select_item(screen, 3, 0);
            mp_menu_highlight_set(screen, 0, mp_results_rematch_bounds[0], mp_results_rematch_bounds[1], 3, 3, mp_results_rematch_bounds[2], mp_results_rematch_bounds[3], 0.026f, 0.25f);
            mp_menu_set_footer_left(screen, text_get(0x124));
        } else {
            screen->rematchButton->methods->setState(screen->rematchButton, 2, 0);
        }
    } else {
        methods = screen->rematchButton->methods;
        methods->setText(screen->rematchButton, (s32)text_get(0xF8C));
        if (screen->rematchWorld != -1) {
            screen->rematchButton->methods->setState(screen->rematchButton, 3, 0);
            mp_menu_select_item(screen, 3, 0);
            mp_menu_highlight_set(screen, 0, mp_results_rematch_bounds[0], mp_results_rematch_bounds[1], 3, 3, mp_results_rematch_bounds[2], mp_results_rematch_bounds[3], 0.026f, 0.25f);
        } else {
            screen->rematchButton->methods->setState(screen->rematchButton, 2, 0);
            mp_menu_highlight_set(screen, 0, 2.0f, 2.0f, 3, 3, mp_results_rematch_bounds[2], mp_results_rematch_bounds[3], 0.026f, 0.25f);
            mp_menu_set_footer_left(screen, mp_results_empty_text);
        }
    }
}
/* localdecomp:end func_L39_006A8138 */

/* localdecomp:start func_L39_006A83B8 */
__asm__(".extern D_L39_00241640_006A83B8, 16");
typedef struct ResultsWidget11 ResultsWidget11;
typedef struct {
    u8 pad0[0x1C];
    void (*setState)(ResultsWidget11 *, s32, s32);
    u8 pad20[0x4];
    void (*setText)(ResultsWidget11 *, char *);
    u8 pad28[0x10];
    void (*setScale)(ResultsWidget11 *, f32, f32);
    u8 pad3C[0x14];
    void (*setColor)(ResultsWidget11 *, u32);
    u8 pad54[0x64];
    void (*setEditText)(ResultsWidget11 *, char *);
    u8 padBC[0x20];
    s32 (*setImage)(ResultsWidget11 *, s32);
} ResultsWidgetMethods10;
struct ResultsWidget11 {
    u8 pad0[0x60];
    ResultsWidgetMethods10 *methods;
};
typedef struct {
    u8 pad0[0x24];
    s32 clanId;
} ResultsClanIdData;
typedef struct {
    u8 pad0[0x110];
    ResultsWidget11 *items[0x42];
    u8 pad218[0x2A8 - 0x218];
    char names[8][0x10];
    u8 pad328[0x450 - 0x328];
    s32 order[8];
    u8 pad470[0x484 - 0x470];
    s32 mode;
    s32 displayState;
} ResultsScreen13;
typedef struct {
    s16 kills;
    s16 deaths;
} ResultsCombat;
typedef struct {
    u8 pad0[0x120];
    s32 teams[8];
    ResultsCombat stats[8];
    u8 modeStat[8];
    u8 pad168[8];
    u8 captures[8];
    u8 returns[8];
    f32 contributions[8];
    f32 teamTotals[2];
    s32 winningTeam;
    u8 pad1AC[0xC];
    s16 suicides[8];
    u8 pad1C8[0x808 - 0x1C8];
    s32 ruleSet;
    s32 mode;
    u8 pad810[4];
    s32 elapsedMs;
    s32 resultType;
    u8 pad81C[0x828 - 0x81C];
    s32 teamFlag;
} ResultsTeamsData;
extern ResultsTeamsData mp_results_block;
extern u8 mp_menu_language_index[];
__asm__(".extern D_L39_00240400, 16");
extern s32 mp_previous_level_mp;
typedef struct {
    u8 pad0[0xE0];
    s16 clientIds[8];
    u8 padF0[0x150 - 0xF0];
    s32 accountIds[8];
} ResultsClientIdsData;
extern ResultsClientIdsData *mp_match_settings_ptr;
extern ResultsClientIdsData *mp_match_settings_ptr_006A83B8;
extern s32 **mp_lobby_context_006A83B8;
__asm__(".extern D_L39_002488C0_006A83B8, 4");
extern char mp_results_empty_text_006A83B8[] __attribute__((section(".sdata")));
extern char mp_results_winner_format[];
extern char mp_results_time_format[];
extern char mp_results_seconds_pad[];
extern char mp_results_number_format[];
extern char mp_results_percent_format[];
extern void mp_menu_set_title(void *, s32);
extern void mp_menu_set_footer_right(void *, s32);
extern void mp_results_sort(void *);
extern void music_play_random_mp(s32, s32, s32);
extern s32 mp_clan_refresh(void *, s32);
extern void *mp_strcpy(void *, void *);
extern s32 mp_sprintf(char *, char *, ...);
extern s32 mp_strlen(char *);
extern s32 mp_results_account_stats(s32, s32);
extern s32 mp_team_name_get(s32);
extern u32 team_color_rgba(s32);
extern u8 *mp_clan_find_by_id(void *, s32, s32);
extern s32 func_001321C8(f32);

/* mp_results_populate: (page) Sort the players and display the winner, elapsed time, team
 * colors and mode-specific scores. */
void mp_results_populate(void *page)
{
    ResultsScreen13 *screen = page;
    u8 label[0x20];
    char summary[0x40];
    s32 i;
    s32 slot;
    s32 player;
    s32 localSlot;
    s32 ruleSet;
    s32 j;
    s32 elapsedMs, mins, secs;
    s32 mapId;
    char *title;
    f32 total;
    f32 unit;
    f32 percent;

    mp_menu_set_title(screen, (s32)text_get(0x11F5));
    mp_menu_set_footer_right(screen, (s32)text_get(0xCD5));
    mp_results_sort(screen);
    screen->displayState = 0;
    screen->mode = mp_results_block.mode;
    ruleSet = mp_results_block.ruleSet;
    localSlot = -1;
    for (slot = 0; slot < 8; slot++) {
        if (mp_match_settings_ptr->clientIds[slot] == mp_network_state[2]) {
            localSlot = slot;
            break;
        }
    }
    if (mp_results_block.winningTeam == -1) {
        music_play_random_mp(0, 0, 0x400);
    } else if (localSlot >= 0 && mp_results_block.teams[localSlot] == mp_results_block.winningTeam) {
        music_play_random_mp(2, 2, 0x400);
    } else {
        music_play_random_mp(3, 3, 0x400);
    }

    if (mp_network_state[0x174 / 4] == 0) {
        mp_clan_refresh((void *)mp_lobby_context[0x38 / 4], 0);
        mp_strcpy(label, (u8 *)mp_network_state + 0xBE);
        j = 0x11;
        while (label[j] == ' ') {
            j--;
        }
        label[j + 1] = 0;
        screen->items[0]->methods->setEditText(screen->items[0], label);
    }

    if (mp_results_block.winningTeam == -1) {
        mp_strcpy(summary, text_get(0xF3A));
    } else {
        if (screen->mode == 2 && mp_results_block.teamFlag == 0) {
            mp_strcpy(label, screen->names[mp_results_block.winningTeam]);
        } else if (ruleSet == 2) {
            ResultsClanIdData *account = 0;
            for (player = 0; player < 8; player++) {
                if (mp_results_block.teams[player] == mp_results_block.winningTeam) {
                    account = (ResultsClanIdData *)mp_results_account_stats((s32)screen, player);
                    break;
                }
            }
            if (account == 0 || account->clanId < 0) {
                title = (char *)mp_team_name_get(mp_results_block.winningTeam);
            } else {
                u8 *clan = mp_clan_find_by_id((void *)mp_lobby_context_006A83B8[0x38 / 4],
                                          mp_match_settings_ptr_006A83B8->accountIds[player], account->clanId);
                if (clan != 0) {
                    mp_strcpy(label, clan + 0x20);
                    goto done;
                }
                title = (char *)mp_team_name_get(mp_results_block.winningTeam);
            }
            mp_strcpy(label, title);
          done:;
        } else {
            mp_strcpy(label, (char *)mp_team_name_get(mp_results_block.winningTeam));
        }
        mp_sprintf(summary, mp_results_winner_format, label, text_get(0x1334));
    }
    screen->items[1]->methods->setText(screen->items[1], summary);

    elapsedMs = mp_results_block.elapsedMs;
    mins = elapsedMs / 60000;
    secs = elapsedMs % 60000 / 1000;
    mp_sprintf(summary, mp_results_time_format, text_get(0x1100), mins, secs < 10 ? mp_results_seconds_pad : (char *)mp_results_empty_text, secs);
    total = 0.0f;
    screen->items[2]->methods->setEditText(screen->items[2], summary);

    mapId = mp_previous_level_mp;
    if (mapId >= 0x32) {
        mapId -= 10;
    }
    if (mapId >= 0x32) {
        mapId = 0x31;
    }
    if (mapId < 0x28) {
        mapId = 0x28;
    }
    screen->items[4]->methods->setImage(screen->items[4], mapId + 7);

    if (screen->mode == 0) {
        for (j = 0; j < 8; j++) {
            if (mp_results_block.teams[j] == mp_results_block.winningTeam) {
                total += mp_results_block.contributions[j];
            }
        }
        if (total <= 0.0f) {
            total = 1.0f;
        }
        if (mp_results_block.resultType == 1) {
            f32 teamTotal = total + 5.0f;
            if (teamTotal < mp_results_block.teamTotals[mp_results_block.winningTeam]) {
                teamTotal = mp_results_block.teamTotals[mp_results_block.winningTeam];
            }
            total = teamTotal;
        }
    }

    unit = 1.0f;
    screen->items[0x15]->methods->setEditText(screen->items[0x15], text_get(0x1332));
    screen->items[0x16]->methods->setEditText(screen->items[0x16], text_get(0x1336));
    screen->items[0x17]->methods->setEditText(screen->items[0x17], text_get(0x1337));
    screen->items[0x19]->methods->setScale(screen->items[0x19], unit, unit);
    if (screen->mode == 1) {
        screen->items[0x18]->methods->setEditText(screen->items[0x18], text_get(0x1B73));
        title = text_get(0x1765);
        screen->items[0x19]->methods->setEditText(screen->items[0x19], title);
    } else if (screen->mode == 2) {
        screen->items[0x18]->methods->setEditText(screen->items[0x18], (char *)mp_results_empty_text);
        screen->items[0x19]->methods->setEditText(screen->items[0x19], (char *)mp_results_empty_text);
    } else if (screen->mode == 0) {
        screen->items[0x18]->methods->setEditText(screen->items[0x18], text_get(0xF37));
        screen->items[0x19]->methods->setEditText(screen->items[0x19], text_get(0x133D));
        if (mp_menu_language_index[0] == 2) {
            screen->items[0x19]->methods->setScale(screen->items[0x19], 0.725f, unit);
        } else if (mp_menu_language_index[0] == 5) {
            screen->items[0x19]->methods->setScale(screen->items[0x19], 0.7f, 0.9f);
        }
    }

    for (i = 0; i < 8; i++) {
        s32 index = screen->order[i];
        char *name = screen->names[index];
        if (mp_strlen(name) == 0) {
            continue;
        }
        screen->items[5 + i]->methods->setState(screen->items[5 + i], 1, 0);
        screen->items[13 + i]->methods->setState(screen->items[13 + i], 1, 0);
        screen->items[13 + i]->methods->setColor(screen->items[13 + i], team_color_rgba(mp_results_block.teams[index]));
        screen->items[0x1A + i * 5]->methods->setEditText(screen->items[0x1A + i * 5], name);
        mp_sprintf(label, mp_results_number_format, mp_results_block.stats[index].kills - mp_results_block.suicides[index]);
        screen->items[0x1B + i * 5]->methods->setEditText(screen->items[0x1B + i * 5], label);
        mp_sprintf(label, mp_results_number_format, mp_results_block.stats[index].deaths);
        screen->items[0x1C + i * 5]->methods->setEditText(screen->items[0x1C + i * 5], label);
        if (screen->mode == 1) {
            mp_sprintf(label, mp_results_number_format, mp_results_block.captures[index]);
            screen->items[0x1D + i * 5]->methods->setEditText(screen->items[0x1D + i * 5], label);
            mp_sprintf(label, mp_results_number_format, mp_results_block.returns[index]);
            screen->items[0x1E + i * 5]->methods->setEditText(screen->items[0x1E + i * 5], label);
        } else if (screen->mode == 2) {
            screen->items[0x1D + i * 5]->methods->setEditText(screen->items[0x1D + i * 5], mp_results_empty_text_006A83B8);
            screen->items[0x1E + i * 5]->methods->setEditText(screen->items[0x1E + i * 5], mp_results_empty_text_006A83B8);
        } else if (screen->mode == 0) {
            mp_sprintf(label, mp_results_number_format, mp_results_block.modeStat[index]);
            screen->items[0x1D + i * 5]->methods->setEditText(screen->items[0x1D + i * 5], label);
            if (mp_results_block.teams[index] == mp_results_block.winningTeam) {
                percent = mp_results_block.contributions[index] / total;
                percent *= 100.0f;
            } else {
                percent = mp_results_block.contributions[index] / mp_results_block.teamTotals[mp_results_block.teams[index]];
                percent *= 100.0f;
            }
            if (percent > 100.0f) {
                percent = 100.0f;
            }
            if (percent < 0.0f) {
                percent = 0.0f;
            }
            mp_sprintf(label, mp_results_percent_format, func_001321C8(percent));
            screen->items[0x1E + i * 5]->methods->setEditText(screen->items[0x1E + i * 5], label);
        }
    }
}
/* localdecomp:end func_L39_006A83B8 */
