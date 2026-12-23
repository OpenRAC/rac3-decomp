#include "common.h"

/* localdecomp:start func_L39_006915C8 */
/*
 * mp_buddies_refresh: Refreshes the list widget of the BUDDIES screen (screen 4, vtable
 * D_L39_0047C820) from the buddy list (the multiplayer state's list manager): asks the manager
 * to update when marked pending, and when its change counter moved it copies up to 64 names and
 * records into the widget and keeps the highlight on the same player id.
 */
extern s32 func_00120884(u8 *);
extern void func_L39_005958F8(u8 *, u8 *, s32);
extern s32 func_L39_006CD768(u8 *);
extern u8 D_L39_004AF3A0[][64];

typedef struct {
    s32 data[0x8C / 4];
} Rec_006915C8;

typedef struct {
    u8 pad0[0x1C];
    s32 id;
    u8 name[0x20];
    Rec_006915C8 rec;
} E_006915C8;

typedef struct {
    u8 pad0[4];
    s32 count;
    E_006915C8 **entries;
} L_006915C8;

typedef struct {
    u8 active;
    u8 pad1[3];
    s32 cur;
    u8 busy;
    u8 pad9[7];
    s32 serial;
    u8 pad14[0x28 - 0x14];
    L_006915C8 lists[1];
} M_006915C8;

typedef struct {
    u8 pad[0x34];
    M_006915C8 *list_manager;
} G_006915C8;
__asm__(".extern D_L39_0024D760, 16");
extern G_006915C8 *D_L39_0024D760;

typedef struct W_006915C8 W_006915C8;
typedef struct {
    u8 pad0[0x20];
    void (*show)(W_006915C8 *, s32, void *);
    u8 pad24[0x6C - 0x24];
    void (*set)(W_006915C8 *, s32, void *);
    u8 pad70[0x88 - 0x70];
    void (*select)(W_006915C8 *, s32);
    s32 (*selected)(W_006915C8 *);
} VT_006915C8;
struct W_006915C8 {
    u8 pad[0x60];
    VT_006915C8 *vt;
};

typedef struct {
    u8 pad0[0x110];
    W_006915C8 *list_widget;
    u8 pad114[0x2A8 - 0x114];
    u8 list_dirty;
    u8 pad2A9[3];
    s32 serial;
    s32 count;
    s32 player_ids[64];
    Rec_006915C8 records[64];
} S_006915C8;

void func_L39_006915C8(S_006915C8 *menu) {
    u8 *names[64];
    M_006915C8 *list_manager;
    L_006915C8 *buddies;
    E_006915C8 *entry;
    s32 selected_id;
    s32 selected_row;
    s32 new_row;
    s32 i;

    buddies = 0;
    list_manager = D_L39_0024D760->list_manager;
    if (list_manager->active && list_manager->cur >= 0) {
        buddies = &list_manager->lists[list_manager->cur];
    }
    if (menu->list_dirty == 1 && !list_manager->busy) {
        func_L39_006CD768((u8 *)list_manager);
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
        func_L39_005958F8(D_L39_004AF3A0[i], entry->name, func_00120884(entry->name));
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
 * D_L39_0047C820): sets the shown player (+0x27C4) to -1 and clears its first six detail
 * widgets (vtable +0xB4).
 */
void func_L39_006918A8(u8 *menu) {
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
