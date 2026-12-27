#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/shared_gameplay_records.h"
#include "structs/globals_network.h"

extern s32 text_get_us();

/* localdecomp:start func_L39_006C4638 */
typedef void (*FnP_006C7128)(void *, void *);
typedef void (*FnI_006C7128)(void *, s32);
typedef struct {
    /* 0x00 */ s32 w[0x23];
} StatsWordsRef;
typedef struct {
    /* 0x00 */ char *s;
    /* 0x04 */ s32 n;
} StatsTextData;
typedef struct StatsWidget10 StatsWidget10;
typedef struct {
    /* 0x00 */ u8 pad[0x50];
    /* 0x50 */ void (*unk_50)(StatsWidget10 *, s32);
} StatsWidgetMethods9;
struct StatsWidget10 {
    /* 0x00 */ u8 pad[0x60];
    /* 0x60 */ StatsWidgetMethods9 *vt;
};
typedef struct {
    /* 0x000 */ u8 pad[0x110];
    /* 0x110 */ StatsWidget10 *objs[0x296];
} StatsTable;
extern void *mp_lobby_context_us[] __attribute__((section(".sdata")));
extern struct MpNetworkState mp_network_state_us[];
extern char mp_stats_score_text_us[];
extern char mp_stats_own_score_text_us[0x28] __attribute__((section(".sdata")));
extern char mp_stats_own_rank_text_us[0x28] __attribute__((section(".sdata")));
extern char D_L39_0024D4E0_006C4638[0x100] __attribute__((section(".sdata")));
extern char mp_stats_own_score_format_us[];
extern char mp_stats_own_rank_format_us[];
extern char D_L39_002498D0_006C4638[];
extern char mp_stats_range_format_us[];
extern s32 D_001DDEDC_sda;
extern StatsTextData D_001E1BD0_sda;

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ s32 unk_1C;
} MpStatsRefreshPlayersUnk08;

typedef struct {
    /* 0x000 */ u8 pad_00[0x148];
    /* 0x148 */ s32 unk_148;
} MpStatsRefreshPlayersData;

typedef struct {
    /* 0x000 */ u8 pad_00[0x2BC];
    /* 0x2BC */ s32 account_id;
    /* 0x2C0 */ u8 pad_2C0[0x38];
    /* 0x2F8 */ s32 unk_2F8;
} MpStatsRefreshPlayersDataView;



__asm__(".extern D_001E1BD0_sda, 8");
s32 text_get_us(s32);
s32 mp_strlen_us(s32);
s32 mp_sprintf_us(char *, const char *, ...);
s32 mp_ladder_request_page_us(struct MpLadder *, s32, s32, s32);
u8 *mp_ladder_get_position_us(struct MpLadder *, s32, s32, s32);
s32 mp_ladder_read_stats_us(struct MpLadder *, s32, s32, void *);
void text_to_utf8_n(StatsTextData *, s32, s32);
void mp_stats_fill_column(struct MpStatsScreen *, s32, s32, void *);
void mp_stats_clear_column(struct MpStatsScreen *, s32);
void mp_stats_set_row_state(struct MpStatsScreen *, s32);
s32 mp_stats_current_row(struct MpStatsScreen *);
void mp_stats_select_row(struct MpStatsScreen *, s32);
void mp_stats_format_value_us(struct MpStatsScreen *, char *, s32, s32);

/* Updates a multiplayer menu page: reads the selected entry, fetches the data on first use, and
 * refreshes the list of names and values shown through the page object's callbacks. */
void mp_stats_refresh_players_us(struct MpStatsScreen *p) {
    char buf[0x20];
    char *names[12];
    char *blank[12];
    char *one;
    struct MpLadder *g = ((struct MpLobbyContext *)mp_lobby_context_us[0])->ladder;
    struct MpStatsRefreshPlayersBuddies *entry;
    struct MpStatsRefreshPlayersBuddies *list;
    struct MpStatsRefreshPlayersRank *r;
    s32 sel;
    s32 i;
    s32 n;
    s32 *vals;
    struct MpNetworkState *gs0;

    if (p->unk_2AC == 1) {
        if (g->unk_08) {
            return;
        }
        if (!p->unk_2B4) {
            p->unk_2B4 = 1;
            mp_ladder_request_page_us(g, p->stat_id, 1, p->first_rank);
            gs0 = mp_network_state_us;
            p->unk_2B0 = g->unk_10;
            r = mp_ladder_get_position_us(g, gs0->account, p->stat_id, 1);
            if (r) {
                p->unk_BAC = r->unk_20;
                p->rank = r->rank;
            }
            p->unk_2AC = 0;
        }
    }
    if (g->unk_08 || !p->unk_2B4 || g->unk_10 == p->unk_2B0) {
        return;
    }
    entry = 0;
    if (g->ladder && g->unk_04 >= 0) {
        entry = (u8 *)g + (g->unk_04 * 12 + 0x68);
    }
    p->unk_2B4 = 0;
    vals = (s32 *)p->unk_BB8;
    if (p->unk_BB4 == 0) {
        if (mp_ladder_read_stats_us(g, mp_network_state_us->account, 0, vals)) {
            p->unk_BB4 = 1;
        }
    }
    if (p->unk_BB4) {
        mp_stats_format_value_us(p, buf, *(s32 *)((u8 *)vals + (p->stat_id << 2)), p->rank);
        mp_sprintf_us(mp_stats_own_score_text_us, mp_stats_own_score_format_us, text_get_us(0x1940), buf);
        mp_sprintf_us(mp_stats_own_rank_text_us, mp_stats_own_rank_format_us, text_get_us(0x1941), p->rank);
        ((FnP_006C7128)((void **)((struct StatsWidget10 *)p->unk_144)->vt)[0xB8 / 4])(p->unk_144, mp_stats_own_score_text_us);
        ((FnP_006C7128)((void **)((struct StatsWidget10 *)p->unk_148)->vt)[0xB8 / 4])(p->unk_148, mp_stats_own_rank_text_us);
    }
    if (!entry || g->unk_10 == p->unk_2B0) {
        return;
    }
    p->unk_2B0 = g->unk_10;
    if ((p->count = entry->count) == 0 && p->first_rank == 1) {
        s32 a;
        p->unk_B60 = 0;
        one = (char *)text_get_us(0x1328);
        a = text_get_us(0x1328);
        text_to_utf8_n(&D_001E1BD0_sda, a, mp_strlen_us(text_get_us(0x1328)));
        one = (char *)&D_001E1BD0_sda;
        mp_stats_fill_column(p, 0, 1, &one);
        mp_stats_clear_column(p, 1);
        mp_stats_set_row_state(p, 2);
        return;
    }
    p->unk_B60 = 1;
    if (p->count > 10) {
        p->count = 10;
    }
    sel = mp_stats_current_row(p);
    list = ((struct MpLobbyContext *)mp_lobby_context_us[0])->buddies;
    if (p->count - 1 < sel) {
        sel = 0;
    }
    for (i = 0; i < p->count; i++) {
        struct MpStatsRefreshRecord *e = ((u8 **)((u8 *)entry->unk_08))[i];
        s32 id;
        s32 found;
        s32 res;
        struct MpNetworkState *gs;
        names[i] = (char *)((u8 *)e + 0x28);
        ((MpStatsRefreshPlayersDataView *)((u8 *)p + (i << 2)))->account_id = e->account_id;
        *(StatsWordsRef *)&((MpStatsRefreshPlayersDataView *)((u8 *)p + i * 0x8C))->unk_2F8 = *(StatsWordsRef *)&((MpStatsRefreshPlayersData *)e)->unk_148;
        mp_stats_format_value_us(p, mp_stats_score_text_us + i * 30, e->unk_20, p->first_rank + i);
        ((StatsTable *)p)->objs[i + 15]->vt->unk_50(((StatsTable *)p)->objs[i + 15], 0x8066CCFF);
        ((StatsTable *)p)->objs[i + 25]->vt->unk_50(((StatsTable *)p)->objs[i + 25], 0x8066CCFF);
        gs = mp_network_state_us;
        id = e->account_id;
        res = id == gs->account;
        if (!res) {
            struct MpStatsRefreshPlayersBuddies *t;
            found = 0;
            t = 0;
            if (list->unk_00 && list->count >= 0) {
                t = (u8 *)list + (list->count * 12 + 0x28);
            }
            if (t) {
                s32 j;
                for (j = 0; j < t->count; j++) {
                    if (((MpStatsRefreshPlayersUnk08 *)((u8 **)t->unk_08)[j])->unk_1C == id) {
                        found = 1;
                        break;
                    }
                }
            }
            res = found;
            if (!res || p->unk_BB0) {
                continue;
            }
        }
        ((StatsTable *)p)->objs[i + 15]->vt->unk_50(((StatsTable *)p)->objs[i + 15], D_001DDEDC_sda);
        ((StatsTable *)p)->objs[i + 25]->vt->unk_50(((StatsTable *)p)->objs[i + 25], D_001DDEDC_sda);
    }
    mp_stats_fill_column(p, 0, p->count, names);
    mp_stats_select_row(p, sel);
    if (p->count < 10) {
        p->unk_BAC = p->first_rank + p->count;
    }
    for (n = 0; n < p->count; n++) {
        blank[n] = mp_stats_score_text_us + n * 30;
    }
    mp_stats_fill_column(p, 1, p->count, blank);
    mp_stats_select_row(p, sel);
    if (!p->unk_B61) {
        mp_stats_clear_column(p, 1);
    }
    if (p->first_rank == 1) {
        mp_sprintf_us(D_L39_0024D4E0_006C4638, D_L39_002498D0_006C4638, text_get_us(0x190A));
    } else {
        mp_sprintf_us(D_L39_0024D4E0_006C4638, mp_stats_range_format_us, text_get_us(0x190B), p->first_rank, p->first_rank + p->count - 1);
    }
    ((FnP_006C7128)((void **)((struct StatsWidget10 *)p->unk_140)->vt)[0xB8 / 4])(p->unk_140, D_L39_0024D4E0_006C4638);
}
/* localdecomp:end func_L39_006C4638 */
