#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/network/mp_clan_lobby_screen_move_highlight.h"

/* localdecomp:start func_L39_006979B0 */
/*
 * Handles Left and Right (3, 4) and Down for the clan lobby screen (screen 9, vtable
 * `mp_clan_lobby_screen_vtable`): Left and Right switch the highlight between the member list (widget 1) and
 * the buttons (remembering where it came from at +0x3B4), with the move sound; Down at the
 * list's last row wraps its cursor to the first. Returns 1 when used.
 */
typedef struct S_006979B0_list S_006979B0_list;
typedef struct {
    char pad[0x88];
    void (*f88)(S_006979B0_list *, s32);
    s32 (*f8C)(S_006979B0_list *);
} S_006979B0_vt;
struct S_006979B0_list {
    char pad[0x60];
    S_006979B0_vt *f60;
};
typedef struct {
    char pad[0x114];
    S_006979B0_list *f114;
    char pad2[0x290 - 0x118];
    s32 focus;
    char pad3[0x2B0 - 0x294];
    s32 member_count;
    char pad4[0x3B4 - 0x2B4];
    s32 previous_focus;
} MpClanHighlightScreen;

extern void level_sound_play_now(s32, s32, s32);
void mp_menu_select_item(s32, s32, s32);

s32 mp_clan_lobby_screen_move_highlight(MpClanHighlightScreen *menu, s32 event)
{
    s32 focus;
    if (event == 3 || event == 4) {
        focus = menu->focus;
        if (focus == 1) {
            level_sound_play_now(3, 0, 0);
            mp_menu_select_item((s32)menu, menu->previous_focus, 0);
            return 1;
        }
        level_sound_play_now(3, 0, 0);
        focus = menu->focus;
        menu->previous_focus = focus;
        mp_menu_select_item((s32)menu, 1, 0);
        return 1;
    }
    if (event == 2) {
        if (menu->focus == 1 && menu->f114->f60->f8C(menu->f114) == menu->member_count - 1) {
            menu->f114->f60->f88(menu->f114, 0);
            return 1;
        }
        if (menu->focus == 16) {
            level_sound_play_now(3, 0, 0);
            mp_menu_select_item((s32)menu, 9, 0);
            return 1;
        }
    } else if (event == 1) {
        if (menu->focus == 1 && menu->f114->f60->f8C(menu->f114) == 0) {
            menu->f114->f60->f88(menu->f114, menu->member_count - 1);
            return 1;
        }
        if (menu->focus == 9) {
            level_sound_play_now(3, 0, 0);
            mp_menu_select_item((s32)menu, 16, 0);
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_006979B0 */

/* localdecomp:start func_L39_00697B28 */
/*
 * Returns 1 and asks for screen 9 (clan lobby) when the clan record is busy, or for screen 6
 * when the player has a clan; otherwise returns 0.
 */
__asm__(".extern D_L39_0024D760, 16");
__asm__(".extern D_L39_00247914, 16");

typedef struct {
    s32 clan_id;
    char pad[0x30];
    u8 is_leader;
} S_00697B28_inner;

typedef struct {
    char pad[0x38];
    S_00697B28_inner *f38;
} S_00697B28_outer;

typedef struct {
    char pad[0x288];
    s32 f288;
} S_00697B28_slot;

extern S_00697B28_outer *mp_lobby_context;
extern S_00697B28_slot *mp_menu_manager;
extern S_00697B28_slot *mp_menu_manager_sda;

/* Sends the player off the clan lobby screen when it does not apply: asks for screen 8 (CLAN)
   with no clan, or for screen 6 (clan members) when not flagged as leader (+0x34, probably), and
   returns 1; otherwise returns 0. */
s32 mp_clan_lobby_screen_check_state(void)
{
    S_00697B28_inner *clan = mp_lobby_context->f38;

    if (clan->clan_id == -1) {
        mp_menu_manager->f288 = 8;
        return 1;
    }
    if (clan->is_leader == 0) {
        mp_menu_manager_sda->f288 = 6;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_00697B28 */

/* localdecomp:start func_L39_00697B80 */
/*
 * Refreshes the member list of the clan lobby screen (screen 9, vtable `mp_clan_lobby_screen_vtable`): when
 * the clan data's change counter moved, copies up to 64 member names (text 0x101B for an empty
 * entry) into the list widget with their ids and keeps the highlight on the same member.
 */
typedef struct MpClanMemberListWidget MpClanMemberListWidget;
typedef struct {
    char pad[0x20];
    s32 (*f20)(MpClanMemberListWidget *, s32, s32);
    char pad24[0x6C - 0x24];
    void (*f6C)(MpClanMemberListWidget *, s32, char **);
    char pad70[0x88 - 0x70];
    void (*f88)(MpClanMemberListWidget *, s32);
    s32 (*f8C)(MpClanMemberListWidget *);
} MpClanMemberListWidgetVtbl;
struct MpClanMemberListWidget {
    char pad[0x60];
    MpClanMemberListWidgetVtbl *f60;
};
typedef struct {
    char pad[0x1C];
    s32 f1C;
    char f20[1];
} MpClanMemberEntry;
typedef struct {
    s32 f0;
    s32 f4;
    MpClanMemberEntry **f8;
} MpClanMemberList;
typedef struct {
    char pad[0x38];
    s32 f38;
    char pad3C[0x3B4 - 0x3C];
    u8 f3B4;
    s32 f3B8;
    u8 f3BC;
    char pad3BD[7];
    s32 f3C4;
    char pad3C8[4];
    MpClanMemberList f3CC[1];
} MpClanMemberData;
typedef struct {
    char pad[0x114];
    MpClanMemberListWidget *f114;
    char pad118[0x2A8 - 0x118];
    u8 refresh_pending;
    s32 shown_change_count;
    s32 member_count;
    s32 member_ids[66];
    char *member_names[64];
} MpClanMemberScreen;
typedef struct {
    char s[0x50];
} MpClanMemberNameBuffer;

__asm__(".extern D_L39_0024D760, 16");
extern MpClanMemberNameBuffer mp_clan_member_name_buffers[];
extern char mp_clan_lobby_empty_text[];
void mp_clan_request_members(MpClanMemberData *);
extern s32 mp_strlen(void *);
s32 text_get(s32);
void text_from_utf8_n(MpClanMemberNameBuffer *, char *, s32);

void mp_clan_lobby_screen_update_member_list(MpClanMemberScreen *menu)
{
    MpClanMemberData *clan = (MpClanMemberData *)mp_lobby_context->f38;
    MpClanMemberList *member_list = 0;
    MpClanMemberEntry *member;
    s32 selected_id;
    s32 row;
    s32 i;
    s32 j;
    s32 next_row;
    s32 cursor_row;
    s32 member_count;

    if (clan->f3B4 != 0 && clan->f3B8 >= 0) {
        member_list = &clan->f3CC[clan->f3B8];
    }
    if (menu->refresh_pending != 0 && clan->f3BC == 0) {
        menu->shown_change_count = clan->f3C4;
        mp_clan_request_members(clan);
        menu->refresh_pending = 0;
    }
    if (member_list == 0 || clan->f3C4 == menu->shown_change_count) {
        return;
    }
    menu->shown_change_count = clan->f3C4;
    member_count = 64;
    if (member_list->f4 < 64) {
        member_count = member_list->f4;
    }
    menu->member_count = member_count;
    selected_id = -1;
    row = menu->f114->f60->f8C(menu->f114);
    if (row != -1) {
        selected_id = menu->member_ids[row];
    }
    menu->member_ids[0] = clan->f38;
    next_row = 1;
    cursor_row = 0;
    for (i = 0; i < menu->member_count; i++) {
        member = member_list->f8[i];
        if (member->f1C == menu->member_ids[0]) {
            menu->member_names[0] = member->f20;
        } else {
            menu->member_names[next_row] = member->f20;
            menu->member_ids[next_row] = member->f1C;
            next_row++;
        }
        if (selected_id == member->f1C) {
            cursor_row = next_row;
        }
    }
    if (menu->member_count > 0) {
        for (j = 0; j < menu->member_count; j++) {
            text_from_utf8_n(&mp_clan_member_name_buffers[j], menu->member_names[j], mp_strlen(menu->member_names[j]));
            menu->member_names[j] = mp_clan_member_name_buffers[j].s;
        }
        menu->f114->f60->f20(menu->f114, 3, 0);
        menu->f114->f60->f6C(menu->f114, menu->member_count, menu->member_names);
        menu->f114->f60->f88(menu->f114, cursor_row);
    } else {
        char *empty_rows[2] = { mp_clan_lobby_empty_text, (char *)text_get(0x101B) };

        menu->f114->f60->f20(menu->f114, 2, 0);
        menu->f114->f60->f6C(menu->f114, 2, empty_rows);
        menu->f114->f60->f88(menu->f114, cursor_row);
    }
}
/* localdecomp:end func_L39_00697B80 */
