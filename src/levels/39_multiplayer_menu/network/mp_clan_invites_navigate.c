#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/network/mp_clan_invites_navigate.h"

/* localdecomp:start func_L39_006C99F0 */
s32 level_sound_play_now(s32, s32, s32);
void mp_menu_select_item(void *, s32, s32);

typedef struct ClanInvitesWidgetMethods {
    u8 pad[0x20];
    void (*changeState)(void *, s32, s32);
    u8 pad24[0x78 - 0x24];
    s32 (*choiceCount)(void *);
    u8 pad7C[0x80 - 0x7C];
    void (*setListFocus)(void *, s32);
    u8 pad84[0x88 - 0x84];
    void (*setSelection)(void *, s32);
    s32 (*getSelection)(void *);
} ClanInvitesWidgetMethods;

typedef struct ClanInvitesWidget {
    u8 pad[0x60];
    ClanInvitesWidgetMethods *methods;
} ClanInvitesWidget;

typedef struct ClanInvitesScreen {
    u8 pad[0x110];
    ClanInvitesWidget *items[0x60];
    u32 focus;
} ClanInvitesScreen;

/* mp_clan_invites_navigate: (screen, event) Wrap the selected list at its ends or leave it for
 * its heading on Back. Return 1 for these actions, 0 otherwise. */
s32 mp_clan_invites_navigate(ClanInvitesScreen *screen, s32 event)
{
    if (screen->focus < 2) {
        if (event == 1 && screen->items[screen->focus]->methods->getSelection(screen->items[screen->focus]) <= 0) {
            level_sound_play_now(3, 0, 0);
            screen->items[screen->focus]->methods->setSelection(screen->items[screen->focus],
                screen->items[screen->focus]->methods->choiceCount(screen->items[screen->focus]) - 1);
            return 1;
        }
        if (event == 2 && screen->items[screen->focus]->methods->getSelection(screen->items[screen->focus]) ==
                screen->items[screen->focus]->methods->choiceCount(screen->items[screen->focus]) - 1) {
            level_sound_play_now(3, 0, 0);
            screen->items[screen->focus]->methods->setSelection(screen->items[screen->focus], 0);
            return 1;
        }
        if (event == 5) {
            level_sound_play_now(0x17, 0, 0);
            screen->items[screen->focus]->methods->setListFocus(screen->items[screen->focus], 0);
            screen->items[screen->focus]->methods->changeState(screen->items[screen->focus], 2, 0);
            if (screen->focus == 1) {
                mp_menu_select_item(screen, 3, 0);
            } else if (screen->focus == 0) {
                mp_menu_select_item(screen, 2, 0);
            }
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_006C99F0 */

/* localdecomp:start func_L39_006C9BF0 */
__asm__(".extern D_L39_0024D760, 16");
__asm__(".extern D_L39_00247914, 16");

typedef struct {
    s32 clanId;
    char pad[0x30];
    u8 isLeader;
} ClanInvitesClanIdData;

typedef struct {
    char pad[0x38];
    ClanInvitesClanIdData *clans;
} ClanInvitesClansData;

typedef struct {
    char pad[0x284];
    s32 nextScreen;
} ClanInvitesMenuStack;

extern s32 *mp_lobby_context;
extern u8 *mp_menu_manager;
extern ClanInvitesMenuStack *mp_menu_manager_sda;

/* mp_clan_invites_check_access: Redirect to screen 8 after losing membership or screen 6 after
 * losing leadership. Return 1 for a redirect, otherwise 0. */
s32 mp_clan_invites_check_access(void)
{
    ClanInvitesClanIdData *clan = ((ClanInvitesClansData *)mp_lobby_context)->clans;

    if (clan->clanId == -1) {
        ((ClanInvitesMenuStack *)mp_menu_manager)->nextScreen = 8;
        return 1;
    }
    if (clan->isLeader == 0) {
        mp_menu_manager_sda->nextScreen = 6;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_006C9BF0 */

/* localdecomp:start func_L39_006C9C48 */
extern s32 *mp_lobby_context;
__asm__(".extern D_L39_0024D760, 16");
extern u8 mp_clan_invite_display_names[][0x50];
extern s32 mp_strlen(void *);
void text_from_utf8_n(void *, void *, s32);
void mp_clan_request_sent_invites(void *);
void mp_menu_select_item(void *, s32, s32);

typedef struct ClanInvitesHeaderData {
    s32 header;
    s32 count;
    u8 **items;
} ClanInvitesHeaderData;

typedef struct ClanInvitesWidgetMethods8 {
    u8 pad[0x1C];
    void (*setState)(void *, s32, s32);
    u8 pad20[0x6C - 0x20];
    void (*setChoices)(void *, s32, u8 **);
    u8 pad70[0x88 - 0x70];
    void (*setSelection)(void *, s32);
    s32 (*getSelection)(void *);
} ClanInvitesWidgetMethods8;

typedef struct ClanInvitesWidget9 {
    u8 pad[0x60];
    ClanInvitesWidgetMethods8 *methods;
} ClanInvitesWidget9;

typedef struct ClanInvitesScreen10 {
    u8 pad[0x110];
    ClanInvitesWidget9 *items[0x60];
    s32 focus;
    u8 pad294[0x2A8 - 0x294];
    u8 dirty;
    s32 last;
    s32 count;
    s32 ids[0x40];
} ClanInvitesScreen10;

/* mp_clan_invites_refresh_outgoing: (screen) Refresh up to 64 invitations and restore selection
 * by id. Leave the list if it empties. */
void mp_clan_invites_refresh_outgoing(ClanInvitesScreen10 *screen)
{
    u8 *names[0x40];
    u8 *clans;
    ClanInvitesHeaderData *page;
    s32 selection;
    s32 selectedId;
    s32 i;
    s32 j;
    s32 visibleCount;
    u8 *invitation;

    clans = (u8 *)mp_lobby_context[0x38 / 4];
    page = 0;
    if (clans[0x424] != 0 && *(s32 *)(clans + 0x428) >= 0) {
        page = (ClanInvitesHeaderData *)(clans + 0x43C + *(s32 *)(clans + 0x428) * 12);
    }
    if (screen->dirty && clans[0x42C] == 0) {
        screen->last = *(s32 *)(clans + 0x434);
        mp_clan_request_sent_invites(clans);
        screen->dirty = 0;
    }
    if (page != 0 && *(s32 *)(clans + 0x434) != screen->last) {
        screen->last = *(s32 *)(clans + 0x434);
        visibleCount = 0x40;
        if (page->count <= 0x3F) {
            visibleCount = page->count;
        }
        screen->count = visibleCount;
        selectedId = -1;
        selection = screen->items[0]->methods->getSelection(screen->items[0]);
        if (selection != -1) {
            selectedId = screen->ids[selection];
        }
        for (j = 0; j < screen->count; j++) {
            invitation = page->items[j];
            names[j] = invitation + 0x20;
            screen->ids[j] = *(s32 *)(invitation + 0x1C);
            if (selectedId == *(s32 *)(invitation + 0x1C)) {
                selection = j;
            }
        }
        for (i = 0; i < screen->count; i++) {
            text_from_utf8_n(mp_clan_invite_display_names[i], names[i], mp_strlen(names[i]));
            names[i] = mp_clan_invite_display_names[i];
        }
        screen->items[0]->methods->setChoices(screen->items[0], screen->count, names);
        screen->items[0]->methods->setSelection(screen->items[0], selection);
    }
    if (screen->focus == 0 && screen->count <= 0) {
        mp_menu_select_item(screen, 2, 0);
        screen->items[0]->methods->setState(screen->items[0], 2, 0);
    }
}
/* localdecomp:end func_L39_006C9C48 */

/* localdecomp:start func_L39_006C9E50 */
typedef struct ClanInvitesWidgetMethods11 {
    u8 pad0[0x1C];
    void (*setState)(void *, s32, s32);
    u8 pad20[0x6C - 0x20];
    void (*setChoices)(void *, s32, u8 **);
    u8 pad70[0x88 - 0x70];
    void (*setSelection)(void *, s32);
    s32 (*getSelection)(void *);
} ClanInvitesWidgetMethods11;

typedef struct ClanInvitesWidget12 {
    u8 pad0[0x60];
    ClanInvitesWidgetMethods11 *methods;
} ClanInvitesWidget12;

typedef struct ClanInvitesItem {
    u8 pad0[0x1C];
    s32 id;
    u8 name[1];
} ClanInvitesItem;

typedef struct ClanInvitesEntry {
    s32 pad0;
    s32 count;
    ClanInvitesItem **items;
} ClanInvitesEntry;

typedef struct ClanInvitesList {
    u8 active;
    u8 pad1[3];
    s32 index;
    u8 busy;
    u8 pad9[7];
    s32 stamp;
    u8 pad14[0x28 - 0x14];
    ClanInvitesEntry entries[1];
} ClanInvitesList;

typedef struct ClanInvitesScreen16 {
    u8 pad0[0x114];
    ClanInvitesWidget12 *buddyList;
    u8 pad118[0x290 - 0x118];
    s32 focus;
    u8 pad294[0x3B4 - 0x294];
    u8 dirty;
    u8 pad3B5[3];
    s32 stamp;
    s32 count;
    s32 ids[64];
} ClanInvitesScreen16;

extern void mp_buddies_request(ClanInvitesList *);
extern void mp_menu_select_item(void *, s32, s32);
__asm__(".extern D_L39_0024D760, 16");
extern s32 *mp_lobby_context;
extern u8 mp_clan_buddy_display_names[][0x50];

/* mp_clan_invites_refresh_buddies: (screen) Refresh the buddy choices on a new revision and
 * decode names for display. Fall back to the heading for an empty list. */
void mp_clan_invites_refresh_buddies(ClanInvitesScreen16 *screen)
{
    u8 *names[64];
    ClanInvitesList *list = ((ClanInvitesList **)mp_lobby_context)[0x34 / 4];
    ClanInvitesEntry *entry = 0;
    s32 selection;
    s32 selectedId;
    s32 i;
    s32 oldRow;
    s32 j;
    s32 available;
    s32 lastIndex;
    ClanInvitesWidget12 *menu;

    if (list->active && list->index >= 0) {
        entry = &list->entries[list->index];
    }
    if (screen->dirty && !list->busy) {
        screen->stamp = list->stamp;
        mp_buddies_request(list);
        screen->dirty = 0;
    }
    if (entry != 0 && list->stamp != screen->stamp) {
        screen->stamp = list->stamp;
        menu = screen->buddyList;
        available = entry->count;
        lastIndex = 63;
        screen->count = lastIndex < available ? 64 : available;
        selection = 0;
        selectedId = -1;
        oldRow = menu->methods->getSelection(menu);
        if (oldRow != -1) {
            selectedId = screen->ids[oldRow];
        }
        for (i = 0; i < screen->count; i++) {
            ClanInvitesItem *item = entry->items[i];
            names[i] = item->name;
            screen->ids[i] = item->id;
            if (selectedId == item->id) {
                selection = i;
            }
        }
        for (j = 0; j < screen->count; j++) {
            text_from_utf8_n(mp_clan_buddy_display_names[j], names[j], mp_strlen(names[j]));
            names[j] = mp_clan_buddy_display_names[j];
        }
        screen->buddyList->methods->setChoices(screen->buddyList, screen->count, names);
        screen->buddyList->methods->setSelection(screen->buddyList, selection);
    }
    if (screen->focus == 1 && screen->count <= 0) {
        mp_menu_select_item(screen, 3, 0);
        screen->buddyList->methods->setState(screen->buddyList, 2, 0);
    }
}
/* localdecomp:end func_L39_006C9E50 */
