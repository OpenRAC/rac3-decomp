#include "common.h"
#include "version.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/network/mp_stats_fill_choices.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/shared_gameplay_records.h"
#include "structs/globals_network.h"

typedef void (*FnVt_006C7F08)(void *, s32, s32);

/* localdecomp:start func_L39_006C69C0 */
extern struct MpStatsDefinitions mp_stats_definitions_006C69C0[][25];
extern char mp_stats_missing_label[];
extern f32 D_001DDFFC_sda;
extern f32 D_001DE000_sda;
extern f32 D_001DDF60_sda;
extern f32 D_001DDF58_sda;
extern f32 D_001DDF10_sda;
extern s32 text_get();
__asm__(".extern D_001DDFFC_sda, 4");
__asm__(".extern D_001DE000_sda, 4");
__asm__(".extern D_001DDF60_sda, 4");
__asm__(".extern D_001DDF58_sda, 4");
__asm__(".extern D_001DDF10_sda, 4");

void mp_menu_row_bars_set(void *, s32, s32, u32, f32, f32, f32, f32);
typedef struct StatsWidget StatsWidget;
typedef struct {
    u8 pad[0x6C];
    void (*setChoices)(StatsWidget *, s32, char **);
    u8 pad2[0x94 - 0x70];
    void (*setScale)(StatsWidget *, f32);
} StatsWidgetMethods;
struct StatsWidget {
    /* 0x00 */ u8 pad[0x60];
    /* 0x60 */ StatsWidgetMethods *methods;
};

/*
 * List up to 25 stat labels and fit the bars to 13 visible rows. A tab of -1 reuses the current
 * category.
 */
void mp_stats_fill_choices(struct MpMainMenuInputItem *screen, s32 tab) {
    char *names[25];
    s32 count;
    s32 i;
    s32 lastRow;

    if (tab == -1) {
        tab = screen->unk_D4C;
    }
    count = 0;
    for (i = 0; i < 25 && mp_stats_definitions_006C69C0[tab][i].stat_id != 0; i++) {
        if (mp_stats_definitions_006C69C0[tab][i].text_id != 0) {
            names[i] = (char *)text_get(mp_stats_definitions_006C69C0[tab][i].text_id);
        } else {
            names[i] = mp_stats_missing_label;
        }
        count++;
    }
    (*(StatsWidget **)&screen->unk_12C)->methods->setChoices(screen->unk_12C, count, names);
    if (tab == 6) {
        (*(StatsWidget **)&screen->unk_12C)->methods->setScale(screen->unk_12C, D_001DDFFC_sda);
    } else {
        (*(StatsWidget **)&screen->unk_12C)->methods->setScale(screen->unk_12C, BY_VERSION(D_001DE000_sda, D_001DE000_sda, 0.7f));
    }
    lastRow = count - 1;
    if (lastRow >= 13) {
        lastRow = 12;
    }
    mp_menu_row_bars_set(screen, 0, lastRow, 0x332299DE, D_001DDF58_sda, 0.265f, D_001DDF10_sda, D_001DDF60_sda - 0.035f);
}
/* localdecomp:end func_L39_006C69C0 */

/* localdecomp:start func_L39_006C6B30 */
typedef struct StatsWidget5 StatsWidget5;
typedef struct {
    u8 pad0[0x1C];
    s32 (*setState)(StatsWidget5 *, s32, s32);
    u8 pad20[0x88 - 0x20];
    void (*setSelection)(StatsWidget5 *, s32);
    u8 pad8C[0xB8 - 0x8C];
    void (*setEditText)(StatsWidget5 *, u8 *);
} StatsWidgetMethods4;
struct StatsWidget5 {
    u8 pad0[0x60];
    StatsWidgetMethods4 *methods;
};

__asm__(".extern D_001DDF3C_sda, 4");
extern f32 D_001DDF3C_sda;
__asm__(".extern D_001DDF44_sda, 4");
extern f32 D_001DDF44_sda;
__asm__(".extern D_001DDF4C_sda, 4");
extern f32 D_001DDF4C_sda;
__asm__(".extern D_001DDF54_sda, 4");
extern f32 D_001DDF54_sda;
__asm__(".extern D_001DDF58_sda, 4");
__asm__(".extern D_001DDF5C_sda, 4");
extern f32 D_001DDF5C_sda;
__asm__(".extern D_001DDF60_sda, 4");
__asm__(".extern D_001DDF64_sda, 4");
extern f32 D_001DDF64_sda;
__asm__(".extern D_001DDF68_sda, 4");
extern f32 D_001DDF68_sda;
__asm__(".extern D_001DDF6C_sda, 4");
extern f32 D_001DDF6C_sda;
__asm__(".extern D_001DDF70_sda, 4");
extern f32 D_001DDF70_sda;
__asm__(".extern D_001DDF74_sda, 4");
extern f32 D_001DDF74_sda;
__asm__(".extern D_001DDFBC_sda, 4");
extern f32 D_001DDFBC_sda;
__asm__(".extern D_001DDFC0_sda, 4");
extern f32 D_001DDFC0_sda;
__asm__(".extern D_001DDFC8_sda, 4");
extern f32 D_001DDFC8_sda;
__asm__(".extern D_001DDFD0_sda, 4");
extern f32 D_001DDFD0_sda;
__asm__(".extern D_001DDFD4_sda, 4");
extern f32 D_001DDFD4_sda;
__asm__(".extern D_001DDFE0_sda, 4");
extern f32 D_001DDFE0_sda;
__asm__(".extern D_001DDFE4_sda, 4");
extern f32 D_001DDFE4_sda;
__asm__(".extern D_001DDFF0_sda, 4");
extern f32 D_001DDFF0_sda;
__asm__(".extern D_001DDFF4_sda, 4");
extern f32 D_001DDFF4_sda;
__asm__(".extern D_001DE008_sda, 8");
extern s32 mp_stats_tab_labels[] __attribute__((section(".sdata")));
__asm__(".extern D_001DE054_sda, 4");
extern f32 D_001DE054_sda;
__asm__(".extern D_001DE058_sda, 4");
extern f32 D_001DE058_sda;
__asm__(".extern D_001DE05C_sda, 4");
extern f32 D_001DE05C_sda;
__asm__(".extern D_001DE060_sda, 4");
extern f32 D_001DE060_sda;

extern void mp_stats_hide_rows(void *);
extern void mp_stats_enable_rows(void *);
extern void mp_menu_scroll_arrow_set(void *, s32, f32, f32, f32, f32, u32);
extern void mp_menu_row_text_set(void *, s32, u32, f32, f32, f32, f32);

typedef struct {
    u8 pad0[0x110];
    StatsWidget5 *items[7]; /* 0x110 */
    StatsWidget5 *statList, *statTitle, *label, *categoryTitle, *tabTitle, *rangeLabel, *scoreLabel, *rankLabel;
    u8 pad14C[0x19C - 0x14C];
    StatsWidget5 *categoryPanel, *listPanel;
    u8 pad1A4[0xB64 - 0x1A4];
    s32 statIndex; /* 0xB64 */
    u8 padB68[0xD4C - 0xB68];
    s32 tab; /* 0xD4C */
    s32 lastTab; /* 0xD50 */
} StatsScreen;


/*
 * Use mode 0 for category buttons and mode 1 for the stat list. Show the results panel only when
 * requested. Control flow, calls, args, float/$gp loads all line up.
 */
void mp_stats_set_layout(StatsScreen *screen, s32 mode, s32 showRanks) {
    s32 i;

    if (mode == 0) {
        for (i = 0; i <= screen->lastTab; i++) {
            screen->items[i]->methods->setState(screen->items[i], 3, 0);
        }
        screen->categoryTitle->methods->setState(screen->categoryTitle, 1, 0);
        screen->categoryPanel->methods->setState(screen->categoryPanel, 1, 0);
        screen->listPanel->methods->setState(screen->listPanel, 1, 0);
        screen->statList->methods->setState(screen->statList, 0, 0);
        mp_stats_hide_rows(screen);
        screen->statTitle->methods->setState(screen->statTitle, 0, 0);
        screen->rangeLabel->methods->setState(screen->rangeLabel, 0, 0);
        screen->rankLabel->methods->setState(screen->rankLabel, 0, 0);
        screen->scoreLabel->methods->setState(screen->scoreLabel, 0, 0);
        screen->tabTitle->methods->setState(screen->tabTitle, 0, 0);
        mp_menu_scroll_arrow_set(screen, 0, D_001DDF58_sda, D_001DDF3C_sda, D_001DDF60_sda, D_001DDF44_sda, 0x332299DE);
        mp_menu_row_bars_set(screen, 0, 5, 0x332299DE, D_001DDF58_sda, D_001DDFBC_sda, D_001DDFC0_sda, D_001DDF60_sda - 0.035f);
        mp_menu_scroll_arrow_set(screen, 1, D_001DDF58_sda, D_001DDF4C_sda, D_001DDF60_sda, D_001DDF54_sda, 0x332299DE);
        mp_menu_scroll_arrow_set(screen, 2, D_001DDF68_sda, D_001DDF6C_sda, D_001DDF70_sda, D_001DDF74_sda, 0x332299DE);
        mp_menu_row_bars_set(screen, 3, 0, 0x332299DE, D_001DE054_sda, D_001DE058_sda, D_001DE05C_sda, D_001DE060_sda);
        mp_menu_row_text_set(screen, 0, 0x331465B7, D_001DDF58_sda, D_001DDFF0_sda, D_001DDFF4_sda, D_001DDF60_sda - 0.02f);
        mp_menu_row_text_set(screen, 1, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    } else if (mode == 1) {
        StatsWidgetMethods4 *methods;

        for (i = 0; i <= screen->lastTab; i++) {
            screen->items[i]->methods->setState(screen->items[i], 0, 0);
        }
        screen->categoryTitle->methods->setState(screen->categoryTitle, 0, 0);
        screen->categoryPanel->methods->setState(screen->categoryPanel, 0, 0);
        screen->statList->methods->setState(screen->statList, 3, 0);
        if (showRanks) {
            mp_stats_enable_rows(screen);
            screen->listPanel->methods->setState(screen->listPanel, 0, 0);
            screen->statTitle->methods->setState(screen->statTitle, 1, 0);
            screen->rangeLabel->methods->setState(screen->rangeLabel, 1, 0);
            screen->rankLabel->methods->setState(screen->rankLabel, 1, 0);
            screen->scoreLabel->methods->setState(screen->scoreLabel, 1, 0);
        } else {
            mp_stats_hide_rows(screen);
            screen->listPanel->methods->setState(screen->listPanel, 1, 0);
            screen->statTitle->methods->setState(screen->statTitle, 0, 0);
            screen->rangeLabel->methods->setState(screen->rangeLabel, 0, 0);
            screen->rankLabel->methods->setState(screen->rankLabel, 0, 0);
            screen->scoreLabel->methods->setState(screen->scoreLabel, 0, 0);
        }
        screen->tabTitle->methods->setState(screen->tabTitle, 1, 0);
        methods = screen->tabTitle->methods;
        methods->setEditText(screen->tabTitle, (u8 *)text_get(mp_stats_tab_labels[screen->tab]));
        mp_menu_scroll_arrow_set(screen, 0, D_001DDF58_sda, D_001DDF5C_sda, D_001DDF60_sda, D_001DDF64_sda, 0x332299DE);
        mp_menu_scroll_arrow_set(screen, 1, D_001DDF58_sda, D_001DDF5C_sda, D_001DDF60_sda, D_001DDF64_sda, 0x332299DE);
        mp_menu_scroll_arrow_set(screen, 2, D_001DDF68_sda, D_001DDF6C_sda, D_001DDF70_sda, D_001DDF74_sda, 0x332299DE);
        if (showRanks) {
            mp_menu_row_text_set(screen, 0, 0x331465B7, D_001DDF68_sda, D_001DDFD0_sda, D_001DDFD4_sda, D_001DDF70_sda - 0.02f);
            mp_menu_row_bars_set(screen, 3, 9, 0x332299DE, D_001DDF68_sda, D_001DE058_sda, D_001DDFC8_sda, D_001DDF70_sda - 0.035f);
        } else {
            mp_menu_row_text_set(screen, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
            mp_menu_row_bars_set(screen, 3, 0, 0x332299DE, D_001DE054_sda, D_001DE058_sda, D_001DE05C_sda, D_001DE060_sda);
        }
        mp_menu_row_text_set(screen, 1, 0x331465B7, D_001DDF58_sda, D_001DDFE0_sda, D_001DDFE4_sda, D_001DDF60_sda - 0.02f);
        mp_stats_fill_choices(screen, -1);
        screen->statList->methods->setSelection(screen->statList, screen->statIndex);
    }
}
/* localdecomp:end func_L39_006C6B30 */

/* localdecomp:start func_L39_006C7128 */
typedef void (*FnP_006C7128)(void *, void *);
typedef void (*FnI_006C7128)(void *, s32);
typedef struct {
    /* 0x00 */ s32 words[0x23];
} StatsWordsRef;
typedef struct {
    /* 0x00 */ char *text;
    /* 0x04 */ s32 count;
} StatsTextData;
typedef struct StatsWidget10 StatsWidget10;
typedef struct {
    /* 0x00 */ u8 pad[0x50];
    /* 0x50 */ void (*setColor)(StatsWidget10 *, s32);
} StatsWidgetMethods9;
struct StatsWidget10 {
    /* 0x00 */ u8 pad[0x60];
    /* 0x60 */ StatsWidgetMethods9 *methods;
};
typedef struct {
    /* 0x000 */ u8 pad[0x110];
    /* 0x110 */ StatsWidget10 *items[0x296];
} StatsTable;
extern void *mp_lobby_services[] __attribute__((section(".sdata")));
extern struct MpNetworkState mp_network_state[];
extern char mp_stats_score_text[];
extern char mp_stats_own_score_text[0x28] __attribute__((section(".sdata")));
extern char mp_stats_own_rank_text[0x28] __attribute__((section(".sdata")));
extern char mp_stats_range_label_text[0x100] __attribute__((section(".sdata")));
extern char mp_stats_own_score_format[];
extern char mp_stats_own_rank_format[];
extern char mp_stats_range_first_format[];
extern char mp_stats_range_format[];
extern s32 D_001DDF0C_sda;
extern StatsTextData D_001E1C50_sda;

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ s32 unk_1C;
} MpStatsFillChoicesUnk08;

typedef struct {
    /* 0x000 */ u8 pad_00[0x148];
    /* 0x148 */ s32 unk_148;
} MpStatsFillChoicesRecord;

typedef struct {
    /* 0x000 */ u8 pad_00[0x2BC];
    /* 0x2BC */ s32 account_id;
    /* 0x2C0 */ u8 pad_2C0[0x38];
    /* 0x2F8 */ s32 unk_2F8;
} MpStatsFillChoicesScreen;


__asm__(".extern D_001E1C50_sda, 8");
s32 text_get(s32);
s32 mp_strlen(s32);
s32 mp_sprintf(char *, const char *, ...);
s32 mp_ladder_request_page(u8 *, s32, s32, s32);
u8 *mp_ladder_get_position(u8 *, s32, s32, s32);
s32 mp_ladder_read_stats(u8 *, s32, s32, void *);
void text_to_utf8_n(StatsTextData *, s32, s32);
void mp_stats_fill_column(u8 *, s32, s32, void *);
void mp_stats_clear_column(u8 *, s32);
void mp_stats_set_row_state(u8 *, s32);
s32 mp_stats_current_row(u8 *);
void mp_stats_select_row(u8 *, s32);
void mp_stats_format_value(struct MpStatsScreen *, char *, s32, s32);

/*
 * Request a page and the local rank once, then wait for a new revision. Display up to ten players
 * and highlight the local account and buddies.
 */
void mp_stats_refresh_players(struct MpStatsScreen *screen) {
    char score[0x20];
    char *names[12];
    char *scores[12];
    char *emptyLabel;
    struct MpStatsRefreshPlayersStats *stats = ((struct MpClanInvitesInputMpLobbyServices *)mp_lobby_services[0])->stats;
    struct MpStatsRefreshPlayersBuddies *page;
    struct MpStatsRefreshPlayersBuddies *buddies;
    struct MpStatsRefreshPlayersRank *rank;
    s32 row;
    s32 i;
    s32 scoreIndex;
    s32 *values;
    struct MpNetworkState *session;

    if (screen->unk_2AC == 1) {
        if (stats->unk_08) {
            return;
        }
        if (!screen->unk_2B4) {
            /* Keep the query outstanding until the list revision changes. */
            screen->unk_2B4 = 1;
            mp_ladder_request_page((u8 *)stats, screen->stat_id, 1, screen->first_rank);
            session = (struct MpNetworkState *)mp_network_state;
            screen->unk_2B0 = stats->unk_10;
            rank = (struct MpStatsRefreshPlayersRank *)mp_ladder_get_position((u8 *)stats, session->account, screen->stat_id, 1);
            if (rank) {
                screen->unk_BAC = rank->unk_20;
                screen->rank = rank->rank;
            }
            screen->unk_2AC = 0;
        }
    }
    if (stats->unk_08 || !screen->unk_2B4 || stats->unk_10 == screen->unk_2B0) {
        return;
    }
    page = 0;
    if (stats->ladder && stats->unk_04 >= 0) {
        page = (struct MpStatsRefreshPlayersBuddies *)((u8 *)stats + (stats->unk_04 * 12 + 0x68));
    }
    screen->unk_2B4 = 0;
    values = (s32 *)(screen->unk_BB8);
    if (screen->unk_BB4 == 0) {
        if (mp_ladder_read_stats((u8 *)stats, mp_network_state->account, 0, values)) {
            screen->unk_BB4 = 1;
        }
    }
    if (screen->unk_BB4) {
        mp_stats_format_value(screen, score, *(s32 *)((u8 *)values + (screen->stat_id << 2)), screen->rank);
        mp_sprintf(mp_stats_own_score_text, mp_stats_own_score_format, text_get(0x1940), score);
        mp_sprintf(mp_stats_own_rank_text, mp_stats_own_rank_format, text_get(0x1941), screen->rank);
        ((FnP_006C7128)((void **)(*(StatsWidget10 **)&screen->unk_144)->methods)[0xB8 / 4])(screen->unk_144, mp_stats_own_score_text);
        ((FnP_006C7128)((void **)(*(StatsWidget10 **)&screen->unk_148)->methods)[0xB8 / 4])(screen->unk_148, mp_stats_own_rank_text);
    }
    if (!page || stats->unk_10 == screen->unk_2B0) {
        return;
    }
    screen->unk_2B0 = stats->unk_10;
    if ((screen->count = page->count) == 0 && screen->first_rank == 1) {
        s32 emptyText;
        screen->unk_B60 = 0;
        emptyLabel = (char *)text_get(0x1328);
        emptyText = text_get(0x1328);
        text_to_utf8_n(&D_001E1C50_sda, emptyText, mp_strlen(text_get(0x1328)));
        emptyLabel = (char *)&D_001E1C50_sda;
        mp_stats_fill_column((u8 *)screen, 0, 1, &emptyLabel);
        mp_stats_clear_column((u8 *)screen, 1);
        mp_stats_set_row_state((u8 *)screen, 2);
        return;
    }
    screen->unk_B60 = 1;
    if (screen->count > 10) {
        screen->count = 10;
    }
    row = mp_stats_current_row((u8 *)screen);
    buddies = ((struct MpClanInvitesInputMpLobbyServices *)mp_lobby_services[0])->buddies;
    if (screen->count - 1 < row) {
        row = 0;
    }
    for (i = 0; i < screen->count; i++) {
        struct MpStatsRefreshPlayersRecord *record = (struct MpStatsRefreshPlayersRecord *)((u8 **)page->unk_08)[i];
        s32 accountId;
        s32 found;
        s32 highlight;
        struct MpNetworkState *network;
        names[i] = (record->unk_28);
        ((MpStatsFillChoicesScreen *)((u8 *)screen + (i << 2)))->account_id = record->account_id;
        *(StatsWordsRef *)&((MpStatsFillChoicesScreen *)((u8 *)screen + i * 0x8C))->unk_2F8 = *(StatsWordsRef *)&((MpStatsFillChoicesRecord *)record)->unk_148;
        mp_stats_format_value(screen, mp_stats_score_text + i * 30, record->unk_20, screen->first_rank + i);
        ((StatsTable *)screen)->items[i + 15]->methods->setColor(((StatsTable *)screen)->items[i + 15], 0x8066CCFF);
        ((StatsTable *)screen)->items[i + 25]->methods->setColor(((StatsTable *)screen)->items[i + 25], 0x8066CCFF);
        network = (struct MpNetworkState *)mp_network_state;
        accountId = record->account_id;
        highlight = accountId == network->account;
        if (!highlight) {
            struct MpStatsRefreshPlayersBuddies *buddyPage;
            found = 0;
            buddyPage = 0;
            if (buddies->unk_00 && buddies->count >= 0) {
                buddyPage = (struct MpStatsRefreshPlayersBuddies *)((u8 *)buddies + (buddies->count * 12 + 0x28));
            }
            if (buddyPage) {
                s32 j;
                for (j = 0; j < buddyPage->count; j++) {
                    if (((MpStatsFillChoicesUnk08 *)((u8 **)buddyPage->unk_08)[j])->unk_1C == accountId) {
                        found = 1;
                        break;
                    }
                }
            }
            highlight = found;
            if (!highlight || screen->unk_BB0) {
                continue;
            }
        }
        ((StatsTable *)screen)->items[i + 15]->methods->setColor(((StatsTable *)screen)->items[i + 15], D_001DDF0C_sda);
        ((StatsTable *)screen)->items[i + 25]->methods->setColor(((StatsTable *)screen)->items[i + 25], D_001DDF0C_sda);
    }
    mp_stats_fill_column((u8 *)screen, 0, screen->count, names);
    mp_stats_select_row((u8 *)screen, row);
    if (screen->count < 10) {
        screen->unk_BAC = screen->first_rank + screen->count;
    }
    for (scoreIndex = 0; scoreIndex < screen->count; scoreIndex++) {
        scores[scoreIndex] = mp_stats_score_text + scoreIndex * 30;
    }
    mp_stats_fill_column((u8 *)screen, 1, screen->count, scores);
    mp_stats_select_row((u8 *)screen, row);
    if (!screen->unk_B61) {
        mp_stats_clear_column((u8 *)screen, 1);
    }
    if (screen->first_rank == 1) {
        mp_sprintf(mp_stats_range_label_text, mp_stats_range_first_format, text_get(0x190A));
    } else {
        mp_sprintf(mp_stats_range_label_text, mp_stats_range_format, text_get(0x190B), screen->first_rank, screen->first_rank + screen->count - 1);
    }
    ((FnP_006C7128)((void **)(*(StatsWidget10 **)&screen->unk_140)->methods)[0xB8 / 4])(screen->unk_140, mp_stats_range_label_text);
}
/* localdecomp:end func_L39_006C7128 */

/* localdecomp:start func_L39_006C7800 */
typedef struct StatsWidget13 StatsWidget13;
typedef struct {
    u8 pad0[0xB8];
    void (*setEditText)(StatsWidget13 *, char *);
} StatsWidgetMethods12;
struct StatsWidget13 {
    u8 pad0[0x60];
    StatsWidgetMethods12 *methods;
};
typedef struct {
    u8 pad0[0x18];
    s32 clanId;
    char name[0x20];
    s32 score;
    u8 pad40[4];
    u8 endOfList;
} StatsClanIdData;
typedef struct {
    s32 header;
    s32 count;
    StatsClanIdData **records;
} StatsHeaderData;
typedef struct {
    u8 pad0[0x49C];
    u8 available;
    s32 currentGroup;
    u8 pending;
    s32 state;
    s32 revision;
    u8 pad4B0[4];
    StatsHeaderData groups[1];
} StatsClanList;
typedef struct {
    u8 pad0[0x38];
    StatsClanList *clans;
} StatsClansData;
typedef struct {
    u8 pad0[0x140];
    StatsWidget13 *rangeLabel;
    u8 pad144[0x2B8 - 0x144];
    s32 playerCount;
    u8 pad2BC[0xB2C - 0x2BC];
    u8 requestClans;
    s32 clanRevision;
    s32 clanCount;
    s32 clanIds[10];
    u8 hasRows;
    u8 showScores;
    u8 padB62[0xBA4 - 0xB62];
    s32 statId;
    s32 firstRank;
    s32 lastRank;
} StatsRangeLabelData;

extern char mp_stats_integer_format[];
extern StatsTextData D_001E1C90_sda;
__asm__(".extern D_001E1C90_sda, 8");

/*
 * Request clan standings and update names, scores and ids on a new revision. Show a disabled
 * placeholder for an empty result.
 */
void mp_stats_refresh_clans(StatsRangeLabelData *screen) {
    char *names[10];
    char *scores[10];
    char *message[1];
    char *buffer;
    StatsClanList *clans = ((StatsClansData *)mp_lobby_services[0])->clans;
    StatsHeaderData *page = 0;

    if (clans->available != 0 && clans->currentGroup >= 0) {
        page = &clans->groups[clans->currentGroup];
    }
    if (screen->requestClans == 1 && clans->pending == 0) {
        mp_clan_request_ranks(clans, screen->statId, 1, screen->firstRank);
        screen->clanRevision = clans->revision;
        screen->requestClans = 0;
    }
    if (page != 0 && clans->revision != screen->clanRevision) {
        buffer = mp_stats_range_label_text;
        screen->clanRevision = clans->revision;
        screen->clanCount = page->count;
        if (screen->clanCount == 0) {
            s32 emptyText;
            screen->hasRows = 0;
            message[0] = (char *)text_get(0x1328);
            emptyText = text_get(0x1328);
            text_to_utf8_n(&D_001E1C90_sda, emptyText, mp_strlen(text_get(0x1328)));
            message[0] = (char *)&D_001E1C90_sda;
            mp_stats_fill_column((u8 *)screen, 0, 1, message);
            mp_stats_clear_column((u8 *)screen, 1);
            mp_stats_set_row_state((u8 *)screen, 2);
        } else {
            s32 i;
            s32 j;

            screen->hasRows = 1;
            if (screen->clanCount > 10) {
                screen->clanCount = 10;
            }
            do {
                ((void (*)(u8 *))mp_stats_current_row)((u8 *)screen);
            } while (0);
            for (i = 0; i < screen->clanCount; i++) {
                StatsClanIdData *record = page->records[i];
                names[i] = record->name;
                screen->clanIds[i] = record->clanId;
                mp_sprintf(mp_stats_score_text + i * 30, mp_stats_integer_format, record->score);
                if (record->endOfList != 0) {
                    break;
                }
            }
            mp_stats_fill_column((u8 *)screen, 0, screen->clanCount, (s32 *)names);
            mp_stats_select_row((u8 *)screen, 0);
            if (screen->clanCount < 10) {
                screen->lastRank = screen->firstRank + screen->clanCount;
            }
            for (j = 0; j < screen->clanCount; j++) {
                scores[j] = mp_stats_score_text + j * 30;
            }
            mp_stats_fill_column((u8 *)screen, 1, screen->clanCount, (s32 *)scores);
            mp_stats_select_row((u8 *)screen, 0);
            if (screen->showScores == 0) {
                mp_stats_clear_column((u8 *)screen, 1);
            }
            if (screen->firstRank == 1) {
                char *format = mp_stats_range_first_format;
                char *label = (char *)text_get(0x190A);
                mp_sprintf(buffer, format, label);
            } else {
                char *format = mp_stats_range_format;
                char *label = (char *)text_get(0x190B);
                mp_sprintf(buffer, format, label, screen->firstRank, screen->firstRank + screen->playerCount - 1);
            }
            screen->rangeLabel->methods->setEditText(screen->rangeLabel, buffer);
        }
    }
}
/* localdecomp:end func_L39_006C7800 */

/* localdecomp:start func_L39_006C7B40 */
extern struct MpStatsDefinitions mp_stats_definitions[][25];
extern f32 mp_stats_value_divisor __attribute__((section(".data")));
extern char mp_stats_decimal_format[];
extern char mp_stats_thousands_format[];
s32 func_001321C8(f32);
s32 mp_sprintf(char *, const char *, ...);

/*
 * Format the selected stat as a scaled number, rank or integer. Round large integers to thousands.
 */
void mp_stats_format_value(struct MpStatsScreen *screen, char *text, s32 value, s32 rank) {
    s32 format = mp_stats_definitions[screen->unk_D4C][screen->unk_B64].type;

    if (format == 1) {
        mp_sprintf(text, mp_stats_decimal_format, func_001321C8(value / mp_stats_value_divisor));
    } else if (format == 2) {
        mp_sprintf(text, mp_stats_integer_format, rank);
    } else if (value > 99999) {
        value = (value + 500) / 1000;
        mp_sprintf(text, mp_stats_thousands_format, value);
    } else {
        mp_sprintf(text, mp_stats_integer_format, value);
    }
}
/* localdecomp:end func_L39_006C7B40 */
