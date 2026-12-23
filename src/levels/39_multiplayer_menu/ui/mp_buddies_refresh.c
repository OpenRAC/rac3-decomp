#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_006915C8 */
/*
 * mp_buddies_refresh: Refreshes the list widget of the BUDDIES screen (screen 4, vtable
 * `mp_buddies_screen_vtable`) from the buddy list (the multiplayer state's list manager): asks the manager
 * to update when marked pending, and when its change counter moved it copies up to 64 names and
 * records into the widget and keeps the highlight on the same player id.
 */
extern s32 mp_strlen(u8 *);
extern void text_from_utf8_n(u8 *, u8 *, s32);
extern s32 mp_buddies_request(u8 *);
extern u8 D_L39_004AF3A0[][64];

typedef struct {
    s32 data[0x8C / 4];
} MpBuddiesRefreshRecord;

typedef struct {
    u8 pad0[0x1C];
    s32 id;
    u8 name[0x20];
    MpBuddiesRefreshRecord rec;
} MpBuddiesRefreshPlayer;

typedef struct {
    u8 pad0[4];
    s32 count;
    MpBuddiesRefreshPlayer **entries;
} MpBuddiesRefreshPlayerArray;

typedef struct {
    u8 active;
    u8 pad1[3];
    s32 cur;
    u8 busy;
    u8 pad9[7];
    s32 serial;
    u8 pad14[0x28 - 0x14];
    MpBuddiesRefreshPlayerArray lists[1];
} MpBuddiesRefreshPlayerList;

typedef struct {
    u8 pad[0x34];
    MpBuddiesRefreshPlayerList *list_manager;
} MpBuddiesRefreshLobbyContext;
__asm__(".extern D_L39_0024D760, 16");
extern MpBuddiesRefreshLobbyContext *mp_lobby_context;

typedef struct MpBuddiesRefreshWidget MpBuddiesRefreshWidget;
typedef struct {
    u8 pad0[0x20];
    void (*show)(MpBuddiesRefreshWidget *, s32, void *);
    u8 pad24[0x6C - 0x24];
    void (*set)(MpBuddiesRefreshWidget *, s32, void *);
    u8 pad70[0x88 - 0x70];
    void (*select)(MpBuddiesRefreshWidget *, s32);
    s32 (*selected)(MpBuddiesRefreshWidget *);
} MpBuddiesRefreshWidgetVtable;
struct MpBuddiesRefreshWidget {
    u8 pad[0x60];
    MpBuddiesRefreshWidgetVtable *vt;
};

typedef struct {
    u8 pad0[0x110];
    MpBuddiesRefreshWidget *list_widget;
    u8 pad114[0x2A8 - 0x114];
    u8 list_dirty;
    u8 pad2A9[3];
    s32 serial;
    s32 count;
    s32 player_ids[64];
    MpBuddiesRefreshRecord records[64];
} MpBuddiesRefreshScreen;

void mp_buddies_refresh(MpBuddiesRefreshScreen *menu) {
    u8 *names[64];
    MpBuddiesRefreshPlayerList *list_manager;
    MpBuddiesRefreshPlayerArray *buddies;
    MpBuddiesRefreshPlayer *entry;
    s32 selected_id;
    s32 selected_row;
    s32 new_row;
    s32 i;

    buddies = 0;
    list_manager = mp_lobby_context->list_manager;
    if (list_manager->active && list_manager->cur >= 0) {
        buddies = &list_manager->lists[list_manager->cur];
    }
    if (menu->list_dirty == 1 && !list_manager->busy) {
        mp_buddies_request((u8 *)list_manager);
        menu->serial = list_manager->serial;
        menu->list_dirty = 0;
    }
    if (buddies == 0 || list_manager->serial == menu->serial) {
        return;
    }
    menu->serial = list_manager->serial;
    menu->count = buddies->count;
    if (menu->count > 64) {
        menu->count = 64;
    }
    selected_id = -1;
    selected_row = menu->list_widget->vt->selected(menu->list_widget);
    if (selected_row != -1) {
        selected_id = menu->player_ids[selected_row];
    }
    new_row = 0;
    for (i = 0; i < menu->count; i++) {
        entry = buddies->entries[i];
        text_from_utf8_n(D_L39_004AF3A0[i], entry->name, mp_strlen(entry->name));
        names[i] = D_L39_004AF3A0[i];
        menu->player_ids[i] = entry->id;
        menu->records[i] = entry->rec;
        if (selected_id == entry->id) {
            new_row = i;
        }
    }
    menu->list_widget->vt->set(menu->list_widget, menu->count, names);
    menu->list_widget->vt->select(menu->list_widget, new_row);
    if (menu->count > 0) {
        menu->list_widget->vt->show(menu->list_widget, 3, 0);
    } else {
        menu->list_widget->vt->show(menu->list_widget, 2, 0);
    }
}
/* localdecomp:end func_L39_006915C8 */

/* localdecomp:start func_L39_006918A8 */
/*
 * mp_buddies_panel_clear: Clears the details panel of the BUDDIES screen (screen 4, vtable
 * `mp_buddies_screen_vtable`): sets the shown player (+0x27C4) to -1 and clears its first six detail
 * widgets (vtable +0xB4).
 */
void mp_buddies_panel_clear(u8 *menu) {
    u8 **widgets = (u8 **)(menu + 0x124);
    s32 remaining = 5;
    u8 *widget;
    void (*clear)(u8 *);

    *(s32 *)(menu + 0x27C4) = -1;
    do {
        widget = *widgets;
        remaining--;
        clear = *(void (**)(u8 *))(*(u8 **)(widget + 0x60) + 0xB4);
        clear(widget);
        widgets++;
    } while (remaining >= 0);
}
/* localdecomp:end func_L39_006918A8 */
