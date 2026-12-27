#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/network/mp_clan_screen_update_member_list.h"
#include "structs/globals_network.h"

extern void *text_get(s32);

/* localdecomp:start func_L39_006949F0 */
typedef struct {
    u8 pad[0x1C];
    s32 id;
    char name[1];
} MpClanRosterMember;
typedef struct {
    s32 unk_00;
    s32 count;
    MpClanRosterMember **items;
} MpClanRoster;
typedef struct {
    u8 pad0[0x38];
    s32 unk_38;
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
    MpClanRosterListWidget *unk_114;
    u8 pad1[0x2BC - 0x118];
    u8 refresh_pending;
    u8 pad2[3];
    s32 shown_change_count;
    s32 member_count;
    s32 member_ids[65];
} MpClanRosterScreen;
extern char mp_clan_screen_blank_text[];
extern struct MpLobbyContext *mp_lobby_context;
extern void mp_clan_request_members(MpClanRosterData *);
extern s32 mp_strlen(void *);
extern void text_from_utf8_n(char *, char *, s32);

/*
 * Fills the list of members of the clan screen, with their state behind the name. Refreshes the
 * member list of the CLAN MEMBERS and CLAN STATS screen (screen 6): when the clan data's change
 * counter moved, it copies up to 64 member names (text 0x101B for an empty entry) into the list
 * widget, with their ids and records, and keeps the highlight on the same member.
 */
void mp_clan_screen_update_member_list(MpClanRosterScreen *menu)
{
    MpClanRosterData *clan = (MpClanRosterData *)mp_lobby_context->clan;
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
    row = menu->unk_114->vt->get(menu->unk_114);
    if (row != -1) {
        selected_id = menu->member_ids[row];
    }
    next_row = 1;
    menu->member_ids[0] = clan->unk_38;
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
            menu->unk_114->vt->mode(menu->unk_114, 3, 0);
            menu->unk_114->vt->items(menu->unk_114, menu->member_count, names);
            menu->unk_114->vt->select(menu->unk_114, cursor_row);

        }
    } else {
        char *empty_rows[2] = { mp_clan_screen_blank_text, text_get(0x101B) };
        menu->unk_114->vt->mode(menu->unk_114, 2, 0);
        menu->unk_114->vt->items(menu->unk_114, 2, empty_rows);
        menu->unk_114->vt->select(menu->unk_114, cursor_row);
    }
}
/* localdecomp:end func_L39_006949F0 */
