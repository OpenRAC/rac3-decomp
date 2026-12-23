#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/network/mp_clan_screen_update_member_list.h"

/* declared by functions of L39_00694418.c, which this file was cut from */
typedef struct {
    u8 pad[0xC8];
    u8 fc8;
    s32 fcc;
    s32 fd0;
} MpClanStatusMessage;
typedef struct {
    s32 f0;
    s32 f4;
    MpClanStatusMessage **f8;
} MpClanStatusMessageList;
typedef struct {
    u8 pad0[0x3EC];
    u8 f3ec;
    s32 f3f0;
    u8 f3f4;
    u8 pad1[0x3FC - 0x3F5];
    s32 f3fc;
    u8 pad2[0x404 - 0x400];
    MpClanStatusMessageList entries[1];
} MpClanStatusMessageData;
typedef struct { u8 pad[0x38]; MpClanStatusMessageData *f38; } MpClanStatusLobby;
extern void *text_get(s32);

/* localdecomp:start func_L39_006949F0 */
/*
 * Refreshes the member list of the CLAN MEMBERS and CLAN STATS screen (screen 6): when the clan
 * data's change counter moved, it copies up to 64 member names (text 0x101B for an empty entry)
 * into the list widget, with their ids and records, and keeps the highlight on the same member.
 */
typedef struct {
    u8 pad[0x1C];
    s32 id;
    char name[1];
} MpClanRosterMember;
typedef struct {
    s32 f0;
    s32 count;
    MpClanRosterMember **items;
} MpClanRoster;
typedef struct {
    u8 pad0[0x38];
    s32 f38;
    u8 pad1[0x3B4 - 0x3C];
    u8 f3b4;
    u8 pad2[3];
    s32 f3b8;
    u8 f3bc;
    u8 pad3[7];
    s32 f3c4;
    u8 pad4[4];
    MpClanRoster ent[1];
} MpClanRosterData;
typedef struct MpClanRosterListWidget MpClanRosterListWidget;
typedef struct {
    u8 pad0[0x20];
    s32 (*mode)(MpClanRosterListWidget *, s32, s32);
    u8 pad1[0x6C - 0x24];
    void (*items)(MpClanRosterListWidget *, s32, char **);
    u8 pad2[0x88 - 0x70];
    void (*select)(MpClanRosterListWidget *, s32);
    s32 (*get)(MpClanRosterListWidget *);
} MpClanRosterListVtbl;
struct MpClanRosterListWidget {
    u8 pad[0x60];
    MpClanRosterListVtbl *vt;
};
typedef struct {
    u8 pad0[0x114];
    MpClanRosterListWidget *f114;
    u8 pad1[0x2BC - 0x118];
    u8 refresh_pending;
    u8 pad2[3];
    s32 shown_change_count;
    s32 member_count;
    s32 member_ids[65];
} MpClanRosterScreen;
extern char mp_clan_screen_blank_text[];
extern MpClanStatusLobby *mp_lobby_context;
extern void mp_clan_request_members(MpClanRosterData *);
extern s32 mp_strlen(void *);
extern void text_from_utf8_n(char *, char *, s32);

void mp_clan_screen_update_member_list(MpClanRosterScreen *menu)
{
    MpClanRosterData *clan = (MpClanRosterData *)mp_lobby_context->f38;
    MpClanRoster *member_list = 0;
    s32 selected_id;
    s32 row;
    s32 j;
    s32 next_row;
    s32 cursor_row;
    s32 member_count;
    s32 c;
    char *names[64];

    if (clan->f3b4 && clan->f3b8 >= 0) {
        member_list = &clan->ent[clan->f3b8];
    }
    if (menu->refresh_pending && !clan->f3bc) {
        menu->shown_change_count = clan->f3c4;
        mp_clan_request_members(clan);
        menu->refresh_pending = 0;
    }
    if (member_list == 0) {
        return;
    }
    if (clan->f3c4 == menu->shown_change_count) {
        return;
    }
    menu->shown_change_count = clan->f3c4;
    member_count = 64;
    if (member_list->count < 64) member_count = member_list->count;
    menu->member_count = member_count;
    selected_id = -1;
    row = menu->f114->vt->get(menu->f114);
    if (row != -1) {
        selected_id = menu->member_ids[row];
    }
    next_row = 1;
    menu->member_ids[0] = clan->f38;
    cursor_row = 0;
    for (j = 0; j < menu->member_count; j++) {
        MpClanRosterMember *member = member_list->items[j];
        if (member->id == menu->member_ids[0]) {
            names[0] = member->name;
        } else {
            names[next_row] = member->name;
            menu->member_ids[next_row] = member->id;
            next_row++;
        }
        if (selected_id == member->id) {
            cursor_row = next_row;
        }
    }
    if (menu->member_count > 0) {
        {
            char name_buffers[64][0x50];

            for (c = 0; c < menu->member_count; c++) {
                text_from_utf8_n(name_buffers[c], names[c], mp_strlen(names[c]));
                names[c] = name_buffers[c];
            }
            menu->f114->vt->mode(menu->f114, 3, 0);
            menu->f114->vt->items(menu->f114, menu->member_count, names);
            menu->f114->vt->select(menu->f114, cursor_row);

        }
    } else {
        char *empty_rows[2] = { mp_clan_screen_blank_text, (char *)text_get(0x101B) };
        menu->f114->vt->mode(menu->f114, 2, 0);
        menu->f114->vt->items(menu->f114, 2, empty_rows);
        menu->f114->vt->select(menu->f114, cursor_row);
    }
}
/* localdecomp:end func_L39_006949F0 */
