#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/mp_widgets.h"
#include "structs/ui_types.h"
#include "structs/globals_network.h"

/* declared by functions of L39_006BA5C0.c, which this file was cut from */
void mp_game_settings_dispose(void *, s32);

/* declared by functions of L39_006BBB38.c, which this file was cut from */
extern struct MpLobbyContext *mp_lobby_context;

/* localdecomp:start func_L39_006BDE00 */
__asm__(".extern D_L39_0024D760, 16");
extern char mp_city_heading_count_format[];
extern char mp_city_player_names[][0x40];
typedef struct {
    /* 0x00 */ s32 header;
    /* 0x04 */ s32 count;
    /* 0x08 */ u8 **items;
} CityHeaderData;
typedef struct {
    /* 0x000 */ u8 pad[0x178];
    /* 0x178 */ CityHeaderData lists[1];
} CityData;
typedef struct {
    /* 0x00 */ u8 pad[0x28];
    /* 0x28 */ CityHeaderData lists[1];
} CityData4;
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

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ s32 unk_1C;
} MpCityRefreshPlayersRecord;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 **unk_08;
    /* 0x0C */ u8 pad_0C[0x10];
    /* 0x1C */ s32 unk_1C;
} MpCityRefreshPlayersOtherEntry;

typedef struct {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ s32 unk_40;
} MpCityRefreshPlayersRecordView;

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ s32 unk_1C;
} MpCityRefreshPlayersUnk08;


/*
 * Fetch channel players, keep names and account records together while sorting and restore the
 * selected account. Everything else lines up (the rest of the diff is the 2-instruction shift).
 */
void mp_city_refresh_players(CityHeadingData *screen) {
    char *names[0xE0];
    struct MpCityRefreshChannels *channels = mp_lobby_context->channels;
    struct MpCityRefreshPlayersGroup *group = 0;
    struct MpCityRefreshBuddies *buddies;
    struct MpWidget *widget;
    s32 selection;
    s32 selectedId;
    s32 selectedRow;
    s32 i;
    s32 otherRow;
    s32 value;
    s32 total;
    s32 j;
    s32 entryIndex;

    if (channels->list_index >= 0) {
        group = (struct MpCityRefreshPlayersGroup *)&((CityData *)channels)->lists[channels->list_index];
    }
    buddies = mp_lobby_context->buddies;
    if (screen->requestPlayers == 1 && channels->unk_15D == 0 && screen->changingCity == 0) {
        mp_channel_request_players(channels);
        selection = (screen->revision = channels->revision);
        screen->requestPlayers = 0;
    }
    widget = (struct MpWidget *)screen->playerList;
    (*(void (**)(void *, f32, f32))(*(u8 **)&widget->vtable + 0x28))(widget, 0.725f, 0.685f);
    widget = (struct MpWidget *)screen->playerList;
    (*(void (**)(void *, f32))(*(u8 **)&widget->vtable + 0x90))(widget, 0.049f);

    if (group == 0 || channels->revision == screen->revision) {
        return;
    }
    mp_sprintf(screen->heading + 0x14, mp_city_heading_count_format, text_get(0x1005), group->total);
    screen->revision = channels->revision;
    total = group->total;
    screen->count = total;
    if (total > 0xE0) {
        screen->count = 0xE0;
    }
    widget = (struct MpWidget *)screen->playerList;
    selection = (*(s32 (**)(void *))(*(u8 **)&widget->vtable + 0x8C))(widget);
    selectedId = -1;
    if (selection != -1) {
        selectedId = screen->ids[selection];
    }
    selectedRow = 0;
    for (j = 0; j < screen->count; j++) {
        u8 *record = (*(u8 ***)&group->unk_08)[j];
        names[j] = (record + 0x20);
        screen->ids[j] = ((MpCityRefreshPlayersRecord *)record)->unk_1C;
        screen->entries[j] = *(CityWordsRef *)&((MpCityRefreshPlayersRecordView *)record)->unk_40;
        if (selectedId == ((MpCityRefreshPlayersRecord *)record)->unk_1C) {
            selectedRow = j;
        }
    }
    otherRow = 0;
    for (i = 0; i < screen->count; i++) {
        s32 id = screen->ids[i];
        s32 found = 0;
        MpCityRefreshPlayersOtherEntry *otherEntry = 0;
        if (buddies->unk_00 != 0 && buddies->list_index >= 0) {
            otherEntry = (u8 *)&((CityData4 *)buddies)->lists[buddies->list_index];
        }
        if (otherEntry != 0) {
            s32 label;
            for (label = 0; label < otherEntry->unk_04; label++) {
                if (((MpCityRefreshPlayersUnk08 *)(otherEntry->unk_08)[label])->unk_1C == id) {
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
    widget = (struct MpWidget *)screen->playerList;
    (*(void (**)(void *, s32, char **))(*(u8 **)&widget->vtable + 0x6C))(widget, screen->count, names);
    widget = (struct MpWidget *)screen->playerList;
    (*(void (**)(void *, s32))(*(u8 **)&widget->vtable + 0x88))(widget, selectedRow);
    widget = (struct MpWidget *)screen->playerList;
    (*(void (**)(void *, f32))(*(u8 **)&widget->vtable + 0xE4))(widget, 0.31f);
}
/* localdecomp:end func_L39_006BDE00 */
