#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/mp_widgets.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_006915C8 */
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



__asm__(".extern D_L39_0024D760, 16");
extern struct MpLobbyContext *mp_lobby_context;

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

/* Fills the list of buddies, with their state behind the name. */
void mp_buddies_refresh(MpBuddiesRefreshScreen *menu) {
    u8 *names[64];
    struct MpLobbyContextBuddies *list_manager;
    struct MpLobbyContextBuddiesEntries *buddies;
    MpBuddiesRefreshPlayer *entry;
    s32 selected_id;
    s32 selected_row;
    s32 new_row;
    s32 i;

    buddies = 0;
    list_manager = mp_lobby_context->buddies;
    if (list_manager->active && list_manager->cur >= 0) {
        buddies = &list_manager->entries[list_manager->cur];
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
        entry = buddies->items[i];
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
 * Clears the details panel of the BUDDIES screen (screen 4, vtable `mp_buddies_screen_vtable`):
 * sets the shown player to -1 and clears its first six detail widgets (vtable +0xB4).
 */
void mp_buddies_panel_clear(struct MpMenu *menu) {
    u8 **widgets = (u8 **)&menu->widget_124;
    s32 remaining = 5;
    struct MpWidget *widget;
    void (*clear)(u8 *);

    menu->unk_27C4 = -1;
    do {
        widget = (struct MpWidget *)*widgets;
        remaining--;
        clear = *(void (**)(u8 *))(*(u8 **)&widget->vtable + 0xB4);
        clear(widget);
        widgets++;
    } while (remaining >= 0);
}
/* localdecomp:end func_L39_006918A8 */
