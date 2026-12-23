#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006C7128 (src/levels/39_multiplayer_menu/L39_006C69C0.c) */
extern s32 func_0037DF98();

/* localdecomp:start func_L39_006C4638 */
typedef void (*FnP_006C7128)(void *, void *);
typedef void (*FnI_006C7128)(void *, s32);
typedef struct { s32 w[0x23]; } StatsWordsRef;
typedef struct { char *s; s32 n; } StatsTextData;
typedef struct StatsWidget10 StatsWidget10;
typedef struct { u8 pad[0x50]; void (*f50)(StatsWidget10 *, s32); } StatsWidgetMethods9;
struct StatsWidget10 { u8 pad[0x60]; StatsWidgetMethods9 *vt; };
typedef struct { u8 pad[0x110]; StatsWidget10 *objs[0x296]; } StatsTable;
extern void *mp_lobby_context_us[] __attribute__((section(".sdata")));
extern u8 mp_network_state_us[];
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
__asm__(".extern D_001E1BD0_sda, 8");
s32 func_0037DF98(s32);
s32 func_00120884(s32);
s32 func_00120048(char *, const char *, ...);
s32 mp_ladder_request_page_us(u8 *, s32, s32, s32);
u8 *mp_ladder_get_position_us(u8 *, s32, s32, s32);
s32 mp_ladder_read_stats_us(u8 *, s32, s32, void *);
void text_to_utf8_n(StatsTextData *, s32, s32);
void mp_stats_fill_column(u8 *, s32, s32, void *);
void mp_stats_clear_column(u8 *, s32);
void mp_stats_set_row_state(u8 *, s32);
s32 mp_stats_current_row(u8 *);
void mp_stats_select_row(u8 *, s32);
void mp_stats_format_value_us(u8 *, char *, s32, s32);

/* Updates a multiplayer menu page: reads the selected entry, fetches the data on first use, and
 * refreshes the list of names and values shown through the page object's callbacks. */
void mp_stats_refresh_players_us(u8 *p) {
    char buf[0x20];
    char *names[12];
    char *blank[12];
    char *one;
    u8 *g = *(u8 **)((u8 *)mp_lobby_context_us[0] + 0x44);
    u8 *entry;
    u8 *list;
    u8 *r;
    s32 sel;
    s32 i;
    s32 n;
    s32 *vals;
    u8 *gs0;

    if (p[0x2AC] == 1) {
        if (g[8]) {
            return;
        }
        if (!p[0x2B4]) {
            p[0x2B4] = 1;
            mp_ladder_request_page_us(g, *(s32 *)(p + 0xBA4), 1, *(s32 *)(p + 0xBA8));
            gs0 = mp_network_state_us;
            *(s32 *)(p + 0x2B0) = *(s32 *)(g + 0x10);
            r = mp_ladder_get_position_us(g, *(s32 *)(gs0 + 0x34), *(s32 *)(p + 0xBA4), 1);
            if (r) {
                *(s32 *)(p + 0xBAC) = *(s32 *)(r + 0x20);
                *(s32 *)(p + 0xD48) = *(s32 *)(r + 0x1C);
            }
            p[0x2AC] = 0;
        }
    }
    if (g[8] || !p[0x2B4] || *(s32 *)(g + 0x10) == *(s32 *)(p + 0x2B0)) {
        return;
    }
    entry = 0;
    if (g[0] && *(s32 *)(g + 4) >= 0) {
        entry = g + (*(s32 *)(g + 4) * 12 + 0x68);
    }
    p[0x2B4] = 0;
    vals = (s32 *)(p + 0xBB8);
    if (*(s32 *)(p + 0xBB4) == 0) {
        if (mp_ladder_read_stats_us(g, *(s32 *)(mp_network_state_us + 0x34), 0, vals)) {
            *(s32 *)(p + 0xBB4) = 1;
        }
    }
    if (*(s32 *)(p + 0xBB4)) {
        mp_stats_format_value_us(p, buf, *(s32 *)((u8 *)vals + (*(s32 *)(p + 0xBA4) << 2)), *(s32 *)(p + 0xD48));
        func_00120048(mp_stats_own_score_text_us, mp_stats_own_score_format_us, func_0037DF98(0x1940), buf);
        func_00120048(mp_stats_own_rank_text_us, mp_stats_own_rank_format_us, func_0037DF98(0x1941), *(s32 *)(p + 0xD48));
        ((FnP_006C7128)((void **)(*(StatsWidget10 **)(p + 0x144))->vt)[0xB8 / 4])(*(void **)(p + 0x144), mp_stats_own_score_text_us);
        ((FnP_006C7128)((void **)(*(StatsWidget10 **)(p + 0x148))->vt)[0xB8 / 4])(*(void **)(p + 0x148), mp_stats_own_rank_text_us);
    }
    if (!entry || *(s32 *)(g + 0x10) == *(s32 *)(p + 0x2B0)) {
        return;
    }
    *(s32 *)(p + 0x2B0) = *(s32 *)(g + 0x10);
    if ((*(s32 *)(p + 0x2B8) = *(s32 *)(entry + 4)) == 0 && *(s32 *)(p + 0xBA8) == 1) {
        s32 a;
        p[0xB60] = 0;
        one = (char *)func_0037DF98(0x1328);
        a = func_0037DF98(0x1328);
        text_to_utf8_n(&D_001E1BD0_sda, a, func_00120884(func_0037DF98(0x1328)));
        one = (char *)&D_001E1BD0_sda;
        mp_stats_fill_column(p, 0, 1, &one);
        mp_stats_clear_column(p, 1);
        mp_stats_set_row_state(p, 2);
        return;
    }
    p[0xB60] = 1;
    if (*(s32 *)(p + 0x2B8) > 10) {
        *(s32 *)(p + 0x2B8) = 10;
    }
    sel = mp_stats_current_row(p);
    list = *(u8 **)((u8 *)mp_lobby_context_us[0] + 0x34);
    if (*(s32 *)(p + 0x2B8) - 1 < sel) {
        sel = 0;
    }
    for (i = 0; i < *(s32 *)(p + 0x2B8); i++) {
        u8 *e = ((u8 **)*(u8 **)(entry + 8))[i];
        s32 id;
        s32 found;
        s32 res;
        u8 *gs;
        names[i] = (char *)(e + 0x28);
        *(s32 *)((p + (i << 2)) + 0x2BC) = *(s32 *)(e + 0x24);
        *(StatsWordsRef *)(p + i * 0x8C + 0x2F8) = *(StatsWordsRef *)(e + 0x148);
        mp_stats_format_value_us(p, mp_stats_score_text_us + i * 30, *(s32 *)(e + 0x20), *(s32 *)(p + 0xBA8) + i);
        ((StatsTable *)p)->objs[i + 15]->vt->f50(((StatsTable *)p)->objs[i + 15], 0x8066CCFF);
        ((StatsTable *)p)->objs[i + 25]->vt->f50(((StatsTable *)p)->objs[i + 25], 0x8066CCFF);
        gs = mp_network_state_us;
        id = *(s32 *)(e + 0x24);
        res = id == *(s32 *)(gs + 0x34);
        if (!res) {
            u8 *t;
            found = 0;
            t = 0;
            if (list[0] && *(s32 *)(list + 4) >= 0) {
                t = list + (*(s32 *)(list + 4) * 12 + 0x28);
            }
            if (t) {
                s32 j;
                for (j = 0; j < *(s32 *)(t + 4); j++) {
                    if (*(s32 *)(((u8 **)*(u8 **)(t + 8))[j] + 0x1C) == id) {
                        found = 1;
                        break;
                    }
                }
            }
            res = found;
            if (!res || p[0xBB0]) {
                continue;
            }
        }
        ((StatsTable *)p)->objs[i + 15]->vt->f50(((StatsTable *)p)->objs[i + 15], D_001DDEDC_sda);
        ((StatsTable *)p)->objs[i + 25]->vt->f50(((StatsTable *)p)->objs[i + 25], D_001DDEDC_sda);
    }
    mp_stats_fill_column(p, 0, *(s32 *)(p + 0x2B8), names);
    mp_stats_select_row(p, sel);
    if (*(s32 *)(p + 0x2B8) < 10) {
        *(s32 *)(p + 0xBAC) = *(s32 *)(p + 0xBA8) + *(s32 *)(p + 0x2B8);
    }
    for (n = 0; n < *(s32 *)(p + 0x2B8); n++) {
        blank[n] = mp_stats_score_text_us + n * 30;
    }
    mp_stats_fill_column(p, 1, *(s32 *)(p + 0x2B8), blank);
    mp_stats_select_row(p, sel);
    if (!p[0xB61]) {
        mp_stats_clear_column(p, 1);
    }
    if (*(s32 *)(p + 0xBA8) == 1) {
        func_00120048(D_L39_0024D4E0_006C4638, D_L39_002498D0_006C4638, func_0037DF98(0x190A));
    } else {
        func_00120048(D_L39_0024D4E0_006C4638, mp_stats_range_format_us, func_0037DF98(0x190B), *(s32 *)(p + 0xBA8), *(s32 *)(p + 0xBA8) + *(s32 *)(p + 0x2B8) - 1);
    }
    ((FnP_006C7128)((void **)(*(StatsWidget10 **)(p + 0x140))->vt)[0xB8 / 4])(*(void **)(p + 0x140), D_L39_0024D4E0_006C4638);
}
/* localdecomp:end func_L39_006C4638 */
