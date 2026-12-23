#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* declared by functions of L39_006BA5C0.c, which this file was cut from */
void mp_game_settings_dispose(void *, s32);

/* declared by functions of L39_006BBB38.c, which this file was cut from */
extern u8 *mp_lobby_context;

/* localdecomp:start func_L39_006BDE00 */
/* best: 80 diff with --as ps2as (file flags lack @ps2as: lui/ori float consts need it).
 * Remaining: (1) retail loads game+0x164 into $v1 after `mp_channel_request_players`, mine $v0;
 * (2) retail copies found ($t1) to $v0 before 'beql' in the 2nd loop, like an inlined
 * helper's return value (list-contains-id search); a scoped temp gets propagated away.
 * Everything else lines up (the rest of the diff is the 2-instruction shift). */
__asm__(".extern D_L39_0024D760, 16");
extern u8 *mp_lobby_context;
extern char mp_city_heading_count_format[];
extern char mp_city_player_names[][0x40];
typedef struct { s32 words[0x23]; } CityWordsRef;
typedef struct { s32 header; s32 count; u8 **items; } CityHeaderData;
typedef struct { u8 pad[0x178]; CityHeaderData lists[1]; } CityData;
typedef struct { u8 pad[0x28]; CityHeaderData lists[1]; } CityData4;
s32 mp_channel_request_players(void *);
s32 text_get(s32);
s32 mp_sprintf(void *, char *, ...);
s32 mp_strlen(char *);
void text_from_utf8_n(void *, void *, s32);
void mp_city_swap_names(s32 *, s32 *);
void mp_city_swap_accounts(s32 *, s32 *);
void mp_city_swap_players(CityWordsRef *, CityWordsRef *);

typedef struct {
    u8 pad0[0x134];
    u8 *heading;
    u8 *playerList;
    u8 pad13C[0x314 - 0x13C];
    u8 requestPlayers;
    u8 pad315[3];
    s32 changingCity;
    s32 revision;
    s32 count;
    s32 ids[0xE0];
    u8 pad6A4[0x784 - 0x6A4];
    CityWordsRef entries[0xE0];
} CityHeadingData;

/* mp_city_refresh_players: (screen) Fetch channel players, keep names and account records
 * together while sorting and restore the selected account. */
void mp_city_refresh_players(CityHeadingData *screen) {
    char *names[0xE0];
    u8 *channels = *(u8 **)(mp_lobby_context + 0x4C);
    u8 *group = 0;
    u8 *buddies;
    u8 *widget;
    s32 selection;
    s32 selectedId;
    s32 selectedRow;
    s32 i;
    s32 otherRow;
    s32 value;
    s32 total;
    s32 j;
    s32 entryIndex;

    if (*(s32 *)(channels + 0x170) >= 0) {
        group = (u8 *)&((CityData *)channels)->lists[*(s32 *)(channels + 0x170)];
    }
    buddies = *(u8 **)(mp_lobby_context + 0x34);
    if (screen->requestPlayers == 1 && *(u8 *)(channels + 0x15D) == 0 && screen->changingCity == 0) {
        mp_channel_request_players(channels);
        selection = (screen->revision = *(s32 *)(channels + 0x164));
        screen->requestPlayers = 0;
    }
    widget = screen->playerList;
    (*(void (**)(void *, f32, f32))(*(u8 **)(widget + 0x60) + 0x28))(widget, 0.725f, 0.685f);
    widget = screen->playerList;
    (*(void (**)(void *, f32))(*(u8 **)(widget + 0x60) + 0x90))(widget, 0.049f);

    if (group == 0 || *(s32 *)(channels + 0x164) == screen->revision) {
        return;
    }
    mp_sprintf(screen->heading + 0x14, mp_city_heading_count_format, text_get(0x1005), *(s32 *)(group + 4));
    screen->revision = *(s32 *)(channels + 0x164);
    total = *(s32 *)(group + 4);
    screen->count = total;
    if (total > 0xE0) {
        screen->count = 0xE0;
    }
    widget = screen->playerList;
    selection = (*(s32 (**)(void *))(*(u8 **)(widget + 0x60) + 0x8C))(widget);
    selectedId = -1;
    if (selection != -1) {
        selectedId = screen->ids[selection];
    }
    selectedRow = 0;
    for (j = 0; j < screen->count; j++) {
        u8 *record = (*(u8 ***)(group + 8))[j];
        names[j] = (char *)(record + 0x20);
        screen->ids[j] = *(s32 *)(record + 0x1C);
        screen->entries[j] = *(CityWordsRef *)(record + 0x40);
        if (selectedId == *(s32 *)(record + 0x1C)) {
            selectedRow = j;
        }
    }
    otherRow = 0;
    for (i = 0; i < screen->count; i++) {
        s32 id = screen->ids[i];
        s32 found = 0;
        u8 *otherEntry = 0;
        if (*buddies != 0 && *(s32 *)(buddies + 4) >= 0) {
            otherEntry = (u8 *)&((CityData4 *)buddies)->lists[*(s32 *)(buddies + 4)];
        }
        if (otherEntry != 0) {
            s32 label;
            for (label = 0; label < *(s32 *)(otherEntry + 4); label++) {
                if (*(s32 *)((*(u8 ***)(otherEntry + 8))[label] + 0x1C) == id) {
                    found = 1;
                    break;
                }
            }
        }
        selection = found;
        if (selection) {
            mp_city_swap_names((s32 *)&names[otherRow], (s32 *)&names[i]);
            mp_city_swap_accounts(&screen->ids[otherRow], &screen->ids[i]);
            mp_city_swap_players(&screen->entries[otherRow], &screen->entries[i]);
            otherRow++;
        }
    }
    for (entryIndex = 0; entryIndex < screen->count; entryIndex++) {
        text_from_utf8_n(mp_city_player_names[entryIndex], names[entryIndex], mp_strlen(names[entryIndex]));
        names[entryIndex] = mp_city_player_names[entryIndex];
    }
    widget = screen->playerList;
    (*(void (**)(void *, s32, char **))(*(u8 **)(widget + 0x60) + 0x6C))(widget, screen->count, names);
    widget = screen->playerList;
    (*(void (**)(void *, s32))(*(u8 **)(widget + 0x60) + 0x88))(widget, selectedRow);
    widget = screen->playerList;
    (*(void (**)(void *, f32))(*(u8 **)(widget + 0x60) + 0xE4))(widget, 0.31f);
}
/* localdecomp:end func_L39_006BDE00 */
