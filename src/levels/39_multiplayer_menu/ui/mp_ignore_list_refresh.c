#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_0068F810 */
/*
 * mp_ignore_list_refresh: Refreshes the list widget of the IGNORE LIST screen (screen 3, vtable
 * `mp_ignore_list_screen_vtable`) from the ignore list (the multiplayer state's list at +0x40): when the list
 * is marked dirty and idle it asks it to update (`mp_ignore_request`), and when its change stamp
 * moved it copies up to 64 names into the widget, keeps the highlight on the same player id,
 * and enables the widget only when there is at least one name.
 */
typedef struct MpIgnoreRefreshWidgetVtable {
    u8 pad0[0x20];
    void (*f20)(void *, s32, s32);
    u8 pad24[0x6C - 0x24];
    void (*f6C)(void *, s32, u8 **);
    u8 pad70[0x88 - 0x70];
    void (*f88)(void *, s32);
    s32 (*f8C)(void *);
} MpIgnoreRefreshWidgetVtable;

typedef struct MpIgnoreRefreshWidget {
    u8 pad0[0x60];
    MpIgnoreRefreshWidgetVtable *vt;
} MpIgnoreRefreshWidget;

typedef struct MpIgnoreRefreshPlayer {
    u8 pad0[0x1C];
    s32 id;
    u8 name[1];
} MpIgnoreRefreshPlayer;

typedef struct MpIgnoreRefreshPlayerArray {
    s32 pad0;
    s32 count;
    MpIgnoreRefreshPlayer **items;
} MpIgnoreRefreshPlayerArray;

typedef struct MpIgnoreRefreshPlayerList {
    u8 active;
    u8 pad1[3];
    s32 index;
    u8 busy;
    u8 pad9[7];
    s32 stamp;
    u8 pad14[0x28 - 0x14];
    MpIgnoreRefreshPlayerArray entries[1];
} MpIgnoreRefreshPlayerList;

typedef struct MpIgnoreRefreshScreen {
    u8 pad0[0x110];
    MpIgnoreRefreshWidget *list_widget;
    u8 pad114[0x2A8 - 0x114];
    u8 dirty;
    u8 pad2A9[3];
    s32 stamp;
    s32 count;
    s32 player_ids[64];
} MpIgnoreRefreshScreen;

__asm__(".extern D_L39_0024D760, 16");
extern s32 *mp_lobby_context;
extern s32 mp_ignore_request(void *);
extern void text_from_utf8_n(u8 *, u8 *, s32);
extern s32 mp_strlen(u8 *);
extern u8 mp_ignore_list_name_buffers[][0x40];

void mp_ignore_list_refresh(MpIgnoreRefreshScreen *menu)
{
    u8 *names[64];
    MpIgnoreRefreshPlayerList *ignored = ((MpIgnoreRefreshPlayerList **)mp_lobby_context)[0x40 / 4];
    MpIgnoreRefreshPlayerArray *entry = 0;
    s32 new_row;
    s32 selected_id;
    s32 i;
    s32 selected_row;
    MpIgnoreRefreshPlayer *item;
    u8 *name;

    if (ignored->active && ignored->index >= 0) {
        entry = &ignored->entries[ignored->index];
    }
    if (menu->dirty == 1 && !ignored->busy) {
        mp_ignore_request(ignored);
        menu->stamp = ignored->stamp;
        menu->dirty = 0;
    }
    if (entry != 0 && ignored->stamp != menu->stamp) {
        menu->stamp = ignored->stamp;
        menu->count = entry->count;
        if (menu->count > 64) {
            menu->count = 64;
        }
        selected_id = -1;
        new_row = 0;
        selected_row = menu->list_widget->vt->f8C(menu->list_widget);
        if (selected_row != -1) {
            selected_id = menu->player_ids[selected_row];
        }
        for (i = 0; i < menu->count; i++) {
            item = entry->items[i];
            name = item->name;
            text_from_utf8_n(mp_ignore_list_name_buffers[i], name, mp_strlen(name));
            names[i] = mp_ignore_list_name_buffers[i];
            menu->player_ids[i] = item->id;
            if (selected_id == item->id) {
                new_row = i;
            }
        }
        menu->list_widget->vt->f6C(menu->list_widget, menu->count, names);
        menu->list_widget->vt->f88(menu->list_widget, new_row);
        if (menu->count > 0) {
            menu->list_widget->vt->f20(menu->list_widget, 3, 0);
        } else {
            menu->list_widget->vt->f20(menu->list_widget, 2, 0);
        }
    }
}
/* localdecomp:end func_L39_0068F810 */

/* localdecomp:start func_L39_0068FA28 */
/*
 * mp_player_panel_clear: Clears the player details panel of the IGNORE LIST screen (the BUDDIES screen has its own copy, `mp_buddies_panel_clear`):
 * sets the shown player index (+0x3B8) to -1 and clears the first six detail widgets
 * (vtable +0xB4, which empties their text).
 */
void mp_player_panel_clear(char *menu) {
    char **widgets = (char **)(menu + 0x124);
    s32 remaining;

    *(s32 *)(menu + 0x3B8) = -1;
    remaining = 5;
    do {
        char *widget;
        remaining--;
        widget = *widgets;
        (*(void (**)(char *))((*(char **)(widget + 0x60)) + 0xB4))(widget);
        widgets++;
    } while (remaining >= 0);
}
/* localdecomp:end func_L39_0068FA28 */
